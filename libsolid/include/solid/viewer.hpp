#pragma once

/// @file viewer.hpp
/// @brief Thread-safe facade used by the graphical frontends.
///
/// A Viewer accepts requests from any thread, applies them on the GL thread when a frame is
/// rendered, and reports what happened as events. It owns the Engine and the model navigator.

#include "solid/camera_controller.hpp"
#include "solid/errors.hpp"
#include "solid/export.hpp"
#include "solid/model_navigator.hpp"
#include "solid/scene_model.hpp"
#include "solid/types.hpp"

#include <atomic>
#include <cstddef>
#include <filesystem>
#include <functional>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <variant>
#include <vector>

namespace solid {

class Engine;

// --- Events ---

/// @brief Position of the current model inside its directory.
struct NavigatorState {
    std::optional<std::filesystem::path> current; ///< Selected file, if any.
    std::size_t index = 0;                        ///< Zero based position in the listing.
    std::size_t count = 0;                        ///< Number of files in the listing.

    /// @brief Member-wise comparison.
    bool operator==(const NavigatorState&) const = default;
};

/// @brief A model was loaded, or reloaded after graphics were attached again.
struct ModelLoaded {
    ModelInfo info; ///< The loaded model.
};

/// @brief A model could not be loaded.
struct LoadFailed {
    std::filesystem::path path; ///< The requested file.
    LoadError error;            ///< Why it failed.
};

/// @brief The navigator moved, or listed its directory again with a different result.
struct NavigatorChanged {
    NavigatorState state; ///< New position.
};

/// @brief A queued operation, or a frame, failed.
///
/// It is reported and does not stop later requests.
struct OperationFailed {
    std::string message; ///< Details.
};

/// @brief Notification delivered to the GUI through Viewer::drainEvents().
using ViewerEvent = std::variant<ModelLoaded, LoadFailed, NavigatorChanged, OperationFailed>;

// --- Viewer ---

/// @brief Thread-safe facade over an Engine.
///
/// Requests are queued, then applied in order by renderFrame(). Only the latest pending open
/// or navigation request is loaded. The queue is kept while graphics are detached, and the
/// scene is restored on the next engine. Listing a directory that cannot be read completely
/// is reported by OperationFailed.
///
/// @note Thread safety:
/// - request, input, event and query functions may be called from any thread;
/// - attachGraphics(), attachEngine(), renderFrame() and releaseGraphics() must be called
///   from the GL thread, with the context current;
/// - the destructor must not run concurrently with any other call;
/// - several viewers may be used at once from different threads, each with its own GL thread
///   (for example one window per render thread). The f3d work of all of them is serialized by
///   one process-wide lock, see Engine: attachGraphics(), renderFrame() and releaseGraphics()
///   can wait for a frame or a load of another viewer. The other functions never take that
///   lock, so a GUI thread that only queues requests and drains events never waits for a frame.
/// @warning Call releaseGraphics() on the GL thread before destroying the viewer (GTK: in
///          "unrealize" after make_current(); Qt: in the renderer destructor). Otherwise an
///          external engine without its context current is leaked.
/// @note Ownership: the viewer owns its Engine and its ModelNavigator. No callback is ever
///       made with a viewer lock held, and f3d is never called with one.
class SOLID_EXPORT Viewer {
public:
    /// @brief Creates a viewer without graphics.
    /// @param[in] filter Selects the files browsed by requestNext() and requestPrevious().
    ///            When empty, Runtime::isNavigableFileName is used.
    explicit Viewer(ModelNavigator::Filter filter = {});
    ~Viewer();

    Viewer(const Viewer&) = delete;
    Viewer& operator=(const Viewer&) = delete;
    Viewer(Viewer&&) = delete;
    Viewer& operator=(Viewer&&) = delete;

    /// @name Requests (any thread, no GL)
    /// @{

    /// @brief Loads @p path, replacing any pending open request, and makes it the navigator
    ///        position.
    ///
    /// The position is set even if the file does not exist: the load then fails, the navigator
    /// keeps showing the model loaded before, and requestNext() and requestPrevious() go on
    /// from the requested file. The outcome is reported by ModelLoaded or LoadFailed.
    /// @param[in] path The model file.
    /// @throws Error if the formats of f3d cannot be initialized (default filter only).
    void requestOpen(const std::filesystem::path& path);

