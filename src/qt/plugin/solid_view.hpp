#pragma once

/// @file solid_view.hpp
/// @brief SolidView, the Qt Quick item that shows a 3D model rendered by libsolid.
///
/// Threading argument
/// ------------------
/// Qt Quick (OpenGL scene graph, threaded render loop) runs two kinds of code:
/// - the GUI thread: the QML engine, this item and its invokables (every public function below
///   except those documented otherwise);
/// - the render thread of the window, with the OpenGL context current: the renderer
///   (createRenderer(), createFramebufferObject(), render() and its destructor). While
///   synchronize() runs, the GUI thread is blocked.
///
/// libsolid loads and draws on a third thread, one per Viewer, with an OpenGL context shared
/// with the one of the window (see solid::Viewer). The renderer only copies the newest finished
/// frame into the framebuffer object of the item, so neither a long load nor another window
/// delays Qt Quick: the last frame stays on screen meanwhile. The notifier of the Viewer may be
/// called from any thread, the one of libsolid in particular.
///
/// The item and the renderer share one solid::Viewer through a std::shared_ptr. Only the
/// renderer calls the graphics functions (attachGraphics() in render() when there are none or
/// they are being released, presentFrame() in every render(), releaseGraphics() in its
/// destructor), always on the render thread with the context current. The Viewer is destroyed
/// by whoever drops the last reference, after releaseGraphics(): the renderer when it outlives
/// the item, the item otherwise. Its destructor does not wait for the thread of libsolid, so
/// closing a window never blocks, even during a load. The application calls
/// solid::Runtime::joinRenderThreads() before it destroys the Qt application.
///
/// Nothing ever touches the item from a foreign thread. The notifier only calls
/// ViewerLink::wake(), which posts a function to the event loop of the application. That
/// function runs on the GUI thread, holds the link (not the item) and reaches the item through
/// a QPointer: if the item was destroyed, the pointer is null and nothing happens. The
/// destructor of the item also clears the notifier of the Viewer, which the renderer may keep
/// alive, so a destroyed item stops receiving wake-ups, but correctness does not depend on it.
/// Wake-ups are coalesced (one pending at most), so a burst of resizes or events queues one
/// function, not one per event.
///
/// When the window is hidden or its scene graph invalidated, Qt deletes the renderer on the
/// render thread with the context current: the renderer asks for the release (releaseRequested
/// turns true at once, hasGraphics false once libsolid has saved the scene and destroyed the
/// engine). Showing the window again creates a new renderer, possibly on a new render thread,
/// whose first render() attaches graphics again, even if the release is still in progress: the
/// Viewer restores the scene and reports ModelLoaded again. Attaching is decided by the state
/// of the Viewer, not by a flag of the renderer, so it works whatever happened to the previous
/// renderer (except a failed attach, see below). Unsupported: moving an item to another window
/// while both windows render, since two render threads could then use the Viewer's graphics at
/// once.
///
/// A failure to attach the graphics (no usable OpenGL, for instance) is not an operation
/// failure. It is found either by attachGraphics() or later on the thread of libsolid
/// (solid::GraphicsFailed); both reach ViewerLink::reportGraphicsFailure(), which latches it
/// for the item. Every later renderer sees ViewerLink::graphicsFailed() and does not try
/// again, so a hide/show cycle cannot retry. The GUI thread takes the message once in
/// serviceViewer(), stores it in graphicsError() and emits graphicsFailed(); operationFailed()
/// is not emitted for it, so a frontend that shows an error page does not get a toast too.
///
/// The item is opaque once it has a frame (libsolid writes alpha 1 over each one, since Qt
/// Quick composites the texture as premultiplied alpha); before the first frame it is
/// transparent.
///
/// No Python is run by this plugin and the GIL is never taken: the item is plain C++.

#include "solid/viewer.hpp"

#include <QtCore/QString>
#include <QtCore/QVariant>
#include <QtQml/qqmlregistration.h>
#include <QtQuick/QQuickFramebufferObject>
#include <memory>

namespace solid::qt {

class ViewerLink;

/// @brief A QML item that draws a 3D model with libsolid (QML name: `SolidView`, import
///        `Solid.Viewer`).
///
/// Coordinates taken by the gesture functions are in QML logical pixels, relative to the item,
/// with the origin at the top left. They are converted to device pixels here.
///
/// All functions and signals are for the GUI thread.
class SolidView : public QQuickFramebufferObject {
    Q_OBJECT
    QML_ELEMENT

