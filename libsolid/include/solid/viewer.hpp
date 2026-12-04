#pragma once

/// @file viewer.hpp
/// @brief Thread-safe facade used by the graphical frontends.
///
/// A Viewer accepts requests from any thread, applies them on a render thread of its own, and
/// reports what happened as events. The toolkit thread only presents the newest finished frame.

#include "solid/camera_controller.hpp"
#include "solid/errors.hpp"
#include "solid/export.hpp"
#include "solid/model_navigator.hpp"
#include "solid/scene_model.hpp"
#include "solid/types.hpp"

#include <chrono>
#include <cstddef>
#include <filesystem>
#include <functional>
#include <future>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

namespace solid {

class Engine;

namespace internal {
/// @cond INTERNAL
/// Opaque here: defined in the private header internal/render_thread.hpp, never installed.
struct RenderSession;
struct ViewerState;
/// @endcond
} // namespace internal

// --- Events ---

/// @brief Position of the current model inside its directory.
struct NavigatorState {
    std::optional<std::filesystem::path> current; ///< Selected file, if any.
    std::size_t index = 0;                        ///< Zero based position in the listing.
    std::size_t count = 0;                        ///< Number of files in the listing.

    /// @brief Member-wise comparison.
    bool operator==(const NavigatorState&) const = default;
};

/// @brief A model is about to be loaded: for a request, a navigation or the restore of the scene
///        after graphics were attached again.
///
/// Published, and the notifier called, before the load starts; the events of what was done
/// before it are published by then. One ModelLoaded or LoadFailed follows, unless the load is
/// cut short by an error reported as OperationFailed, by the destruction of the viewer or by
/// Runtime::joinRenderThreads().
/// @see Viewer::isLoading()
struct LoadStarted {
    std::filesystem::path path; ///< The file being loaded.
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

/// @brief The graphics could not be set up: the render thread has no engine.
///
/// Reported once. The viewer then refuses every attach, see Viewer::graphicsError().
struct GraphicsFailed {
    std::string message; ///< Details.
};

/// @brief Notification delivered to the GUI through Viewer::drainEvents().
using ViewerEvent = std::variant<ModelLoaded, LoadFailed, NavigatorChanged, OperationFailed,
                                 GraphicsFailed, LoadStarted>;

// --- Viewer ---

/// @brief Thread-safe facade over an Engine that runs on a render thread of its own.
///
/// Attaching graphics starts the render thread, which owns the Engine: it applies the queued
/// requests in order, as soon as they are made, and draws. With a toolkit context
/// (attachGraphics()), it draws into textures of an OpenGL context that shares objects with
/// that of the toolkit, and presentFrame() copies the newest finished one on the toolkit
/// thread. Only the latest pending open or navigation request is loaded. The queue is kept
/// while graphics are detached, and the scene is restored on the next engine. Listing a
/// directory that cannot be read completely is reported by OperationFailed.
///
/// Frames. While a published frame waits to be presented, no other one is drawn for camera
/// input, options or resizes (the requests are still applied), except after a load, whose
/// frame replaces it. Nothing is drawn into the frames of the toolkit before a size has been
/// requested.
///
/// @note Thread safety:
/// - request, input, event and query functions may be called from any thread;
/// - attachGraphics(), presentFrame() and releaseGraphics() must be called from the toolkit
///   thread, with its context current;
/// - attachEngine() needs no context; do not call two attach functions at the same time;
/// - the destructor must not run concurrently with any other call;
/// - none of these functions waits for the render thread or takes the f3d lock of the engines
///   (see Engine): only waitUntilIdle() and the futures of requestSnapshot() wait.
/// @warning Call releaseGraphics() with the toolkit context current before destroying the
///          viewer (GTK: in "unrealize" after make_current(); Qt: in the renderer destructor).
///          Otherwise a framebuffer object of that context may be leaked.
/// @warning Runtime::joinRenderThreads() must be called before the toolkit application or its
///          display is destroyed, and before the process exits.
/// @note Ownership: the viewer shares its state with its render threads, which own their Engine.
///       No callback is ever made with a viewer lock held, and f3d is never called with one.
class SOLID_EXPORT Viewer {
public:
    /// @brief Creates a viewer without graphics.
    /// @param[in] filter Selects the files browsed by requestNext() and requestPrevious().
    ///            When empty, Runtime::isNavigableFileName is used.
    explicit Viewer(ModelNavigator::Filter filter = {});