    /// @brief Requests the next file of the directory, wrapping around.
    ///
    /// The directory is listed again only if it changed since it was last listed.
    /// @return false if there is no other file to show.
    /// @throws Error if the formats of f3d cannot be initialized (default filter only).
    bool requestNext();
    /// @brief Requests the previous file of the directory, wrapping around.
    /// @return false if there is no other file to show.
    /// @throws Error if the formats of f3d cannot be initialized (default filter only).
    bool requestPrevious();

    /// @brief Requests a framebuffer size in device pixels.
    ///
    /// Non-positive sizes are ignored, and only the latest pending size is applied.
    /// @param[in] widthPx Width in device pixels.
    /// @param[in] heightPx Height in device pixels.
    void requestResize(int widthPx, int heightPx);

    /// @brief Camera input, as in CameraController (ignored by headless engines).
    ///
    /// Consecutive updateGesture() calls are coalesced into the last one. Coordinates are in
    /// device pixels, from the top left.
    /// @see CameraController
    void beginGesture(GestureKind kind, double x, double y);
    /// @copydoc beginGesture
    void updateGesture(double x, double y);
    /// @copydoc beginGesture
    void endGesture();
    /// @copydoc beginGesture
    void scroll(double steps);
    /// @copydoc beginGesture
    void pinch(double scaleFactor, double centerX, double centerY);
    /// @copydoc beginGesture
    void rotate(double degrees);
    /// @copydoc beginGesture
    void resetView();
    /// @copydoc beginGesture
    void setStandardView(StandardView view);
    /// @brief Requests the switch to the orthographic projection, or back to perspective.
    /// @param[in] enabled true for orthographic (the scene.camera.orthographic option).
    void setOrthographic(bool enabled);

    /// @brief Requests RenderSettings::set().
    ///
    /// Errors are reported later through OperationFailed.
    /// @param[in] name f3d option name.
    /// @param[in] value The new value, or empty to unset an optional option.
    void requestSetOption(std::string name, std::optional<OptionValue> value);
    /// @brief Requests RenderSettings::setString().
    ///
    /// Errors are reported later through OperationFailed.
    /// @param[in] name f3d option name.
    /// @param[in] value Text in the f3d syntax of the option.
    void requestSetOptionString(std::string name, std::string value);

    /// @brief Requests a new light.
    /// @param[in] state Light parameters. An invalid value is reported later through
    ///            OperationFailed.
    /// @return The identifier that the light will have, valid immediately.
    LightId requestAddLight(const LightState& state);
    /// @brief Requests the update of a light.
    ///
    /// An unknown identifier or an invalid value is reported later through OperationFailed.
    /// @param[in] id Identifier returned by requestAddLight().
    /// @param[in] state New parameters.
    void requestUpdateLight(LightId id, const LightState& state);
    /// @brief Requests the removal of a light.
    ///
    /// An unknown identifier is reported later through OperationFailed.
    /// @param[in] id Identifier returned by requestAddLight().
    void requestRemoveLight(LightId id);
    /// @brief Requests the removal of every libsolid light.
    void requestRemoveAllLights();
    /// @}

    /// @name Graphics (GL thread, context current)
    /// @{

    /// @brief Creates an external engine. The scene is restored by the next renderFrame().
    /// @param[in] backend The kind of context to look for; Auto probes EGL, then GLX.
    /// @throws ContextError if no context of the requested kind is current.
    /// @throws Error if graphics are already attached.
    void attachGraphics(GlBackend backend = GlBackend::Auto);

    /// @brief Adopts @p engine, for example an offscreen or a headless one.
    ///
    /// Its state is replaced by the scene of the viewer at the next renderFrame().
    /// @param[in] engine The engine, whose ownership passes to the viewer.
    /// @throws Error if @p engine is null or graphics are already attached.
    void attachEngine(std::unique_ptr<Engine> engine);

    /// @brief Applies the queued requests, then draws.
    ///
    /// Failures are reported as OperationFailed and never thrown. The events of one call are
    /// published together, after the scene snapshot (see sceneModel()).
    /// @return true if a frame was drawn; false without graphics (the requests stay queued),
    ///         with a headless engine, or if rendering failed.
    bool renderFrame();

    /// @brief Saves the scene and destroys the engine. No effect without graphics.
    ///
    /// The engine is destroyed even if saving the scene throws.
    void releaseGraphics();

    /// @brief Whether an engine is attached.
    [[nodiscard]] bool hasGraphics() const noexcept;
    /// @}

