// Viewer: queues requests from any thread and applies them on the GL thread in renderFrame().
//
// Two mutexes guard the state (see the lock order in viewer.hpp). Events produced while the
// engine runs are collected in a local list and published once, after the scene snapshot, so
// that a handler never sees an event without its matching scene.

#include "solid/viewer.hpp"

#include "solid/engine.hpp"
#include "solid/runtime.hpp"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <exception>
#include <format>
#include <iterator>
#include <print>
#include <system_error>
#include <utility>

namespace solid {

// --- Command queue ---

/// Events collected while one batch of commands runs, published together by renderFrame().
using ViewerEvents = std::vector<ViewerEvent>;

/// How the queue treats a command when it is pushed.
enum class ViewerCommandKind : std::uint8_t {
    Open,          ///< Replaces any pending open command.
    GestureUpdate, ///< Replaces a directly preceding update.
    Other          ///< Kept as is, in order.
};

/// A queued operation on the engine, with the events it may produce.
struct ViewerCommand final {
    ViewerCommandKind kind;                            ///< How the queue treats the command.
    std::function<void(Engine&, ViewerEvents&)> apply; ///< Runs on the GL thread, no lock held.
};

/// Pending requests. The queue and the size are guarded by Viewer::mutex_.
struct Viewer::Commands {
    std::deque<ViewerCommand> queue;         ///< Commands in request order.
    std::optional<std::pair<int, int>> size; ///< Latest requested size, applied before the queue.

    /// Queues a command, dropping the ones it supersedes. Requires Viewer::mutex_.
    void push(ViewerCommandKind kind, std::function<void(Engine&, ViewerEvents&)> apply) {
        if (kind == ViewerCommandKind::Open) {
            // Only the latest target is worth loading: drop the earlier ones.
            std::erase_if(queue, [](const ViewerCommand& entry) {
                return entry.kind == ViewerCommandKind::Open;
            });
        } else if (kind == ViewerCommandKind::GestureUpdate && !queue.empty() &&
                   queue.back().kind == ViewerCommandKind::GestureUpdate) {
            // Positions are absolute, so consecutive updates collapse into the last one.
            queue.pop_back();
        }
        queue.push_back({kind, std::move(apply)});
    }