    /// @brief Never waits: the render thread, if any, is told to stop and is left to
    ///        Runtime::joinRenderThreads().
    ///
    /// The queued requests are dropped, so that only a load already started is finished. The
    /// notifier is removed; a call of it already running may outlive the viewer.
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

    /// @name Graphics
    /// @{

    /// @brief Creates the engine of the viewer on a new render thread.
    using EngineFactory = std::function<std::unique_ptr<Engine>()>;

    /// @brief Starts a render thread drawing for the toolkit context current on this thread.
    ///
    /// The shared context is created before this returns; the engine is created afterwards, on
    /// the render thread, and a failure there is reported by GraphicsFailed. While a previous
    /// attach is still being released, the new thread waits for it before creating its engine.
    /// Does nothing while an earlier attach has not created its engine yet. After
    /// Runtime::joinRenderThreads(), only reports GraphicsFailed.
    /// @param[in] backend The kind of context to look for; Auto probes EGL, then GLX.
    /// @throws ContextError if no context of the requested kind is current, or none can share
    ///         its objects.
    /// @throws Error if graphics are already attached, or after GraphicsFailed.
    void attachGraphics(GlBackend backend = GlBackend::Auto);

    /// @brief Starts a render thread that adopts a headless @p engine.
    ///
    /// Its state is replaced by the scene of the viewer. There is nothing to present.
    /// @param[in] engine The engine, whose ownership passes to the viewer. It is destroyed if
    ///            the call throws.
    /// @throws Error if @p engine is null or not headless (the context of another engine belongs
    ///         to the thread that made it: use an EngineFactory), if graphics are already
    ///         attached, or after GraphicsFailed.
    /// @note After Runtime::joinRenderThreads() it does not throw: it only reports
    ///       GraphicsFailed (see graphicsError()), and @p engine is destroyed.
    void attachEngine(std::unique_ptr<Engine> engine);

    /// @brief Starts a render thread whose engine is made there by @p factory.
    ///
    /// For engines with their own context (Engine::createOffscreen()) or none. Nothing is
    /// presented; a non-headless engine renders after each batch of requests. A factory that
    /// throws or returns null is reported by GraphicsFailed.
    /// @param[in] factory Called once, on the render thread.
    /// @throws Error if @p factory is empty, if graphics are already attached, or after
    ///         GraphicsFailed.
    /// @note After Runtime::joinRenderThreads() it only reports GraphicsFailed: @p factory is
    ///       destroyed without being called.
    void attachEngine(EngineFactory factory);

    /// @brief Copies the newest finished frame into the bound draw framebuffer.
    ///
    /// The destination has the latest size given to requestResize(); a frame of another size is
    /// scaled to it. The same frame is presented again until a newer one is ready. The draw
    /// framebuffer must not be multisampled. Never waits for the render thread.
    /// @return false, with the framebuffer untouched, before the first frame, without toolkit
    ///         graphics, once their release was asked for, or if the toolkit context recorded
    ///         at attach is not current.
    bool presentFrame();

    /// @brief Asks for the engine to be destroyed. No effect without graphics, or if already
    ///        asked.
    ///
    /// Does not wait. The toolkit side objects are freed at once if the toolkit context is
    /// current, else leaked. The render thread then finishes what it started, saves the scene
    /// (final in sceneModel() once hasGraphics() is false), destroys the engine and the shared
    /// context, and calls the notifier.
    ///
    /// @note Do not guard this call with hasGraphics(): after Runtime::joinRenderThreads() it
    ///       is false while the toolkit side objects still exist, and this call frees them.
    void releaseGraphics();

    /// @brief Whether a render thread is attached: from the attach until the release is complete
    ///        (or the attach failed).
    [[nodiscard]] bool hasGraphics() const noexcept;