    /// @name Events and state (any thread)
    /// @{

    /// @brief Sets the callback called whenever events are pending, or removes it when empty.
    ///
    /// It is called from the thread producing the events, with no viewer lock held, and should
    /// only schedule a drainEvents() on the GUI thread. A call already running may outlive its
    /// replacement. A std::exception thrown by it is caught and logged.
    /// @param[in] notifier The callback; it must not block.
    void setNotifier(std::function<void()> notifier);

    /// @brief Takes the pending events.
    /// @return The events, oldest first. Each event is delivered once.
    [[nodiscard]] std::vector<ViewerEvent> drainEvents();

    /// @brief Whether requests are waiting for renderFrame(): a frame should be scheduled.
    [[nodiscard]] bool needsRedraw() const noexcept;

    /// @brief Position inside the directory of the model being loaded.
    /// @return The requested file as soon as it is requested, or the model actually shown if
    ///         loading the requested file failed.
    [[nodiscard]] NavigatorState navigatorState() const;

    /// @brief The scene as of the last renderFrame() or releaseGraphics().
    /// @return The scene, empty before the first of them.
    [[nodiscard]] SceneModel sceneModel() const;
    /// @}

private:
    /// @cond INTERNAL
    struct Commands; ///< Queue of pending requests, defined in viewer.cpp.

    /// Moves the navigator cursor and queues the load. @return Whether a load was queued.
    bool navigate(bool forward);
    /// Reads the f3d formats before a lock is taken (default filter only).
    void prepareNavigation() const;
    /// Command loading @p file, which records the outcome in the navigator state.
    [[nodiscard]] std::function<void(Engine&, std::vector<ViewerEvent>&)>
    openCommand(std::filesystem::path file);
    /// Updates loadedState_ and failed_ after a load, and emits NavigatorChanged if needed.
    /// @param[in] file The file that was loaded, or that failed to.
    /// @param[in] failure The reason of the failure, or an empty optional on success.
    /// @param[in,out] events Receives the NavigatorChanged event, if any.
    void noteOpenResult(const std::filesystem::path& file, std::optional<LoadErrorKind> failure,
                        std::vector<ViewerEvent>& events);
    /// Converts the scan error of the navigator into an event, if it is worth reporting.
    [[nodiscard]] std::optional<OperationFailed> takeScanProblem();
    /// navigatorState() for a caller holding navigatorMutex_.
    [[nodiscard]] NavigatorState navigatorStateLocked() const;
    /// Appends events to the pending ones.
    void emit(std::vector<ViewerEvent> events);
    /// Calls the notifier, if any, with no lock held.
    void notify();

    // Locking: navigatorMutex_ is taken before mutex_. engine_ and restorePending_ belong to
    // the GL thread and are not guarded. f3d is never called with a lock held: the formats of
    // the default navigator filter are read (prepareNavigation()) before a lock is taken, and
    // engine calls run on the GL thread without any.
    const bool defaultFilter_;          ///< Whether navigator_ uses the f3d formats.
    mutable std::mutex navigatorMutex_; ///< Guards navigator_, loadedState_ and failed_.
    ModelNavigator navigator_;          ///< Browsing cursor: the file last requested.
    /// State of the model actually shown, kept while the cursor's file could not be loaded.
    std::optional<NavigatorState> loadedState_;
    std::optional<std::filesystem::path> failed_; ///< The cursor's file, if its load failed.

    mutable std::mutex mutex_;                              ///< Guards commands_ to nextLightId_.
    std::unique_ptr<Commands> commands_;                    ///< Pending requests.
    std::vector<ViewerEvent> events_;                       ///< Events not yet drained.
    std::shared_ptr<const std::function<void()>> notifier_; ///< Shared, to be called unlocked.
    SceneModel scene_;                                      ///< Last published scene.
    LightId nextLightId_ = 1; ///< Next identifier given by requestAddLight().

    std::atomic<bool> needsRedraw_{false}; ///< Requests are pending.
    std::atomic<bool> hasGraphics_{false}; ///< engine_ is set.

    std::unique_ptr<Engine> engine_;              ///< GL thread only.
    bool restorePending_ = false;                 ///< The engine must still restore scene_.
    std::optional<std::pair<int, int>> lastSize_; ///< Re-applied to a re-attached engine.
    /// @endcond
};

} // namespace solid