    /// Locks the viewer, queues one command and raises the redraw flag.
    static void enqueue(Viewer& viewer, ViewerCommandKind kind,
                        std::function<void(Engine&, ViewerEvents&)> apply) {
        const std::scoped_lock lock{viewer.mutex_};
        viewer.commands_->push(kind, std::move(apply));
        viewer.needsRedraw_.store(true);
    }
};

/// Wraps a camera operation into a command. A headless engine has no camera: it is skipped.
template <typename Operation>
static std::function<void(Engine&, ViewerEvents&)> cameraCommand(Operation operation) {
    return [operation = std::move(operation)](Engine& engine, ViewerEvents&) {
        if (!engine.isHeadless()) {
            operation(engine.camera());
        }
    };
}

// --- Navigation ---

Viewer::Viewer(ModelNavigator::Filter filter)
    : defaultFilter_(!filter), navigator_(std::move(filter)),
      commands_(std::make_unique<Commands>()) {}

Viewer::~Viewer() = default;

void Viewer::prepareNavigation() const {
    if (defaultFilter_) {
        // The default filter reads the formats of f3d, whose first use initializes it. That must
        // happen before any lock is taken: afterwards the formats are cached.
        static_cast<void>(Runtime::supportedFormats());
    }
}

std::function<void(Engine&, ViewerEvents&)> Viewer::openCommand(std::filesystem::path file) {
    return [this, file = std::move(file)](Engine& engine, ViewerEvents& events) {
        if (const auto result = engine.open(file)) {
            events.emplace_back(ModelLoaded{*result});
            noteOpenResult(file, std::nullopt, events);
        } else {
            events.emplace_back(LoadFailed{file, result.error()});
            noteOpenResult(file, result.error().kind, events);
        }
    };
}

void Viewer::noteOpenResult(const std::filesystem::path& file, std::optional<LoadErrorKind> failure,
                            ViewerEvents& events) {
    const std::scoped_lock lock{navigatorMutex_};
    const NavigatorState before = navigatorStateLocked();
    if (!failure) {
        const std::optional<std::filesystem::path> cursor = navigator_.current();
        if (cursor == file) {
            loadedState_ = NavigatorState{file, navigator_.index(), navigator_.count()};
        } else {
            // A newer request already moved the cursor: only a file of the cursor's directory
            // has a position in its listing.
            const bool sameDirectory = cursor && cursor->parent_path() == file.parent_path();
            loadedState_ =
                NavigatorState{file, sameDirectory ? navigator_.indexOf(file).value_or(0) : 0,
                               sameDirectory ? navigator_.count() : 1};
        }
        if (failed_ == file) {
            failed_.reset();
        }
    } else {
        if (*failure == LoadErrorKind::ModelCleared) {
            loadedState_.reset(); // the scene is empty now
        }
        if (navigator_.current() == file) {
            failed_ = file; // otherwise a newer request already moved the cursor
        }
    }
    const NavigatorState after = navigatorStateLocked();
    if (after != before) {
        events.emplace_back(NavigatorChanged{after});
    }
}

std::optional<OperationFailed> Viewer::takeScanProblem() {
    const std::optional<std::error_code> error = navigator_.takeScanError();
    const std::optional<std::filesystem::path> current = navigator_.current();
    // A missing directory is already reported by the failed load of its file.
    if (!error || !current || *error == std::errc::no_such_file_or_directory ||
        *error == std::errc::not_a_directory) {
        return std::nullopt;
    }
    return OperationFailed{std::format("cannot list the directory '{}': {}",
                                       current->parent_path().string(), error->message())};
}

void Viewer::requestOpen(const std::filesystem::path& path) {
    prepareNavigation();
    std::error_code error;
    std::filesystem::path file = std::filesystem::absolute(path, error);
    if (error) {
        file = path;
    }
    {
        const std::scoped_lock navigatorLock{navigatorMutex_};
        navigator_.setCurrent(file);
        failed_.reset();
        const NavigatorState state = navigatorStateLocked();
        const std::optional<OperationFailed> problem = takeScanProblem();
        const std::scoped_lock lock{mutex_};
        commands_->push(ViewerCommandKind::Open, openCommand(file));
        events_.emplace_back(NavigatorChanged{state});
        if (problem) {
            events_.emplace_back(*problem);
        }
        needsRedraw_.store(true);
    }
    notify();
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
        const std::scoped_lock navigatorLock{navigatorMutex_};
        const NavigatorState before = navigatorStateLocked();
        const auto target = forward ? navigator_.next() : navigator_.previous();
        // Compared with what is shown, not with the previous cursor position: a failed load
        // leaves the cursor on a file that is not displayed.
        load = target.has_value() && target != before.current;
        if (load) {
            failed_.reset();
        }
        const NavigatorState state = navigatorStateLocked();
        const bool changed = state != before;
        const std::optional<OperationFailed> problem = takeScanProblem();
        notifyNeeded = changed || problem.has_value();

        const std::scoped_lock lock{mutex_};
        if (load) {
            commands_->push(ViewerCommandKind::Open, openCommand(*target));
            needsRedraw_.store(true);
        }
        if (changed) {
            events_.emplace_back(NavigatorChanged{state});
        }
        if (problem) {
            events_.emplace_back(*problem);
        }
    }
    if (notifyNeeded) {
        notify();
    }
    return load;
}

// --- Requests ---

void Viewer::requestResize(int widthPx, int heightPx) {
    if (widthPx <= 0 || heightPx <= 0) {
        return;
    }
    const std::scoped_lock lock{mutex_};
    commands_->size = {widthPx, heightPx};
    needsRedraw_.store(true);
}

void Viewer::beginGesture(GestureKind kind, double x, double y) {
    Commands::enqueue(
        *this, ViewerCommandKind::Other,
        cameraCommand([kind, x, y](CameraController& camera) { camera.beginGesture(kind, x, y); }));
}

void Viewer::updateGesture(double x, double y) {
    Commands::enqueue(
        *this, ViewerCommandKind::GestureUpdate,
        cameraCommand([x, y](CameraController& camera) { camera.updateGesture(x, y); }));
}

void Viewer::endGesture() {
    Commands::enqueue(*this, ViewerCommandKind::Other,
                      cameraCommand([](CameraController& camera) { camera.endGesture(); }));
}

