// The render thread of a viewer: its loop, the stop and detach protocol and the process-wide
// registry. The rules about ownership, locks and flags are in render_thread.hpp.

#include "internal/render_thread.hpp"

#include "solid/errors.hpp"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <exception>
#include <format>
#include <iterator>
#include <print>
#include <system_error>
#include <thread>
#include <utility>

namespace solid::internal {

// --- Helpers ---

/// Set for the lifetime of a render thread, to recognize calls made from a notifier.
static bool& onRenderThread() noexcept {
    static thread_local bool value = false;
    return value;
}

void failSnapshots(std::vector<ViewerSnapshotRequest>& requests, const char* reason) noexcept {
    for (ViewerSnapshotRequest& request : requests) {
        try {
            request.result.set_exception(std::make_exception_ptr(Error(reason)));
        } catch (const std::exception& error) {
            // Out of memory: destroying the promise reports it as broken instead.
            std::fputs(error.what(), stderr);
        }
    }
    requests.clear();
}

void ViewerState::notify() noexcept {
    try {
        std::shared_ptr<const std::function<void()>> callback;
        {
            const std::scoped_lock lock{mutex};
            callback = notifier;
        }
        if (callback) {
            (*callback)();
        }
    } catch (const std::exception& exception) {
        // std::fputs rather than std::println: this must not throw.
        std::fputs("libsolid: error: the viewer notifier threw: ", stderr);
        std::fputs(exception.what(), stderr);
        std::fputs("\n", stderr);
    } catch (...) {
        std::fputs("libsolid: error: the viewer notifier threw\n", stderr);
    }
}

bool viewerLoading(const ViewerState& state) noexcept {
    if (state.graphicsError || state.attachRefused) {
        return false;
    }
    const std::shared_ptr<RenderSession>& session = state.session;
    if (session && session->loading && !session->releaseRequested && !session->stopRequested &&
        !session->done.load()) {
        return true;
    }
    // Queued opens count while nothing is attached too, unless they were there at a release.
    return !state.releasedSinceOpen &&
           std::ranges::any_of(state.commands, [](const ViewerCommand& command) {
               return command.kind == ViewerCommandKind::Open;
           });
}

// --- Loop ---

/// What one iteration takes from the shared state.
struct RenderThreadBatch final {
    std::deque<ViewerCommand> commands;
    std::optional<std::pair<int, int>> size;
    std::vector<ViewerSnapshotRequest> snapshots;
};

/// Runs one RenderSession on the calling thread, from the engine's creation to its destruction.
class RenderThreadWorker final {
public:
    RenderThreadWorker(ViewerState& state, RenderSession& session) noexcept
        : state_(state), session_(session) {}

    void run() noexcept {
        std::optional<std::string> failure;
        try {
            if (start()) {
                loop();
            }
        } catch (const std::exception& exception) {
            failure = exception.what();
        } catch (...) {
            failure = "unknown error on the render thread";
        }
        finish(std::move(failure));
    }

private:
    /// Whether the loop must end. Requires ViewerState::mutex.
    [[nodiscard]] bool cancelledLocked() const noexcept {
        return session_.releaseRequested || session_.stopRequested || state_.abandoned;
    }

    [[nodiscard]] bool cancelled() const {
        const std::scoped_lock lock{state_.mutex};
        return cancelledLocked();
    }

    /// Whether the commands not started yet must be dropped.
    [[nodiscard]] bool stopped() const {
        const std::scoped_lock lock{state_.mutex};
        return session_.stopRequested || state_.abandoned;
    }

    /// f3d draws into whatever framebuffer is bound (a progress bar while it loads, a frame
    /// when an option needs one): never let that be a frame of the ring.
    void bindScratch() {
        if (current_) {
            const auto [width, height] = size_.value_or(std::pair{1, 1});
            session_.ring->bindScratchFramebuffer(width, height);
        }
    }

    /// Creates the engine. @return false if the session was cancelled first.
    bool start() {
        if (session_.predecessor) {
            // It still saves the scene that this thread restores, and its engine must be gone
            // before ours exists.
            session_.predecessor->done.wait(false);
            session_.predecessor.reset();
        }
        {
            const std::scoped_lock lock{state_.mutex};
            if (cancelledLocked()) {
                return false;
            }
            size_ = state_.size;
        }
        if (session_.context) {
            session_.context->makeCurrent();
            current_ = true;
            if (!guarded([this] { bindScratch(); })) {
                reportNow(); // iterate() would drop it, and may never run
            }
            engine_ = Engine::createExternal(session_.context->backend());
        } else if (session_.factory) {
            engine_ = session_.factory();
        } else {
            engine_ = std::move(session_.engine);
        }
        if (!engine_) {
            throw Error("no engine was created");
        }
        const std::scoped_lock lock{state_.mutex};
        session_.attachPending = false;
        return true;
    }