    /// @brief Whether releaseGraphics() was called for the latest attach.
    [[nodiscard]] bool releaseRequested() const noexcept;

    /// @brief Whether a model is being loaded or waits to be: what a spinner shows.
    ///
    /// True from an accepted open or navigation request (already when the request function
    /// returns), and from an attach that has a model to restore, until the outcome of the last
    /// pending load is published: it stays true between consecutive loads, and is false when
    /// the handler of the last ModelLoaded or LoadFailed runs. A request made while no
    /// graphics are attached is queued and counts too.
    ///
    /// False when nothing is going to load: releaseGraphics() makes it false, although a load
    /// already running finishes and a queued request is kept, until the next request or
    /// attach. It is also false after GraphicsFailed, after attachGraphics() threw for the
    /// lack of a context (until an attach succeeds), and after Runtime::joinRenderThreads().
    [[nodiscard]] bool isLoading() const noexcept;

    /// @brief Why the graphics failed, if they did. Latched for the life of the viewer.
    [[nodiscard]] std::optional<std::string> graphicsError() const;

    /// @brief Waits until the requests are applied and their events published, or until a
    ///        release that was asked for is complete.
    ///
    /// A frame that the toolkit has not presented does not count. Must not be called from the
    /// notifier.
    /// @param[in] timeout The longest wait.
    /// @return false on timeout, without graphics, or after GraphicsFailed.
    [[nodiscard]] bool waitUntilIdle(std::chrono::milliseconds timeout) const;

    /// @brief Renders the scene to memory on the render thread, after the requests made before.
    ///
    /// The future holds an Error at once without graphics, after GraphicsFailed or once a
    /// release was asked for; a pending one gets it when the graphics are released or the
    /// viewer destroyed. It also holds the errors of Engine::snapshot(). Do not wait for it in
    /// the notifier.
    /// @param[in] transparent Leaves the background transparent instead of drawing it.
    /// @return An RGBA image whose first row is the top of the picture.
    [[nodiscard]] std::future<Image> requestSnapshot(bool transparent = false);
    /// @}

    /// @name Events and state (any thread)
    /// @{

    /// @brief Sets the callback called whenever events are pending, or removes it when empty.
    ///
    /// It is called from the thread producing the events (the render thread, or the one making
    /// a request) when events are pending, when a frame becomes ready to be presented (see
    /// needsRedraw()) and when a release completes. No viewer lock is held, and it should only
    /// schedule that work on the GUI thread. A call already running may outlive its
    /// replacement. A std::exception thrown by it is caught and logged.
    /// @param[in] notifier The callback; it must not block.
    void setNotifier(std::function<void()> notifier);

    /// @brief Takes the pending events.
    /// @return The events, oldest first. Each event is delivered once.
    [[nodiscard]] std::vector<ViewerEvent> drainEvents();

    /// @brief Whether a frame newer than the last presented one is ready: presentFrame() should
    ///        be scheduled. Always false without toolkit graphics.
    [[nodiscard]] bool needsRedraw() const noexcept;

    /// @brief Position inside the directory of the model being loaded.
    /// @return The requested file as soon as it is requested, or the model actually shown if
    ///         loading the requested file failed.
    [[nodiscard]] NavigatorState navigatorState() const;

    /// @brief The scene as of the last batch of requests applied, or the last release.
    /// @return The scene, empty before the first of them.
    [[nodiscard]] SceneModel sceneModel() const;
    /// @}

private:
    /// @cond INTERNAL
    /// Moves the navigator cursor and queues the load. @return Whether a load was queued.
    bool navigate(bool forward);
    /// Reads the f3d formats before a lock is taken (default filter only).
    void prepareNavigation() const;
    /// Whether a new attach may start; throws if it must be refused.
    [[nodiscard]] bool mayAttach(bool pendingIsIgnored) const;
    /// Starts the thread of @p session, or reports GraphicsFailed after a shut down.
    void start(std::shared_ptr<internal::RenderSession> session);

    /// Everything the render threads use, which may outlive the viewer.
    std::shared_ptr<internal::ViewerState> state_;
    /// @endcond
};

} // namespace solid