void Viewer::scroll(double steps) {
    Commands::enqueue(*this, ViewerCommandKind::Other,
                      cameraCommand([steps](CameraController& camera) { camera.scroll(steps); }));
}

void Viewer::pinch(double scaleFactor, double centerX, double centerY) {
    Commands::enqueue(*this, ViewerCommandKind::Other,
                      cameraCommand([scaleFactor, centerX, centerY](CameraController& camera) {
                          camera.pinch(scaleFactor, centerX, centerY);
                      }));
}

void Viewer::rotate(double degrees) {
    Commands::enqueue(
        *this, ViewerCommandKind::Other,
        cameraCommand([degrees](CameraController& camera) { camera.rotate(degrees); }));
}

void Viewer::resetView() {
    Commands::enqueue(*this, ViewerCommandKind::Other,
                      cameraCommand([](CameraController& camera) { camera.resetView(); }));
}

void Viewer::setStandardView(StandardView view) {
    Commands::enqueue(
        *this, ViewerCommandKind::Other,
        cameraCommand([view](CameraController& camera) { camera.setStandardView(view); }));
}

void Viewer::setOrthographic(bool enabled) {
    // Goes through the option, so that headless engines record it in the scene as well.
    requestSetOption("scene.camera.orthographic", OptionValue{enabled});
}

void Viewer::requestSetOption(std::string name, std::optional<OptionValue> value) {
    Commands::enqueue(*this, ViewerCommandKind::Other,
                      [name = std::move(name), value = std::move(value)](
                          Engine& engine, ViewerEvents&) { engine.settings().set(name, value); });
}

void Viewer::requestSetOptionString(std::string name, std::string value) {
    Commands::enqueue(
        *this, ViewerCommandKind::Other,
        [name = std::move(name), value = std::move(value)](Engine& engine, ViewerEvents&) {
            engine.settings().setString(name, value);
        });
}

LightId Viewer::requestAddLight(const LightState& state) {
    const std::scoped_lock lock{mutex_};
    const LightId id = nextLightId_++;
    commands_->push(ViewerCommandKind::Other, [id, state](Engine& engine, ViewerEvents&) {
        engine.settings().addLight(state, id);
    });
    needsRedraw_.store(true);
    return id;
}

void Viewer::requestUpdateLight(LightId id, const LightState& state) {
    Commands::enqueue(*this, ViewerCommandKind::Other, [id, state](Engine& engine, ViewerEvents&) {
        engine.settings().updateLight(id, state);
    });
}

void Viewer::requestRemoveLight(LightId id) {
    Commands::enqueue(*this, ViewerCommandKind::Other,
                      [id](Engine& engine, ViewerEvents&) { engine.settings().removeLight(id); });
}

void Viewer::requestRemoveAllLights() {
    Commands::enqueue(*this, ViewerCommandKind::Other,
                      [](Engine& engine, ViewerEvents&) { engine.settings().removeAllLights(); });
}

// --- Graphics (GL thread) ---

void Viewer::attachGraphics(GlBackend backend) {
    if (engine_) {
        throw Error("graphics are already attached");
    }
    attachEngine(Engine::createExternal(backend));
}

void Viewer::attachEngine(std::unique_ptr<Engine> engine) {
    if (!engine) {
        throw Error("cannot attach a null engine");
    }
    if (engine_) {
        throw Error("graphics are already attached");
    }
    engine_ = std::move(engine);
    // The scene is restored by the next renderFrame(), when the toolkit has bound its
    // framebuffer.
    restorePending_ = true;
    hasGraphics_.store(true);
    needsRedraw_.store(true);
}