    /// Zero based position of the current model in its directory.
    Q_PROPERTY(int navigatorIndex READ navigatorIndex NOTIFY navigatorIndexChanged)
    /// Number of models in the directory of the current model.
    Q_PROPERTY(int navigatorCount READ navigatorCount NOTIFY navigatorCountChanged)
    /// Path of the selected model, empty if none.
    Q_PROPERTY(QString currentPath READ currentPath NOTIFY currentPathChanged)
    /// Whether a model is currently loaded.
    Q_PROPERTY(bool hasModel READ hasModel NOTIFY hasModelChanged)
    /// Whether a model is being loaded or waits to be, see solid::Viewer::isLoading(): what a
    /// spinner shows. Already true when open(), next() or previous() return, stays true between
    /// consecutive loads, and is false in the handler of the last modelLoaded() or loadFailed().
    /// False after a release of the graphics until the next request or attach, and after they
    /// failed.
    Q_PROPERTY(bool loading READ loading NOTIFY loadingChanged)
    /// Whether OpenGL graphics are attached. Stays true after the window is hidden until the
    /// release is complete, which waits for a load in progress.
    Q_PROPERTY(bool hasGraphics READ hasGraphics NOTIFY hasGraphicsChanged)
    /// Whether the graphics are being released: the window is no longer needed for it.
    Q_PROPERTY(bool releaseRequested READ releaseRequested NOTIFY releaseRequestedChanged)
    /// Why the graphics could not be attached, empty if they could (or no attempt failed yet).
    /// Set once and never cleared: the failure is latched for the life of the item.
    Q_PROPERTY(QString graphicsError READ graphicsError NOTIFY graphicsErrorChanged)
    /// Diagnostics: whether the last frame was drawn on the GUI thread. Must stay false.
    Q_PROPERTY(bool renderOnGuiThread READ renderOnGuiThread NOTIFY renderOnGuiThreadChanged)

public:
    // Qt enumerations keep the default underlying type, which QML expects.
    // NOLINTBEGIN(performance-enum-size)

    /// @brief What a mouse or touch drag does to the camera.
    enum class GestureKind { Orbit, Pan, Dolly };
    Q_ENUM(GestureKind)

    /// @brief Standard camera orientations. In QML use the scoped names
    /// (`SolidView.StandardView.Top`): QQuickItem has its own enumerators called Top, Left, Right
    /// and Bottom.
    enum class StandardView { Front, Back, Left, Right, Top, Bottom, Isometric };
    Q_ENUM(StandardView)

    /// @brief Why a model could not be loaded. Mirrors solid::LoadErrorKind.
    enum class LoadErrorKind {
        NotFound,
        UnsupportedFormat,
        UnsupportedContent,
        ReaderFailed,
        ModelCleared
    };
    Q_ENUM(LoadErrorKind)

    /// @brief Kind of a light, see addLight(). Mirrors solid::LightType.
    enum class LightType { Headlight, CameraLight, SceneLight };
    Q_ENUM(LightType)
    // NOLINTEND(performance-enum-size)

    /// @brief Creates the item and its Viewer.
    /// @param[in] parent Visual parent.
    explicit SolidView(QQuickItem* parent = nullptr);
    /// @brief Creates the item around an existing @p viewer, for C++ hosts and tests.
    ///
    /// The item installs its own notifier on it.
    /// @param[in] viewer The shared viewer, not null.
    /// @param[in] parent Visual parent.
    explicit SolidView(std::shared_ptr<solid::Viewer> viewer, QQuickItem* parent = nullptr);
    /// @brief Stops the notifications; the renderer, if any, keeps the Viewer until it is
    ///        deleted.
    ~SolidView() override;

    SolidView(const SolidView&) = delete;
    SolidView& operator=(const SolidView&) = delete;
    SolidView(SolidView&&) = delete;
    SolidView& operator=(SolidView&&) = delete;

    /// @brief Called by Qt on the render thread, with the GUI thread blocked.
    /// @return A new renderer, owned by Qt.
    [[nodiscard]] Renderer* createRenderer() const override;

    /// @brief The Viewer, for C++ hosts and tests. It is thread-safe as documented in
    ///        solid::Viewer.
    [[nodiscard]] std::shared_ptr<solid::Viewer> viewer() const;

