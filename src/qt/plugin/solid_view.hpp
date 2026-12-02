#pragma once

/// @file solid_view.hpp
/// @brief SolidView, the Qt Quick item that shows a 3D model rendered by libsolid.
///
/// Threading argument
/// ------------------
/// Qt Quick (OpenGL scene graph, threaded render loop) runs three kinds of code:
/// - the GUI thread: the QML engine, this item and its invokables (every public function below
///   except those documented otherwise);
/// - the render thread, with the OpenGL context current: SolidRenderer (createRenderer(),
///   createFramebufferObject(), render() and its destructor). While synchronize() runs, the
///   GUI thread is blocked;
/// - any thread: the notifier of the Viewer, which libsolid calls from the thread producing
///   the events (the render thread for the results of renderFrame()).
///
/// The item and the renderer share one solid::Viewer through a std::shared_ptr. The Viewer is
/// thread-safe for everything except the graphics functions, and only the renderer calls those
/// (attachGraphics() in the first render() of a renderer without graphics, renderFrame() in
/// every render(), releaseGraphics() in its destructor), always on the render thread with the
/// context current. The Viewer is destroyed by whoever drops the last reference, after
/// releaseGraphics(): the renderer when it outlives the item, the item otherwise. In both cases
/// no graphics are attached, so no OpenGL call is needed.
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
/// render thread with the context current: the renderer releases the graphics (the Viewer
/// saves the scene). Showing the window again creates a new renderer, possibly on a new render
/// thread, whose first render() attaches graphics again: the Viewer restores the scene and
/// reports ModelLoaded again. Attaching is decided by Viewer::hasGraphics(), not by a flag of
/// the renderer, so it works whatever happened to the previous renderer. Unsupported: moving an
/// item to another window while both windows render, since two render threads could then use
/// the Viewer's graphics at once.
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

/// A QML item that draws a 3D model with libsolid (QML name: `SolidView`, import `Solid.Viewer`).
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
    /// Whether OpenGL graphics are attached (false while the window is hidden).
    Q_PROPERTY(bool hasGraphics READ hasGraphics NOTIFY hasGraphicsChanged)
    /// Diagnostics: whether the last frame was drawn on the GUI thread. Must stay false.
    Q_PROPERTY(bool renderOnGuiThread READ renderOnGuiThread NOTIFY renderOnGuiThreadChanged)

