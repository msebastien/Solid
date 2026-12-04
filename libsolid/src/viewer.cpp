// Viewer: the toolkit side. Requests from any thread are queued in the ViewerState, which the
// render thread (internal/render_thread.cpp) applies; frames are presented from here.
//
// The state, its locks and their order are described in internal/render_thread.hpp.

#include "solid/viewer.hpp"

#include "internal/gl_api.hpp"
#include "internal/render_thread.hpp"
#include "internal/shared_gl_context.hpp"

#include "solid/engine.hpp"
#include "solid/runtime.hpp"

#include <algorithm>
#include <chrono>
#include <deque>
#include <exception>
#include <format>
#include <system_error>
#include <utility>

namespace solid {

// --- Command queue ---

using internal::ViewerCommand;
using internal::ViewerCommandKind;
using internal::ViewerCommandTarget;
using internal::ViewerState;

/// Queues a command, dropping the ones it supersedes. Requires ViewerState::mutex.
static void pushCommand(ViewerState& state, ViewerCommandKind kind,
                        std::function<void(const ViewerCommandTarget&)> apply,
                        std::filesystem::path file = {}) {
    if (kind == ViewerCommandKind::Open) {
        // Only the latest target is worth loading: drop the earlier ones.
        std::erase_if(state.commands, [](const ViewerCommand& entry) {
            return entry.kind == ViewerCommandKind::Open;
        });
    } else if (kind == ViewerCommandKind::GestureUpdate && !state.commands.empty() &&
               state.commands.back().kind == ViewerCommandKind::GestureUpdate) {
        // Positions are absolute, so consecutive updates collapse into the last one.
        state.commands.pop_back();
    }
    state.commands.push_back({kind, std::move(apply), std::move(file)});
    if (kind == ViewerCommandKind::Open) {
        state.releasedSinceOpen = false;
    }
}

/// Queues one command and wakes the render thread.
static void enqueue(ViewerState& state, ViewerCommandKind kind,
                    std::function<void(const ViewerCommandTarget&)> apply) {
    {
        const std::scoped_lock lock{state.mutex};
        pushCommand(state, kind, std::move(apply));
    }
    state.work.notify_all();
}

/// Wraps a camera operation into a command. A headless engine has no camera: it is skipped.
template <typename Operation>
static std::function<void(const ViewerCommandTarget&)> cameraCommand(Operation operation) {
    return [operation = std::move(operation)](const ViewerCommandTarget& target) {
        if (!target.engine.isHeadless()) {
            operation(target.engine.camera());
        }
    };
}

// --- Navigator state ---

/// The navigator state that is published. Requires ViewerState::navigatorMutex.
static NavigatorState navigatorStateLocked(const ViewerState& state) {
    const std::optional<std::filesystem::path> cursor = state.navigator.current();
    if (state.failed && cursor == state.failed) {
        // The file the cursor is on could not be loaded: what is shown is the model loaded
        // before it, with the position it had then (it may be in another directory).
        return state.loadedState.value_or(NavigatorState{std::nullopt, 0, state.navigator.count()});
    }
    return {cursor, state.navigator.index(), state.navigator.count()};
}

/// Updates loadedState and failed after a load, and emits NavigatorChanged if needed. Render
/// thread.
/// @param[in] file The file that was loaded, or that failed to.
/// @param[in] failure The reason of the failure, or an empty optional on success.
/// @param[in,out] events Receives the NavigatorChanged event, if any.
static void noteOpenResult(ViewerState& state, const std::filesystem::path& file,
                           std::optional<LoadErrorKind> failure, std::vector<ViewerEvent>& events) {
    const std::scoped_lock lock{state.navigatorMutex};
    const NavigatorState before = navigatorStateLocked(state);
    ModelNavigator& navigator = state.navigator;
    if (!failure) {
        const std::optional<std::filesystem::path> cursor = navigator.current();
        if (cursor == file) {
            state.loadedState = NavigatorState{file, navigator.index(), navigator.count()};
        } else {
            // A newer request already moved the cursor: only a file of the cursor's directory
            // has a position in its listing.
            const bool sameDirectory = cursor && cursor->parent_path() == file.parent_path();
            state.loadedState =
                NavigatorState{file, sameDirectory ? navigator.indexOf(file).value_or(0) : 0,
                               sameDirectory ? navigator.count() : 1};
        }
        if (state.failed == file) {
            state.failed.reset();
        }
    } else {
        if (*failure == LoadErrorKind::ModelCleared) {
            state.loadedState.reset(); // the scene is empty now
        }
        if (navigator.current() == file) {
            state.failed = file; // otherwise a newer request already moved the cursor
        }
    }
    const NavigatorState after = navigatorStateLocked(state);
    if (after != before) {
        events.emplace_back(NavigatorChanged{after});
    }
}

/// Command loading @p file, which records the outcome in the navigator state.
static std::function<void(const ViewerCommandTarget&)> openCommand(std::filesystem::path file) {
    return [file = std::move(file)](const ViewerCommandTarget& target) {
        if (const auto result = target.engine.open(file)) {
            target.events.emplace_back(ModelLoaded{*result});
            noteOpenResult(target.state, file, std::nullopt, target.events);
        } else {
            target.events.emplace_back(LoadFailed{file, result.error()});
            noteOpenResult(target.state, file, result.error().kind, target.events);
        }
    };
}

/// Converts the scan error of the navigator into an event, if it is worth reporting.
/// Requires ViewerState::navigatorMutex.
static std::optional<OperationFailed> takeScanProblem(ViewerState& state) {
    const std::optional<std::error_code> error = state.navigator.takeScanError();
    const std::optional<std::filesystem::path> current = state.navigator.current();
    // A missing directory is already reported by the failed load of its file.
    if (!error || !current || *error == std::errc::no_such_file_or_directory ||
        *error == std::errc::not_a_directory) {
        return std::nullopt;
    }
    return OperationFailed{std::format("cannot list the directory '{}': {}",
                                       current->parent_path().string(), error->message())};
}

// --- Lifetime ---

Viewer::Viewer(ModelNavigator::Filter filter)
    : state_(std::make_shared<ViewerState>(std::move(filter))) {}

Viewer::~Viewer() {
    // Destroyed here, with no lock held: the notifier and the commands run foreign destructors.
    std::shared_ptr<const std::function<void()>> notifier;
    std::deque<ViewerCommand> commands;
    std::vector<internal::ViewerSnapshotRequest> snapshots;
    std::shared_ptr<internal::RenderSession> session;
    {
        const std::scoped_lock lock{state_->mutex};
        state_->abandoned = true;
        notifier.swap(state_->notifier);
        commands.swap(state_->commands);
        snapshots.swap(state_->snapshots);
        session = state_->session;
    }
    state_->work.notify_all();
    internal::failSnapshots(snapshots, "the viewer was destroyed");
    if (session && session->ring) {
        session->ring->releaseReader(); // no effect after releaseGraphics()
    }
}

// --- Navigation ---

void Viewer::prepareNavigation() const {
    if (state_->defaultFilter) {
        // The default filter reads the formats of f3d, whose first use initializes it. That must
        // happen before any lock is taken: afterwards the formats are cached.
        static_cast<void>(Runtime::supportedFormats());
    }
}

void Viewer::requestOpen(const std::filesystem::path& path) {
    prepareNavigation();
    std::error_code error;
    std::filesystem::path file = std::filesystem::absolute(path, error);
    if (error) {
        file = path;
    }
    {
        const std::scoped_lock navigatorLock{state_->navigatorMutex};
        state_->navigator.setCurrent(file);
        state_->failed.reset();
        const NavigatorState state = navigatorStateLocked(*state_);
        const std::optional<OperationFailed> problem = takeScanProblem(*state_);
        const std::scoped_lock lock{state_->mutex};
        pushCommand(*state_, ViewerCommandKind::Open, openCommand(file), file);
        state_->events.emplace_back(NavigatorChanged{state});
        if (problem) {
            state_->events.emplace_back(*problem);
        }
    }
    state_->work.notify_all();
    state_->notify();
}

bool Viewer::requestNext() {
    return navigate(true);
}

bool Viewer::requestPrevious() {
    return navigate(false);
}

bool Viewer::navigate(bool forward) {
    prepareNavigation();
    bool load = false;
    bool notifyNeeded = false;
    {
        // Held until the command is queued, so that concurrent navigations stay ordered.
        const std::scoped_lock navigatorLock{state_->navigatorMutex};
        const NavigatorState before = navigatorStateLocked(*state_);
        const auto target = forward ? state_->navigator.next() : state_->navigator.previous();
        // Compared with what is shown, not with the previous cursor position: a failed load
        // leaves the cursor on a file that is not displayed.
        load = target.has_value() && target != before.current;
        if (load) {
            state_->failed.reset();
        }
        const NavigatorState state = navigatorStateLocked(*state_);
        const bool changed = state != before;
        const std::optional<OperationFailed> problem = takeScanProblem(*state_);
        notifyNeeded = changed || problem.has_value();

        const std::scoped_lock lock{state_->mutex};
        if (load) {
            pushCommand(*state_, ViewerCommandKind::Open, openCommand(*target), *target);
        }
        if (changed) {
            state_->events.emplace_back(NavigatorChanged{state});
        }
        if (problem) {
            state_->events.emplace_back(*problem);
        }
    }
    if (load) {
        state_->work.notify_all();
    }
    if (notifyNeeded) {
        state_->notify();
    }
    return load;
}

// --- Requests ---

void Viewer::requestResize(int widthPx, int heightPx) {
    if (widthPx <= 0 || heightPx <= 0) {
        return;
    }
    {
        const std::scoped_lock lock{state_->mutex};
        state_->size = {widthPx, heightPx};
    }
    state_->work.notify_all();
}

void Viewer::beginGesture(GestureKind kind, double x, double y) {
    enqueue(
        *state_, ViewerCommandKind::Other,
        cameraCommand([kind, x, y](CameraController& camera) { camera.beginGesture(kind, x, y); }));
}

void Viewer::updateGesture(double x, double y) {
    enqueue(*state_, ViewerCommandKind::GestureUpdate,
            cameraCommand([x, y](CameraController& camera) { camera.updateGesture(x, y); }));
}

void Viewer::endGesture() {
    enqueue(*state_, ViewerCommandKind::Other,
            cameraCommand([](CameraController& camera) { camera.endGesture(); }));
}

void Viewer::scroll(double steps) {
    enqueue(*state_, ViewerCommandKind::Other,
            cameraCommand([steps](CameraController& camera) { camera.scroll(steps); }));
}

void Viewer::pinch(double scaleFactor, double centerX, double centerY) {
    enqueue(*state_, ViewerCommandKind::Other,
            cameraCommand([scaleFactor, centerX, centerY](CameraController& camera) {
                camera.pinch(scaleFactor, centerX, centerY);
            }));
}

void Viewer::rotate(double degrees) {
    enqueue(*state_, ViewerCommandKind::Other,
            cameraCommand([degrees](CameraController& camera) { camera.rotate(degrees); }));
}

void Viewer::resetView() {
    enqueue(*state_, ViewerCommandKind::Other,
            cameraCommand([](CameraController& camera) { camera.resetView(); }));
}

void Viewer::setStandardView(StandardView view) {
    enqueue(*state_, ViewerCommandKind::Other,
            cameraCommand([view](CameraController& camera) { camera.setStandardView(view); }));
}

void Viewer::setOrthographic(bool enabled) {
    // Goes through the option, so that headless engines record it in the scene as well.
    requestSetOption("scene.camera.orthographic", OptionValue{enabled});
}

void Viewer::requestSetOption(std::string name, std::optional<OptionValue> value) {
    enqueue(*state_, ViewerCommandKind::Other,
            [name = std::move(name), value = std::move(value)](const ViewerCommandTarget& target) {
                target.engine.settings().set(name, value);
            });
}

void Viewer::requestSetOptionString(std::string name, std::string value) {
    enqueue(*state_, ViewerCommandKind::Other,
            [name = std::move(name), value = std::move(value)](const ViewerCommandTarget& target) {
                target.engine.settings().setString(name, value);
            });
}

LightId Viewer::requestAddLight(const LightState& state) {
    LightId id = 0;
    {
        const std::scoped_lock lock{state_->mutex};
        id = state_->nextLightId++;
        pushCommand(*state_, ViewerCommandKind::Other,
                    [id, state](const ViewerCommandTarget& target) {
                        target.engine.settings().addLight(state, id);
                    });
    }
    state_->work.notify_all();
    return id;
}

void Viewer::requestUpdateLight(LightId id, const LightState& state) {
    enqueue(*state_, ViewerCommandKind::Other, [id, state](const ViewerCommandTarget& target) {
        target.engine.settings().updateLight(id, state);
    });
}

void Viewer::requestRemoveLight(LightId id) {
    enqueue(*state_, ViewerCommandKind::Other,
            [id](const ViewerCommandTarget& target) { target.engine.settings().removeLight(id); });
}

void Viewer::requestRemoveAllLights() {
    enqueue(*state_, ViewerCommandKind::Other,
            [](const ViewerCommandTarget& target) { target.engine.settings().removeAllLights(); });
}

// --- Graphics ---

bool Viewer::mayAttach(bool pendingIsIgnored) const {
    const std::scoped_lock lock{state_->mutex};
    if (state_->graphicsError) {
        throw Error(std::format("the graphics failed: {}", *state_->graphicsError));
    }
    const std::shared_ptr<internal::RenderSession>& session = state_->session;
    if (session && !session->done.load() && !session->releaseRequested && !session->stopRequested) {
        if (pendingIsIgnored && session->attachPending) {
            return false;
        }
        throw Error("graphics are already attached");
    }
    return true;
}

void Viewer::start(std::shared_ptr<internal::RenderSession> session) {
    if (internal::startRenderThread(state_, std::move(session))) {
        return;
    }
    const std::string message = "libsolid is shutting down: the render threads were joined";
    {
        const std::scoped_lock lock{state_->mutex};
        state_->graphicsError = message;
        state_->events.emplace_back(GraphicsFailed{message});
    }
    state_->notify();
}

void Viewer::attachGraphics(GlBackend backend) {
    if (!mayAttach(true)) {
        return;
    }
    auto session = std::make_shared<internal::RenderSession>();
    // After a shut down, start() reports it: no context is needed for that.
    if (!internal::renderThreadsShutDown()) {
        try {
            session->context = internal::createSharedGlContext(backend);
            const internal::GlApi gl =
                internal::loadGlApi([context = session->context.get()](const char* name) {
                    return context->procAddress(name);
                });
            session->ring =
                std::make_unique<internal::FrameRing>(gl, session->context->toolkitContext());
        } catch (...) {
            const std::scoped_lock lock{state_->mutex};
            state_->attachRefused = true; // see isLoading()
            throw;
        }
    }
    session->attachPending = true;
    start(std::move(session));
}

void Viewer::attachEngine(std::unique_ptr<Engine> engine) {
    if (!engine) {
        throw Error("cannot attach a null engine");
    }
    if (!engine->isHeadless()) {
        throw Error("only a headless engine can be adopted: make others with an engine factory");
    }
    static_cast<void>(mayAttach(false));
    auto session = std::make_shared<internal::RenderSession>();
    session->engine = std::move(engine);
    start(std::move(session));
}

void Viewer::attachEngine(EngineFactory factory) {
    if (!factory) {
        throw Error("cannot attach an empty engine factory");
    }
    static_cast<void>(mayAttach(false));
    auto session = std::make_shared<internal::RenderSession>();
    session->factory = std::move(factory);
    session->attachPending = true;
    start(std::move(session));
}

bool Viewer::presentFrame() {
    std::shared_ptr<internal::RenderSession> session;
    std::pair<int, int> size;
    {
        const std::scoped_lock lock{state_->mutex};
        session = state_->session;
        if (!session || !session->ring || session->releaseRequested || !state_->size) {
            return false;
        }
        size = *state_->size;
    }
    const internal::FramePresentResult result = session->ring->present(size.first, size.second);
    if (result.tookFrame) {
        // The render thread may be waiting for this: taking the mutex it waits with, after
        // the ring changed, ensures that the wake-up is not lost.
        {
            const std::scoped_lock lock{state_->mutex};
        }
        state_->work.notify_all();
    }
    return result.presented;
}

void Viewer::releaseGraphics() {
    std::shared_ptr<internal::RenderSession> session;
    std::vector<internal::ViewerSnapshotRequest> snapshots;
    {
        const std::scoped_lock lock{state_->mutex};
        session = state_->session;
        if (!session || session->releaseRequested) {
            return;
        }
        session->releaseRequested = true;
        state_->releasedSinceOpen = true;
        snapshots.swap(state_->snapshots);
    }
    if (session->ring) {
        session->ring->releaseReader();
    }
    state_->work.notify_all();
    state_->settled.notify_all();
    internal::failSnapshots(snapshots, "the graphics are being released");
}

bool Viewer::hasGraphics() const noexcept {
    const std::scoped_lock lock{state_->mutex};
    return state_->session && !state_->session->done.load();
}

bool Viewer::releaseRequested() const noexcept {
    const std::scoped_lock lock{state_->mutex};
    return state_->session && state_->session->releaseRequested;
}

bool Viewer::isLoading() const noexcept {
    // Before the state mutex: the registry mutex comes first.
    if (internal::renderThreadsShutDown()) {
        return false;
    }
    const std::scoped_lock lock{state_->mutex};
    return internal::viewerLoading(*state_);
}

std::optional<std::string> Viewer::graphicsError() const {
    const std::scoped_lock lock{state_->mutex};
    return state_->graphicsError;
}

bool Viewer::waitUntilIdle(std::chrono::milliseconds timeout) const {
    // A huge timeout would overflow the deadline.
    constexpr std::chrono::milliseconds longest = std::chrono::hours{24 * 365};
    std::optional<bool> verdict;
    std::unique_lock lock{state_->mutex};
    const auto decided = [this, &verdict] {
        const std::shared_ptr<internal::RenderSession>& session = state_->session;
        if (state_->graphicsError || !session) {
            verdict = false;
        } else if (session->done.load()) {
            // Over: as asked, or else stopped by Runtime::joinRenderThreads().
            verdict = session->releaseRequested;
        } else if (session->releaseRequested) {
            return false; // wait for the end of the release
        } else if (session->idle && state_->commands.empty() && state_->snapshots.empty() &&
                   state_->size == session->appliedSize &&
                   !(session->frameOwed && !session->ring->hasUnconsumedFrame())) {
            verdict = true;
        }
        return verdict.has_value();
    };
    state_->settled.wait_for(lock, std::clamp(timeout, std::chrono::milliseconds::zero(), longest),
                             decided);
    return verdict.value_or(false);
}

/// Why no snapshot can be taken now, or nullptr. Requires ViewerState::mutex.
static const char* snapshotRefusal(const internal::ViewerState& state) noexcept {
    if (state.graphicsError) {
        return "the graphics failed";
    }
    if (!state.session || state.session->done.load()) {
        return "no graphics are attached";
    }
    if (state.session->releaseRequested || state.session->stopRequested) {
        return "the graphics are being released";
    }
    return nullptr;
}

std::future<Image> Viewer::requestSnapshot(bool transparent) {
    internal::ViewerSnapshotRequest request{.transparentBackground = transparent, .result = {}};
    std::future<Image> result = request.result.get_future();
    {
        const std::scoped_lock lock{state_->mutex};
        if (const char* const refusal = snapshotRefusal(*state_); refusal != nullptr) {
            request.result.set_exception(std::make_exception_ptr(Error(refusal)));
            return result;
        }
        state_->snapshots.push_back(std::move(request));
    }
    state_->work.notify_all();
    return result;
}

// --- Events and state ---

void Viewer::setNotifier(std::function<void()> notifier) {
    std::shared_ptr<const std::function<void()>> replacement;
    if (notifier) {
        replacement = std::make_shared<const std::function<void()>>(std::move(notifier));
    }
    {
        const std::scoped_lock lock{state_->mutex};
        state_->notifier.swap(replacement);
    }
    // The previous notifier is destroyed here, with no lock held: its destructor may take the
    // Python GIL.
}

std::vector<ViewerEvent> Viewer::drainEvents() {
    const std::scoped_lock lock{state_->mutex};
    return std::exchange(state_->events, {});
}

bool Viewer::needsRedraw() const noexcept {
    const std::scoped_lock lock{state_->mutex};
    const std::shared_ptr<internal::RenderSession>& session = state_->session;
    return session && session->ring && !session->releaseRequested &&
           session->ring->hasUnconsumedFrame();
}

NavigatorState Viewer::navigatorState() const {
    const std::scoped_lock lock{state_->navigatorMutex};
    return navigatorStateLocked(*state_);
}

SceneModel Viewer::sceneModel() const {
    const std::scoped_lock lock{state_->mutex};
    return state_->scene;
}

} // namespace solid