    /// Whether there is something to do. Requires ViewerState::mutex.
    [[nodiscard]] bool hasWork() const {
        return restorePending_ || !state_.commands.empty() || !state_.snapshots.empty() ||
               state_.size != session_.appliedSize ||
               (session_.frameOwed && !session_.ring->hasUnconsumedFrame());
    }

    void loop() {
        while (true) {
            RenderThreadBatch batch;
            {
                std::unique_lock lock{state_.mutex};
                while (true) {
                    if (cancelledLocked()) {
                        return;
                    }
                    if (hasWork()) {
                        break;
                    }
                    session_.idle = true;
                    state_.settled.notify_all();
                    state_.work.wait(lock);
                }
                session_.idle = false;
                // In the same critical section as the swap: isLoading() sees no gap.
                session_.loading = session_.loading ||
                                   std::ranges::any_of(state_.commands, [](const auto& command) {
                                       return command.kind == ViewerCommandKind::Open;
                                   });
                batch.commands.swap(state_.commands);
                batch.snapshots.swap(state_.snapshots);
                batch.size = state_.size;
            }
            iterate(batch);
        }
    }

    /// Runs @p operation; a failure becomes OperationFailed.
    template <typename Operation> bool guarded(const Operation& operation) {
        try {
            operation();
            return true;
        } catch (const std::exception& exception) {
            events_.emplace_back(OperationFailed{exception.what()});
            return false;
        }
    }

    /// Publishes the pending events at once and notifies.
    void reportNow() {
        {
            const std::scoped_lock lock{state_.mutex};
            std::ranges::move(events_, std::back_inserter(state_.events));
        }
        events_.clear();
        state_.notify();
    }

    /// Publishes what the batch has done so far, then LoadStarted, and notifies: the toolkit
    /// hears of a load before it has to wait for it.
    void announceLoad(const std::filesystem::path& file) {
        // A model restored by this batch: its ModelLoaded is published after its frame, as
        // any other. (One open at most is queued, so no other load can precede this one.)
        const bool restored = std::ranges::any_of(events_, [](const ViewerEvent& event) {
            return std::holds_alternative<ModelLoaded>(event);
        });
        if (restored && session_.ring && size_ && !cancelled()) {
            static_cast<void>(drawFrame(*size_)); // notified below
        }
        std::optional<SceneModel> scene;
        // Until the restore, the engine does not hold the scene of the viewer.
        if (!restorePending_) {
            guarded([&] { scene = engine_->sceneModel(); });
        }
        events_.emplace_back(LoadStarted{file});
        {
            const std::scoped_lock lock{state_.mutex};
            if (scene) {
                state_.scene = *std::move(scene);
            }
            std::ranges::move(events_, std::back_inserter(state_.events));
            session_.loading = true;
        }
        events_.clear();
        state_.notify();
    }

    void restore() {
        SceneModel saved;
        {
            const std::scoped_lock lock{state_.mutex};
            saved = state_.scene;
        }
        if (saved.modelPath) {
            announceLoad(*saved.modelPath);
        }
        restorePending_ = false;
        guarded([&] {
            // Never skipped, which would replace the saved scene by an empty one: if the
            // scratch framebuffer cannot have the requested size, a minimal one takes its place.
            if (!guarded([this] { bindScratch(); })) {
                session_.ring->bindScratchFramebuffer(1, 1);
            }
            if (const auto result = engine_->restore(saved); !result) {
                events_.emplace_back(
                    LoadFailed{saved.modelPath.value_or(std::filesystem::path{}), result.error()});
            } else if (auto info = engine_->modelInfo()) {
                events_.emplace_back(ModelLoaded{*std::move(info)});
            }
        });
    }

    void takeSnapshots(std::vector<ViewerSnapshotRequest>& requests) {
        if (cancelled()) {
            failSnapshots(requests, "the graphics are being released");
            return;
        }
        for (ViewerSnapshotRequest& request : requests) {
            try {
                if (current_ && !size_) {
                    throw Error("no size has been requested yet");
                }
                bindScratch();
                request.result.set_value(engine_->snapshot(request.transparentBackground));
            } catch (...) {
                request.result.set_exception(std::current_exception());
            }
        }
    }

    /// Draws the next frame into the ring and publishes it.
    /// @return Whether the toolkit must be told: there was no frame waiting before.
    bool drawFrame(const std::pair<int, int>& size) {
        bool announce = false;
        guarded([&] {
            session_.ring->beginFrame(size.first, size.second);
            engine_->render();
            announce = session_.ring->publishFrame();
        });
        return announce;
    }