    /// @name Properties
    /// @{
    [[nodiscard]] int navigatorIndex() const noexcept;
    [[nodiscard]] int navigatorCount() const noexcept;
    [[nodiscard]] QString currentPath() const;
    [[nodiscard]] QString graphicsError() const;
    [[nodiscard]] bool hasModel() const noexcept;
    [[nodiscard]] bool loading() const noexcept;
    [[nodiscard]] bool hasGraphics() const noexcept;
    [[nodiscard]] bool releaseRequested() const noexcept;
    [[nodiscard]] bool renderOnGuiThread() const noexcept;
    /// @}

    /// @brief Counters kept by the render thread, to be polled (reading them wakes nobody).
    ///
    /// Keys:
    /// `frames` (number of render() calls), `renderers` (renderers created: one per scene
    /// graph life), `framebufferWidth` and `framebufferHeight` (last framebuffer asked by Qt,
    /// device pixels), `firstContext` and `lastContext` (`"egl"`, `"glx"`, `"other"` or
    /// `"none"`: the kind of OpenGL context at the first and at the last attach of the
    /// graphics), `releases` (renderers destroyed with graphics attached), `releasesWithContext`
    /// (of which with an OpenGL context current) and `releasesOnGuiThread` (must be 0).
    [[nodiscard]] Q_INVOKABLE QVariantMap diagnostics() const;

    /// @name Models
    /// @{

    /// @brief Requests the loading of a model. The result is reported by modelLoaded() or
    ///        loadFailed().
    ///
    /// Also makes the file the position of next() and previous().
    /// @param[in] path A path, or a `file:` URL.
    /// @return true if the request was queued (the load itself may still fail later, and is then
    ///         reported by loadFailed()); false if the request could not be queued because of an
    ///         exception, in which case operationFailed() is emitted and nothing was requested.
    Q_INVOKABLE bool open(const QString& path);
    /// @brief Shows the next model of the directory.
    /// @return false if there is no other one.
    Q_INVOKABLE bool next();
    /// @brief Shows the previous model of the directory.
    /// @return false if there is no other one.
    Q_INVOKABLE bool previous();
    /// @}

    /// @name Camera
    /// @{

    /// @brief Starts a drag.
    /// @param[in] kind A GestureKind enumerator; it is an `int` because PySide6 cannot pass a C++
    ///            enumeration to an invokable. An invalid value is ignored and reported by
    ///            operationFailed().
    /// @param[in] x Horizontal position, in logical pixels relative to the item.
    /// @param[in] y Vertical position, in logical pixels from the top of the item.
    Q_INVOKABLE void beginGesture(int kind, double x, double y);
    /// @brief Continues the drag.
    /// @param[in] x Horizontal position, in logical pixels relative to the item.
    /// @param[in] y Vertical position, in logical pixels from the top of the item.
    Q_INVOKABLE void updateGesture(double x, double y);
    /// @brief Ends the drag.
    Q_INVOKABLE void endGesture();
    /// @brief Dolly by @p steps (wheel notches, positive moves closer).
    Q_INVOKABLE void scroll(double steps);
    /// @brief Zoom by @p scale around (@p centerX, @p centerY), as a pinch gesture.
    /// @param[in] scale Ratio to the previous event, positive; greater than 1 zooms in.
    /// @param[in] centerX Horizontal center, in logical pixels relative to the item.
    /// @param[in] centerY Vertical center, in logical pixels from the top of the item.
    Q_INVOKABLE void pinch(double scale, double centerX, double centerY);
    /// @brief Roll-free rotation by @p degrees (two finger twist).
    Q_INVOKABLE void rotate(double degrees);
    /// @brief Frames the whole model again, from the front.
    Q_INVOKABLE void resetView();
    /// @brief Moves the camera to a StandardView enumerator (an `int`, as for beginGesture()).
    /// @param[in] view The StandardView enumerator.
    Q_INVOKABLE void setStandardView(int view);
    /// @brief Switches between orthographic and perspective projection.
    /// @param[in] enabled true for orthographic.
    Q_INVOKABLE void setOrthographic(bool enabled);
    /// @}

    /// @name Options and lights
    /// @{