bool Viewer::renderFrame() {
    if (!engine_) {
        return false;
    }
    std::deque<ViewerCommand> batch;
    std::optional<std::pair<int, int>> size;
    {
        const std::scoped_lock lock{mutex_};
        batch.swap(commands_->queue);
        size = std::exchange(commands_->size, std::nullopt);
        // Cleared under the lock, so that a request queued after the swap raises it again.
        needsRedraw_.store(false);
    }

    ViewerEvents events;
    const auto guarded = [&events](const auto& operation) {
        try {
            operation();
            return true;
        } catch (const std::exception& exception) {
            events.emplace_back(OperationFailed{exception.what()});
            return false;
        }
    };

    // The size comes first because it determines how a model is framed. A new engine starts
    // with the size that was requested last.
    if (size) {
        lastSize_ = size;
    } else if (restorePending_) {
        size = lastSize_;
    }
    if (size && !engine_->isHeadless()) {
        guarded([&] { engine_->resize(size->first, size->second); });
    }
    if (restorePending_) {
        restorePending_ = false;
        const SceneModel saved = sceneModel();
        guarded([&] {
            if (const auto result = engine_->restore(saved); !result) {
                events.emplace_back(
                    LoadFailed{saved.modelPath.value_or(std::filesystem::path{}), result.error()});
            } else if (auto info = engine_->modelInfo()) {
                events.emplace_back(ModelLoaded{*std::move(info)});
            }
        });
    }
    for (const ViewerCommand& command : batch) {
        guarded([&] { command.apply(*engine_, events); });
    }

    bool drawn = false;
    if (!engine_->isHeadless()) {
        drawn = guarded([&] { engine_->render(); });
    }

    // Published before the events, so that their handlers see the matching scene.
    guarded([&] {
        SceneModel scene = engine_->sceneModel();
        const std::scoped_lock lock{mutex_};
        scene_ = std::move(scene);
    });
    if (!events.empty()) {
        emit(std::move(events));
        notify();
    }
    return drawn;
}

void Viewer::releaseGraphics() {
    if (!engine_) {
        return;
    }
    // The engine goes away on every path, even if saving the scene fails: a Viewer that kept
    // it would make the next renderer skip the attach and draw on a dead context. The engine
    // destructor leaks it, with a warning, if its context is not current.
    const auto detach = [this]() noexcept {
        engine_.reset();
        restorePending_ = false;
        hasGraphics_.store(false);
    };
    try {
        // Before its first frame the engine does not hold the scene yet: scene_ is still the
        // one to restore.
        if (!restorePending_) {
            SceneModel scene = engine_->sceneModel();
            const std::scoped_lock lock{mutex_};
            scene_ = std::move(scene);
        }
    } catch (...) {
        detach();
        throw;
    }
    detach();
}

bool Viewer::hasGraphics() const noexcept {
    return hasGraphics_.load();
}

// --- Events and state ---

void Viewer::setNotifier(std::function<void()> notifier) {
    std::shared_ptr<const std::function<void()>> replacement;
    if (notifier) {
        replacement = std::make_shared<const std::function<void()>>(std::move(notifier));
    }
    {
        const std::scoped_lock lock{mutex_};
        notifier_.swap(replacement);
    }
    // The previous notifier is destroyed here, with no lock held: its destructor may take the
    // Python GIL.
}

std::vector<ViewerEvent> Viewer::drainEvents() {
    const std::scoped_lock lock{mutex_};
    return std::exchange(events_, {});
}

bool Viewer::needsRedraw() const noexcept {
    return needsRedraw_.load();
}

NavigatorState Viewer::navigatorState() const {
    const std::scoped_lock lock{navigatorMutex_};
    return navigatorStateLocked();
}

SceneModel Viewer::sceneModel() const {
    const std::scoped_lock lock{mutex_};
    return scene_;
}

NavigatorState Viewer::navigatorStateLocked() const {
    const std::optional<std::filesystem::path> cursor = navigator_.current();
    if (failed_ && cursor == failed_) {
        // The file the cursor is on could not be loaded: what is shown is the model loaded
        // before it, with the position it had then (it may be in another directory).
        return loadedState_.value_or(NavigatorState{std::nullopt, 0, navigator_.count()});
    }
    return {cursor, navigator_.index(), navigator_.count()};
}

void Viewer::emit(std::vector<ViewerEvent> events) {
    const std::scoped_lock lock{mutex_};
    std::ranges::move(events, std::back_inserter(events_));
}

void Viewer::notify() {
    std::shared_ptr<const std::function<void()>> notifier;
    {
        const std::scoped_lock lock{mutex_};
        notifier = notifier_;
    }
    if (!notifier) {
        return;
    }
    try {
        (*notifier)();
    } catch (const std::exception& exception) {
        std::println(stderr, "libsolid: error: the viewer notifier threw: {}", exception.what());
    }
}

} // namespace solid