    void iterate(RenderThreadBatch& batch) {
        events_.clear();
        const bool resized = batch.size && batch.size != size_;
        // The first iteration applies the size even if start() has read it already.
        const bool applySize = batch.size && (resized || restorePending_);
        size_ = batch.size;
        const bool loads = restorePending_ ||
                           std::ranges::any_of(batch.commands, [](const ViewerCommand& command) {
                               return command.kind == ViewerCommandKind::Open;
                           });
        const bool changed = restorePending_ || applySize || !batch.commands.empty();

        // The size comes first because it determines how a model is framed.
        if (applySize && !engine_->isHeadless()) {
            guarded([&] {
                bindScratch();
                engine_->resize(batch.size->first, batch.size->second);
            });
        }
        if (restorePending_) {
            restore();
        }
        for (const ViewerCommand& command : batch.commands) {
            if (stopped()) {
                break;
            }
            if (command.kind == ViewerCommandKind::Open) {
                announceLoad(command.file);
            }
            guarded([&] {
                bindScratch();
                command.apply({*engine_, state_, events_});
            });
        }
        takeSnapshots(batch.snapshots);

        bool owed = false;
        bool announce = false;
        if (!engine_->isHeadless()) {
            if (session_.ring) {
                bool wanted = changed;
                {
                    const std::scoped_lock lock{state_.mutex};
                    wanted = wanted || session_.frameOwed;
                }
                if (wanted && size_ && !cancelled()) {
                    // One unconsumed frame at most, so that nothing piles up while the toolkit
                    // does not present. The frame after a load is drawn anyway: its events
                    // must not wait for a present.
                    if (loads || !session_.ring->hasUnconsumedFrame()) {
                        announce = drawFrame(*size_);
                    } else {
                        owed = true;
                    }
                }
            } else if (changed) {
                guarded([&] { engine_->render(); });
            }
        }

        // The scene is published together with the events, so that their handlers see it.
        std::optional<SceneModel> scene;
        guarded([&] { scene = engine_->sceneModel(); });
        bool report = !events_.empty();
        {
            const std::scoped_lock lock{state_.mutex};
            // Even without an event, the end of a loading state is worth a notification.
            report = std::exchange(session_.loading, false) || report;
            if (scene) {
                state_.scene = *std::move(scene);
            }
            std::ranges::move(events_, std::back_inserter(state_.events));
            session_.frameOwed = owed;
            session_.appliedSize = batch.size;
        }
        events_.clear();
        if (report || announce) {
            state_.notify();
        }
    }

    /// Destroys the engine, the ring's textures and the context, in that order, then reports
    /// the end of the session.
    void finish(std::optional<std::string> failure) noexcept {
        try {
            bool keepScene = false;
            {
                const std::scoped_lock lock{state_.mutex};
                keepScene = !state_.abandoned;
            }
            // Before its first iteration the engine does not hold the scene yet.
            if (engine_ && !restorePending_ && keepScene) {
                SceneModel scene = engine_->sceneModel();
                const std::scoped_lock lock{state_.mutex};
                state_.scene = std::move(scene);
            }
        } catch (const std::exception& exception) {
            std::fputs("libsolid: warning: the scene could not be saved: ", stderr);
            std::fputs(exception.what(), stderr);
            std::fputs("\n", stderr);
        }
        try {
            bindScratch();
        } catch (const std::exception& exception) {
            std::fputs(exception.what(), stderr);
        }
        engine_.reset(); // with its context current
        session_.engine.reset();
        session_.factory = {};
        if (current_) {
            session_.ring->releaseWriter();
            session_.context->doneCurrent();
            current_ = false;
        }
        session_.context.reset();

        std::vector<ViewerSnapshotRequest> pending;
        try {
            const std::scoped_lock lock{state_.mutex};
            if (failure) {
                state_.graphicsError = *failure;
                state_.events.emplace_back(GraphicsFailed{*std::move(failure)});
            }
            // Requests made after a new attach belong to its thread.
            if (state_.session.get() == &session_) {
                pending.swap(state_.snapshots);
            }
            session_.attachPending = false;
            session_.loading = false;
            session_.done.store(true);
        } catch (const std::exception& exception) {
            std::fputs(exception.what(), stderr);
            session_.done.store(true);
        }
        failSnapshots(pending, "the graphics were released");
        session_.done.notify_all();
        state_.settled.notify_all();
        state_.notify();
    }