public:
    // Qt enumerations keep the default underlying type, which QML expects.
    // NOLINTBEGIN(performance-enum-size)

    /// What a mouse or touch drag does to the camera.
    enum class GestureKind { Orbit, Pan, Dolly };
    Q_ENUM(GestureKind)

    /// Standard camera orientations. In QML use the scoped names (`SolidView.StandardView.Top`):
    /// QQuickItem has its own enumerators called Top, Left, Right and Bottom.
    enum class StandardView { Front, Back, Left, Right, Top, Bottom, Isometric };
    Q_ENUM(StandardView)

    /// Why a model could not be loaded.
    enum class LoadErrorKind {
        NotFound,
        UnsupportedFormat,
        UnsupportedContent,
        ReaderFailed,
        ModelCleared
    };
    Q_ENUM(LoadErrorKind)

    /// Kind of a light, see addLight().
    enum class LightType { Headlight, CameraLight, SceneLight };
    Q_ENUM(LightType)
    // NOLINTEND(performance-enum-size)

    /// Creates the item and its Viewer.
    explicit SolidView(QQuickItem* parent = nullptr);
    /// Creates the item around an existing @p viewer, for C++ hosts and tests. The item
    /// installs its own notifier on it.
    explicit SolidView(std::shared_ptr<solid::Viewer> viewer, QQuickItem* parent = nullptr);
    /// Stops the notifications; the renderer, if any, keeps the Viewer until it is deleted.
    ~SolidView() override;

    SolidView(const SolidView&) = delete;
    SolidView& operator=(const SolidView&) = delete;
    SolidView(SolidView&&) = delete;
    SolidView& operator=(SolidView&&) = delete;

    /// Called by Qt on the render thread, with the GUI thread blocked.
    [[nodiscard]] Renderer* createRenderer() const override;

    /// The Viewer, for C++ hosts and tests. It is thread-safe as documented in solid::Viewer.
    [[nodiscard]] std::shared_ptr<solid::Viewer> viewer() const;

    /// @name Properties
    /// @{
    [[nodiscard]] int navigatorIndex() const noexcept;
    [[nodiscard]] int navigatorCount() const noexcept;
    [[nodiscard]] QString currentPath() const;
    [[nodiscard]] bool hasModel() const noexcept;
    [[nodiscard]] bool hasGraphics() const noexcept;
    [[nodiscard]] bool renderOnGuiThread() const noexcept;
    /// @}

    /// Counters kept by the render thread, to be polled (reading them wakes nobody). Keys:
    /// `frames` (number of render() calls), `renderers` (renderers created: one per scene
    /// graph life), `framebufferWidth` and `framebufferHeight` (last framebuffer asked by Qt,
    /// device pixels), `firstContext` and `lastContext` (`"egl"`, `"glx"`, `"other"` or
    /// `"none"`: the kind of OpenGL context at the first and at the last attach of the
    /// graphics), `releases` (renderers destroyed with graphics attached), `releasesWithContext`
    /// (of which with an OpenGL context current) and `releasesOnGuiThread` (must be 0).
    [[nodiscard]] Q_INVOKABLE QVariantMap diagnostics() const;

    /// @name Models
    /// @{

    /// Loads a model (a path, or a `file:` URL). The result is reported by modelLoaded() or
    /// loadFailed(). Also makes the file the position of next() and previous().
    Q_INVOKABLE void open(const QString& path);
    /// Shows the next model of the directory. Returns false if there is no other one.
    Q_INVOKABLE bool next();
    /// Shows the previous model of the directory. Returns false if there is no other one.
    Q_INVOKABLE bool previous();
    /// @}

    /// @name Camera
    /// @{

    /// Starts a drag at (@p x, @p y). @p kind is a GestureKind enumerator; it is an `int` because
    /// PySide6 cannot pass a C++ enumeration to an invokable. An invalid value is ignored and
    /// reported by operationFailed().
    Q_INVOKABLE void beginGesture(int kind, double x, double y);
    /// Continues the drag.
    Q_INVOKABLE void updateGesture(double x, double y);
    /// Ends the drag.
    Q_INVOKABLE void endGesture();
    /// Dolly by @p steps (wheel notches, positive moves closer).
    Q_INVOKABLE void scroll(double steps);
    /// Zoom by @p scale around (@p centerX, @p centerY), as a pinch gesture.
    Q_INVOKABLE void pinch(double scale, double centerX, double centerY);
    /// Roll-free rotation by @p degrees (two finger twist).
    Q_INVOKABLE void rotate(double degrees);
    /// Frames the whole model again.
    Q_INVOKABLE void resetView();
    /// Moves the camera to a StandardView enumerator (an `int`, as for beginGesture()).
    Q_INVOKABLE void setStandardView(int view);
    /// Switches between orthographic and perspective projection.
    Q_INVOKABLE void setOrthographic(bool enabled);
    /// @}

    /// @name Options and lights
    /// @{

    /// Sets an engine option, for example `setOption("render.effect.tone_mapping", true)`.
    /// A `null` or `undefined` value unsets the option. Returns false (and emits
    /// operationFailed()) if the value cannot be converted, see toOptionValue(). Engine side
    /// errors are reported later by operationFailed().
    Q_INVOKABLE bool setOption(const QString& name, const QVariant& value);
    /// Sets an engine option from its string form.
    Q_INVOKABLE void setOptionString(const QString& name, const QString& value);
    /// Adds a light. @p state is a map, see toLightState(). Returns the identifier of the light,
    /// or 0 (with operationFailed()) if the map is invalid.
    Q_INVOKABLE uint addLight(const QVariantMap& state);
    /// Replaces the parameters of a light. Returns false if the map is invalid.
    Q_INVOKABLE bool updateLight(uint id, const QVariantMap& state);
    /// Removes a light.
    Q_INVOKABLE void removeLight(uint id);
    /// Removes every light added through this item.
    Q_INVOKABLE void removeAllLights();
    /// @}

Q_SIGNALS:
    /// A model was loaded, or loaded again after the graphics were attached again. @p info has
    /// the keys path, numberOfFiles, numberOfActors, numberOfPoints and numberOfCells.
    void modelLoaded(const QVariantMap& info);
    /// A model could not be loaded. @p kind is a LoadErrorKind enumerator (an `int`: see
    /// beginGesture()).
    void loadFailed(const QString& path, int kind, const QString& message);
    /// The position in the directory changed.
    void navigatorChanged(int index, int count, const QString& current);
    /// A request or a frame failed, or graphics could not be attached.
    void operationFailed(const QString& message);

    void navigatorIndexChanged();
    void navigatorCountChanged();
    void currentPathChanged();
    void hasModelChanged();
    void hasGraphicsChanged();
    void renderOnGuiThreadChanged();

private:
    friend class ViewerLink;

    [[nodiscard]] QVariantMap collectDiagnostics() const;

    /// GUI thread, posted by the link: delivers events and failures, updates the properties.
    void serviceViewer();
    void handle(const solid::ViewerEvent& event);
    void refreshGraphicsState();
    void setHasModel(bool value);
    [[nodiscard]] double pixelRatio() const;

    std::shared_ptr<solid::Viewer> viewer_;
    std::shared_ptr<ViewerLink> link_;

    int navigatorIndex_ = 0;
    int navigatorCount_ = 0;
    QString currentPath_;
    bool hasModel_ = false;
    bool hasGraphics_ = false;
    bool renderOnGui_ = false;
};

} // namespace solid::qt