    /// @brief Sets an engine option, for example `setOption("render.effect.tone_mapping", true)`.
    ///
    /// A `null` or `undefined` value unsets the option. Engine side errors are reported later
    /// by operationFailed().
    /// @param[in] name f3d option name.
    /// @param[in] value The new value, see toOptionValue() for the conversion rules.
    /// @return false (and operationFailed() is emitted) if the value cannot be converted.
    Q_INVOKABLE bool setOption(const QString& name, const QVariant& value);
    /// @brief Sets an engine option from its string form.
    /// @param[in] name f3d option name.
    /// @param[in] value Text in the f3d syntax of the option, with a decimal point.
    Q_INVOKABLE void setOptionString(const QString& name, const QString& value);
    /// @brief Adds a light.
    /// @param[in] state The parameters, see toLightState().
    /// @return The identifier of the light, or 0 (and operationFailed() is emitted) if the map
    ///         is invalid.
    Q_INVOKABLE uint addLight(const QVariantMap& state);
    /// @brief Replaces the parameters of a light.
    /// @param[in] id Identifier returned by addLight().
    /// @param[in] state The parameters, see toLightState().
    /// @return false if the map is invalid.
    Q_INVOKABLE bool updateLight(uint id, const QVariantMap& state);
    /// @brief Removes a light.
    /// @param[in] id Identifier returned by addLight().
    Q_INVOKABLE void removeLight(uint id);
    /// @brief Removes every light added through this item.
    Q_INVOKABLE void removeAllLights();
    /// @}

Q_SIGNALS:
    /// @brief A model is about to be loaded, see solid::LoadStarted. One modelLoaded() or
    ///        loadFailed() normally follows.
    ///
    /// loading describes the present, not the moment of this signal: it is false here if the
    /// load ended before the GUI thread got to this signal.
    /// @param[in] path The file being loaded.
    void loadStarted(const QString& path);
    /// @brief A model was loaded, or loaded again after the graphics were attached again.
    /// @param[in] info Keys: path, numberOfFiles, numberOfActors, numberOfPoints and
    ///            numberOfCells.
    void modelLoaded(const QVariantMap& info);
    /// @brief A model could not be loaded.
    /// @param[in] path The requested file.
    /// @param[in] kind A LoadErrorKind enumerator (an `int`: see beginGesture()).
    /// @param[in] message Details, for the user or the log.
    void loadFailed(const QString& path, int kind, const QString& message);
    /// @brief The position in the directory changed.
    /// @param[in] index Zero based position of the current model.
    /// @param[in] count Number of models in the directory.
    /// @param[in] current Path of the current model, empty if none.
    void navigatorChanged(int index, int count, const QString& current);
    /// @brief A request or a frame failed. Not emitted when the graphics cannot be attached: see
    ///        graphicsFailed().
    /// @param[in] message Details, for the user or the log.
    void operationFailed(const QString& message);
    /// @brief The graphics could not be attached; the item will not try again.
    ///
    /// Emitted at most once per item, after graphicsErrorChanged() (graphicsError() already
    /// holds @p message). The view stays blank: the frontend should show an error page.
    /// @param[in] message Details, for the user or the log.
    void graphicsFailed(const QString& message);

    void navigatorIndexChanged();
    void navigatorCountChanged();
    void currentPathChanged();
    void hasModelChanged();
    void loadingChanged();
    void hasGraphicsChanged();
    void releaseRequestedChanged();
    void graphicsErrorChanged();
    void renderOnGuiThreadChanged();

private:
    /// @cond INTERNAL
    friend class ViewerLink;
    friend struct SolidViewTestAccess; ///< Lets tests reach link_; defined by the tests only.

    [[nodiscard]] QVariantMap collectDiagnostics() const;

    /// GUI thread, posted by the link: delivers events and failures, updates the properties.
    void serviceViewer();
    void handle(const solid::ViewerEvent& event);
    void refreshGraphicsState();
    /// Reads the state of the Viewer into loading; may delete the item (QML handler).
    void refreshLoading();
    void setHasModel(bool value);
    [[nodiscard]] double pixelRatio() const;

    std::shared_ptr<solid::Viewer> viewer_;
    std::shared_ptr<ViewerLink> link_;

    int navigatorIndex_ = 0;
    int navigatorCount_ = 0;
    QString currentPath_;
    QString graphicsError_;
    bool hasModel_ = false;
    bool loading_ = false;
    bool hasGraphics_ = false;
    bool releaseRequested_ = false;
    bool renderOnGui_ = false;
    /// @endcond
};

} // namespace solid::qt