    // Both outlive the worker, which the thread function owns them for.
    // NOLINTBEGIN(cppcoreguidelines-avoid-const-or-ref-data-members)
    ViewerState& state_;
    RenderSession& session_;
    // NOLINTEND(cppcoreguidelines-avoid-const-or-ref-data-members)
    std::unique_ptr<Engine> engine_;
    std::vector<ViewerEvent> events_; ///< Of the iteration in progress.
    std::optional<std::pair<int, int>> size_;
    bool current_ = false; ///< The shared context is current, so the ring may be used.
    bool restorePending_ = true;
};

// --- Registry ---

/// A render thread that has not been joined yet.
struct RenderThreadEntry final {
    std::shared_ptr<ViewerState> state;
    std::shared_ptr<RenderSession> session;
    std::thread thread;
};

/// Every render thread of the process.
struct RenderThreadRegistry final {
    std::mutex joinMutex; ///< One joinRenderThreads() at a time: the others wait for it.
    std::mutex mutex;     ///< Guards the members below.
    std::vector<RenderThreadEntry> threads;
    bool shutDown = false;
    bool failNextStart = false; ///< Set by the tests only.
};

/// Never destroyed, like the f3d lock: a thread that was not joined may still run while the
/// process exits, and destroying a joinable std::thread terminates it.
static RenderThreadRegistry& renderThreadRegistry() {
    static auto* const registry = new RenderThreadRegistry; // NOLINT(*-owning-memory)
    return *registry;
}

bool startRenderThread(const std::shared_ptr<ViewerState>& state,
                       std::shared_ptr<RenderSession> session) {
    RenderThreadRegistry& registry = renderThreadRegistry();
    std::vector<RenderThreadEntry> finished; // released outside the lock
    {
        const std::scoped_lock registryLock{registry.mutex};
        if (registry.shutDown) {
            return false;
        }
        for (auto entry = registry.threads.begin(); entry != registry.threads.end();) {
            if (entry->session->exited.load()) {
                entry->thread.join();
                finished.push_back(std::move(*entry));
                entry = registry.threads.erase(entry);
            } else {
                ++entry;
            }
        }
        // Reserved first, so that nothing can fail once the thread runs.
        registry.threads.reserve(registry.threads.size() + 1);

        std::shared_ptr<RenderSession> previous; // released after the state mutex
        // Held until the session is published: the new thread, and every other caller, sees
        // either all of it or, if the thread cannot be started, nothing.
        const std::scoped_lock lock{state->mutex};
        previous = state->session;
        // Loading from the start if there is something to restore, or if the thread that this
        // one waits for is still loading it.
        session->loading = state->scene.modelPath.has_value() ||
                           (previous && !previous->done.load() && previous->loading);
        if (previous && !previous->done.load()) {
            // state->session keeps it alive until the new one is published.
            session->predecessor = std::move(previous);
        }
        std::thread thread;
        try {
            if (std::exchange(registry.failNextStart, false)) {
                throw std::system_error(
                    std::make_error_code(std::errc::resource_unavailable_try_again));
            }
            thread = std::thread{[state, session] {
                onRenderThread() = true;
                RenderThreadWorker{*state, *session}.run();
                session->exited.store(true);
            }};
        } catch (const std::exception& error) {
            throw Error(std::format("cannot start the render thread: {}", error.what()));
        }
        state->attachRefused = false;
        state->releasedSinceOpen = false;
        state->session = session;
        registry.threads.push_back({state, std::move(session), std::move(thread)});
    }
    return true;
}

void joinRenderThreads() noexcept {
    RenderThreadRegistry& registry = renderThreadRegistry();
    const auto requestStop = [](const RenderThreadEntry& entry) {
        {
            const std::scoped_lock lock{entry.state->mutex};
            entry.session->stopRequested = true;
        }
        entry.state->work.notify_all();
    };
    if (onRenderThread()) {
        // A notifier or engine factory running on a render thread. Joining from here could
        // never end. (A notifier running on the caller's own thread joins like anyone else.)
        const std::scoped_lock lock{registry.mutex};
        registry.shutDown = true;
        std::ranges::for_each(registry.threads, requestStop);
        std::fputs("libsolid: warning: render threads cannot be joined from one of them\n", stderr);
        return;
    }
    const std::scoped_lock joinLock{registry.joinMutex};
    std::vector<RenderThreadEntry> threads;
    {
        const std::scoped_lock lock{registry.mutex};
        registry.shutDown = true;
        threads.swap(registry.threads);
    }
    std::ranges::for_each(threads, requestStop);
    for (RenderThreadEntry& entry : threads) {
        entry.thread.join();
    }
}

bool renderThreadsShutDown() noexcept {
    RenderThreadRegistry& registry = renderThreadRegistry();
    const std::scoped_lock lock{registry.mutex};
    return registry.shutDown;
}

void failNextRenderThreadStartForTests() noexcept {
    RenderThreadRegistry& registry = renderThreadRegistry();
    const std::scoped_lock lock{registry.mutex};
    registry.failNextStart = true;
}

void resetRenderThreadShutdownForTests() noexcept {
    RenderThreadRegistry& registry = renderThreadRegistry();
    const std::scoped_lock lock{registry.mutex};
    registry.shutDown = false;
}

} // namespace solid::internal
