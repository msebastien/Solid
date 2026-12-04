#include "solid_view.hpp"

#include "conversions.hpp"
#include "viewer_link.hpp"

#include "solid/camera_controller.hpp"
#include "solid/errors.hpp"

#include <QtCore/QCoreApplication>
#include <QtCore/QPointer>
#include <QtCore/QThread>
#include <QtGui/QOpenGLContext>
#include <QtGui/QOpenGLFunctions>
#include <QtGui/qopenglcontext_platform.h>
#include <QtOpenGL/QOpenGLFramebufferObject>
#include <QtOpenGL/QOpenGLFramebufferObjectFormat>
#include <QtQuick/QQuickOpenGLUtils>
#include <QtQuick/QQuickWindow>
#include <algorithm>
#include <cstddef>
#include <exception>
#include <limits>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <variant>
#include <vector>

namespace solid::qt {

// The Qt enumerations mirror the libsolid ones; the switches below are checked by -Wswitch.

/// Nothing if @p value is not a SolidView::GestureKind enumerator.
static std::optional<solid::GestureKind> toGestureKind(int value) noexcept {
    switch (static_cast<SolidView::GestureKind>(value)) {
    case SolidView::GestureKind::Orbit:
        return solid::GestureKind::Orbit;
    case SolidView::GestureKind::Pan:
        return solid::GestureKind::Pan;
    case SolidView::GestureKind::Dolly:
        return solid::GestureKind::Dolly;
    }
    return std::nullopt;
}

/// Nothing if @p value is not a SolidView::StandardView enumerator.
static std::optional<solid::StandardView> toStandardView(int value) noexcept {
    switch (static_cast<SolidView::StandardView>(value)) {
    case SolidView::StandardView::Front:
        return solid::StandardView::Front;
    case SolidView::StandardView::Back:
        return solid::StandardView::Back;
    case SolidView::StandardView::Left:
        return solid::StandardView::Left;
    case SolidView::StandardView::Right:
        return solid::StandardView::Right;
    case SolidView::StandardView::Top:
        return solid::StandardView::Top;
    case SolidView::StandardView::Bottom:
        return solid::StandardView::Bottom;
    case SolidView::StandardView::Isometric:
        return solid::StandardView::Isometric;
    }
    return std::nullopt;
}

static constexpr SolidView::LoadErrorKind toViewErrorKind(solid::LoadErrorKind kind) noexcept {
    switch (kind) {
    case solid::LoadErrorKind::NotFound:
        return SolidView::LoadErrorKind::NotFound;
    case solid::LoadErrorKind::UnsupportedFormat:
        return SolidView::LoadErrorKind::UnsupportedFormat;
    case solid::LoadErrorKind::UnsupportedContent:
        return SolidView::LoadErrorKind::UnsupportedContent;
    case solid::LoadErrorKind::ReaderFailed:
        return SolidView::LoadErrorKind::ReaderFailed;
    case solid::LoadErrorKind::ModelCleared:
        return SolidView::LoadErrorKind::ModelCleared;
    }
    return SolidView::LoadErrorKind::ReaderFailed;
}

static int clampToInt(std::size_t value) noexcept {
    return static_cast<int>(
        std::min<std::size_t>(value, static_cast<std::size_t>(std::numeric_limits<int>::max())));
}

/// Kind of the OpenGL context current on the calling thread.
static ContextKind currentContextKind() {
    QOpenGLContext* const context = QOpenGLContext::currentContext();
    if (context == nullptr) {
        return ContextKind::None;
    }
#if QT_CONFIG(egl)
    if (context->nativeInterface<QNativeInterface::QEGLContext>() != nullptr) {
        return ContextKind::Egl;
    }
#endif
#if QT_CONFIG(xcb_glx_plugin)
    if (context->nativeInterface<QNativeInterface::QGLXContext>() != nullptr) {
        return ContextKind::Glx;
    }
#endif
    return ContextKind::Other;
}

static QString contextKindName(ContextKind kind) {
    switch (kind) {
    case ContextKind::None:
        return QStringLiteral("none");
    case ContextKind::Egl:
        return QStringLiteral("egl");
    case ContextKind::Glx:
        return QStringLiteral("glx");
    case ContextKind::Other:
        break;
    }
    return QStringLiteral("other");
}

static QString describeError(const std::exception& error) {
    return QString::fromUtf8(error.what());
}

/// Runs @p operation; an exception becomes operationFailed() instead of leaving an invokable.
/// Returns whether the operation completed.
template <typename Operation> static bool guarded(SolidView& view, Operation&& operation) {
    try {
        std::forward<Operation>(operation)();
        return true;
    } catch (const std::exception& error) {
        Q_EMIT view.operationFailed(describeError(error));
    } catch (...) {
        Q_EMIT view.operationFailed(QStringLiteral("unknown error"));
    }
    return false;
}

/// Shows the frames of the Viewer in the framebuffer object of the item. Lives on the render
/// thread of Qt Quick: it is created, used and deleted there, with the OpenGL context current.
/// libsolid draws on a thread of its own; nothing here waits for it.
class SolidViewRenderer final : public QQuickFramebufferObject::Renderer {
public:
    SolidViewRenderer(std::shared_ptr<solid::Viewer> viewer, std::shared_ptr<ViewerLink> link)
        : viewer_(std::move(viewer)), link_(std::move(link)) {
        link_->noteRendererCreated();
    }

    SolidViewRenderer(const SolidViewRenderer&) = delete;
    SolidViewRenderer& operator=(const SolidViewRenderer&) = delete;
    SolidViewRenderer(SolidViewRenderer&&) = delete;
    SolidViewRenderer& operator=(SolidViewRenderer&&) = delete;

    /// Render thread, context current: asks for the release, which libsolid carries out on its
    /// own thread (the scene is saved, the engine destroyed). The item may be gone already, in
    /// which case this drops the last reference to the Viewer, which does not wait either.
    ~SolidViewRenderer() override {
        const bool attached = viewer_->hasGraphics() && !viewer_->releaseRequested();
        link_->noteRelease(attached && QOpenGLContext::currentContext() != nullptr,
                           attached && QThread::isMainThread());
        try {
            viewer_->releaseGraphics();
        } catch (const std::exception& error) {
            link_->reportFailure(describeError(error));
        }
        link_->wake(); // releaseRequested changed, and nothing else tells the item at once
    }

    /// Qt owns the returned object. @p size is in device pixels. The frames are blitted into it:
    /// it needs no depth buffer and must not be multisampled.
    QOpenGLFramebufferObject* createFramebufferObject(const QSize& size) override {
        viewer_->requestResize(size.width(), size.height());
        link_->noteFramebuffer(size.width(), size.height());
        // NOLINTNEXTLINE(cppcoreguidelines-owning-memory): the Qt Quick API takes ownership.
        return new QOpenGLFramebufferObject(size);
    }

    /// The item has nothing to copy: the Viewer is shared and thread-safe. Keeping the
    /// override documents that this is deliberate.
    void synchronize(QQuickFramebufferObject* /*item*/) override {}

    void render() override {
        if (link_->setRenderedOnGuiThread(QThread::isMainThread())) {
            link_->wake();
        }
        // Also when the graphics of an earlier renderer are still being released.
        if ((!viewer_->hasGraphics() || viewer_->releaseRequested()) && !link_->graphicsFailed() &&
            !viewer_->graphicsError()) {
            attach();
        }
        bool presented = false;
        try {
            presented = viewer_->presentFrame();
        } catch (const std::exception& error) {
            link_->reportFailure(describeError(error));
        }
        if (!presented) {
            clear();
        }
        // The framebuffer bindings and some state changed behind the back of the scene graph.
        QQuickOpenGLUtils::resetOpenGLState();
        link_->noteFrame();
        if (viewer_->needsRedraw()) {
            update(); // a newer frame was published meanwhile
        }
    }

private:
    /// Until there is a frame the framebuffer object holds nothing defined: make it
    /// transparent, so that the page behind the item shows.
    static void clear() {
        QOpenGLContext* const context = QOpenGLContext::currentContext();
        if (context == nullptr) {
            return;
        }
        QOpenGLFunctions* const gl = context->functions();
        gl->glDisable(GL_SCISSOR_TEST);
        gl->glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
        gl->glClearColor(0.0F, 0.0F, 0.0F, 0.0F);
        gl->glClear(GL_COLOR_BUFFER_BIT);
    }

    void attach() {
        try {
            viewer_->attachGraphics(solid::GlBackend::Auto);
            link_->noteAttached(currentContextKind());
        } catch (const std::exception& error) {
            // A failure that the Viewer latched comes back as its GraphicsFailed event. Any
            // other one is latched by the link, so for the item and not for this renderer
            // only: a context that cannot host the engine will not do better next frame, nor
            // with the next renderer.
            if (!viewer_->graphicsError()) {
                link_->reportGraphicsFailure(QStringLiteral("cannot attach the graphics: ") +
                                             describeError(error));
            }
            return;
        }
        link_->wake(); // hasGraphics changed
    }

    std::shared_ptr<solid::Viewer> viewer_;
    std::shared_ptr<ViewerLink> link_;
};

SolidView::SolidView(QQuickItem* parent) : SolidView(std::make_shared<solid::Viewer>(), parent) {}

SolidView::SolidView(std::shared_ptr<solid::Viewer> viewer, QQuickItem* parent)
    : QQuickFramebufferObject(parent), viewer_(std::move(viewer)),
      link_(std::make_shared<ViewerLink>(this)), loading_(viewer_->isLoading()) {
    // The FBO texture is bottom-up in OpenGL: Qt flips it back.
    setMirrorVertically(true);
    viewer_->setNotifier([link = link_] { link->wake(); });
    const solid::NavigatorState state = viewer_->navigatorState();
    navigatorIndex_ = clampToInt(state.index);
    navigatorCount_ = clampToInt(state.count);
}

SolidView::~SolidView() {
    viewer_->setNotifier({});
    link_->detach();
}

QQuickFramebufferObject::Renderer* SolidView::createRenderer() const {
    return new SolidViewRenderer(viewer_, link_); // NOLINT(cppcoreguidelines-owning-memory)
}

std::shared_ptr<solid::Viewer> SolidView::viewer() const {
    return viewer_;
}

int SolidView::navigatorIndex() const noexcept {
    return navigatorIndex_;
}

int SolidView::navigatorCount() const noexcept {
    return navigatorCount_;
}

QString SolidView::currentPath() const {
    return currentPath_;
}

QString SolidView::graphicsError() const {
    return graphicsError_;
}

bool SolidView::hasModel() const noexcept {
    return hasModel_;
}

bool SolidView::loading() const noexcept {
    return loading_;
}

bool SolidView::hasGraphics() const noexcept {
    return hasGraphics_;
}

bool SolidView::releaseRequested() const noexcept {
    return releaseRequested_;
}

bool SolidView::renderOnGuiThread() const noexcept {
    return renderOnGui_;
}

QVariantMap SolidView::diagnostics() const {
    // Nothing here can throw but an allocation: out of memory, an empty map is as good.
    try {
        return collectDiagnostics();
    } catch (const std::exception&) {
        return {};
    }
}

QVariantMap SolidView::collectDiagnostics() const {
    const RenderStatistics statistics = link_->statistics();
    QVariantMap map;
    map.insert(QStringLiteral("frames"), static_cast<qulonglong>(statistics.frames));
    map.insert(QStringLiteral("renderers"), statistics.renderers);
    map.insert(QStringLiteral("framebufferWidth"), statistics.framebufferWidth);
    map.insert(QStringLiteral("framebufferHeight"), statistics.framebufferHeight);
    map.insert(QStringLiteral("firstContext"), contextKindName(statistics.firstContext));
    map.insert(QStringLiteral("lastContext"), contextKindName(statistics.lastContext));
    map.insert(QStringLiteral("releases"), statistics.releases);
    map.insert(QStringLiteral("releasesWithContext"), statistics.releasesWithContext);
    map.insert(QStringLiteral("releasesOnGuiThread"), statistics.releasesOnGuiThread);
    return map;
}

double SolidView::pixelRatio() const {
    const QQuickWindow* const itemWindow = window();
    return itemWindow != nullptr ? itemWindow->effectiveDevicePixelRatio() : 1.0;
}

// -- requests ----------------------------------------------------------------------------------
// Each request is queued in the Viewer, whose thread applies it and notifies when there is a new
// frame; update() makes Qt Quick call render(), which attaches the graphics if there are none.
// An exception must never leave an invokable (Qt would terminate the program): it is reported
// by operationFailed() and the invokable returns its "nothing happened" value.

bool SolidView::open(const QString& path) {
    return guarded(*this, [&] {
        viewer_->requestOpen(toPath(path));
        update();
        refreshLoading(); // at once: the thread of libsolid may be busy for a while
    });
}

bool SolidView::next() {
    bool moved = false;
    guarded(*this, [&] {
        moved = viewer_->requestNext();
        update();
        refreshLoading();
    });
    return moved;
}

bool SolidView::previous() {
    bool moved = false;
    guarded(*this, [&] {
        moved = viewer_->requestPrevious();
        update();
        refreshLoading();
    });
    return moved;
}

void SolidView::beginGesture(int kind, double x, double y) {
    guarded(*this, [&] {
        const std::optional<solid::GestureKind> gesture = toGestureKind(kind);
        if (!gesture) {
            Q_EMIT operationFailed(QStringLiteral("unknown gesture kind %1").arg(kind));
            return;
        }
        const double ratio = pixelRatio();
        viewer_->beginGesture(*gesture, x * ratio, y * ratio);
        update();
    });
}

void SolidView::updateGesture(double x, double y) {
    guarded(*this, [&] {
        const double ratio = pixelRatio();
        viewer_->updateGesture(x * ratio, y * ratio);
        update();
    });
}

void SolidView::endGesture() {
    guarded(*this, [&] {
        viewer_->endGesture();
        update();
    });
}

void SolidView::scroll(double steps) {
    guarded(*this, [&] {
        viewer_->scroll(steps);
        update();
    });
}

void SolidView::pinch(double scale, double centerX, double centerY) {
    guarded(*this, [&] {
        const double ratio = pixelRatio();
        viewer_->pinch(scale, centerX * ratio, centerY * ratio);
        update();
    });
}

void SolidView::rotate(double degrees) {
    guarded(*this, [&] {
        viewer_->rotate(degrees);
        update();
    });
}

void SolidView::resetView() {
    guarded(*this, [&] {
        viewer_->resetView();
        update();
    });
}

void SolidView::setStandardView(int view) {
    guarded(*this, [&] {
        const std::optional<solid::StandardView> standard = toStandardView(view);
        if (!standard) {
            Q_EMIT operationFailed(QStringLiteral("unknown standard view %1").arg(view));
            return;
        }
        viewer_->setStandardView(*standard);
        update();
    });
}

void SolidView::setOrthographic(bool enabled) {
    guarded(*this, [&] {
        viewer_->setOrthographic(enabled);
        update();
    });
}

bool SolidView::setOption(const QString& name, const QVariant& value) {
    bool accepted = false;
    guarded(*this, [&] {
        const OptionResult converted = toOptionValue(value);
        if (!converted) {
            Q_EMIT operationFailed(QStringLiteral("option '%1': %2").arg(name, converted.error()));
            return;
        }
        viewer_->requestSetOption(name.toStdString(), *converted);
        update();
        accepted = true;
    });
    return accepted;
}

void SolidView::setOptionString(const QString& name, const QString& value) {
    guarded(*this, [&] {
        viewer_->requestSetOptionString(name.toStdString(), value.toStdString());
        update();
    });
}

uint SolidView::addLight(const QVariantMap& state) {
    uint id = 0;
    guarded(*this, [&] {
        const LightResult light = toLightState(state);
        if (!light) {
            Q_EMIT operationFailed(QStringLiteral("light: %1").arg(light.error()));
            return;
        }
        id = viewer_->requestAddLight(*light);
        update();
    });
    return id;
}

bool SolidView::updateLight(uint id, const QVariantMap& state) {
    bool accepted = false;
    guarded(*this, [&] {
        const LightResult light = toLightState(state);
        if (!light) {
            Q_EMIT operationFailed(QStringLiteral("light: %1").arg(light.error()));
            return;
        }
        viewer_->requestUpdateLight(id, *light);
        update();
        accepted = true;
    });
    return accepted;
}

void SolidView::removeLight(uint id) {
    guarded(*this, [&] {
        viewer_->requestRemoveLight(id);
        update();
    });
}

void SolidView::removeAllLights() {
    guarded(*this, [&] {
        viewer_->requestRemoveAllLights();
        update();
    });
}

// -- notifications -----------------------------------------------------------------------------

void SolidView::serviceViewer() {
    const QPointer<SolidView> self{this}; // a QML handler may delete the item
    for (const QString& message : link_->takeFailures()) {
        Q_EMIT operationFailed(message);
        if (!self) {
            return;
        }
    }
    const std::optional<QString> failure = link_->takeGraphicsFailure();
    if (failure) {
        graphicsError_ = *failure;
    }
    // Drained BEFORE loading is read: the outcome of a load that ends in between waits for the
    // next call, so no handler of an outcome finds loading still true because of that load.
    const std::vector<solid::ViewerEvent> events = viewer_->drainEvents();
    refreshLoading(); // before the signals below, whose handlers may read it
    if (!self) {
        return;
    }
    if (failure) {
        const QString& message = *failure; // a local: it outlives a deleted item
        Q_EMIT graphicsErrorChanged();
        if (!self) {
            return;
        }
        Q_EMIT graphicsFailed(message);
        if (!self) {
            return;
        }
    }
    for (const solid::ViewerEvent& event : events) {
        handle(event);
        if (!self) {
            return;
        }
    }
    refreshGraphicsState();
    if (self && viewer_->needsRedraw()) {
        update();
    }
}

void SolidView::handle(const solid::ViewerEvent& event) {
    struct Visitor {
        SolidView* view;

        void operator()(const solid::LoadStarted& started) const {
            Q_EMIT view->loadStarted(toQString(started.path));
        }
        void operator()(const solid::ModelLoaded& loaded) const {
            const QPointer<SolidView> self{view};
            view->setHasModel(true);
            if (self) {
                Q_EMIT view->modelLoaded(toVariantMap(loaded.info));
            }
        }
        void operator()(const solid::LoadFailed& failed) const {
            const QPointer<SolidView> self{view};
            if (failed.error.kind == solid::LoadErrorKind::ModelCleared) {
                view->setHasModel(false);
            }
            if (self) {
                Q_EMIT view->loadFailed(toQString(failed.path),
                                        static_cast<int>(toViewErrorKind(failed.error.kind)),
                                        QString::fromStdString(failed.error.message));
            }
        }
        void operator()(const solid::NavigatorChanged& changed) const {
            const QPointer<SolidView> self{view};
            const int index = clampToInt(changed.state.index);
            const int count = clampToInt(changed.state.count);
            const QString current =
                changed.state.current ? toQString(*changed.state.current) : QString{};
            const bool indexChanged = std::exchange(view->navigatorIndex_, index) != index;
            const bool countChanged = std::exchange(view->navigatorCount_, count) != count;
            const bool pathChanged = view->currentPath_ != current;
            view->currentPath_ = current;
            if (indexChanged) {
                Q_EMIT view->navigatorIndexChanged();
            }
            if (countChanged && self) {
                Q_EMIT view->navigatorCountChanged();
            }
            if (pathChanged && self) {
                Q_EMIT view->currentPathChanged();
            }
            if (self) {
                Q_EMIT view->navigatorChanged(index, count, current);
            }
        }
        void operator()(const solid::OperationFailed& failed) const {
            Q_EMIT view->operationFailed(QString::fromStdString(failed.message));
        }
        void operator()(const solid::GraphicsFailed& failed) const {
            // Latched by the link, which wakes the item again to report it.
            view->link_->reportGraphicsFailure(QStringLiteral("cannot attach the graphics: ") +
                                               QString::fromStdString(failed.message));
        }
    };
    std::visit(Visitor{this}, event);
}

void SolidView::refreshGraphicsState() {
    const QPointer<SolidView> self{this};
    const bool graphics = viewer_->hasGraphics();
    const bool releasing = viewer_->releaseRequested();
    const bool onGui = link_->renderedOnGuiThread();
    const bool graphicsChanged = std::exchange(hasGraphics_, graphics) != graphics;
    const bool releasingChanged = std::exchange(releaseRequested_, releasing) != releasing;
    const bool onGuiChanged = std::exchange(renderOnGui_, onGui) != onGui;
    if (graphicsChanged) {
        Q_EMIT hasGraphicsChanged();
    }
    if (self && releasingChanged) {
        Q_EMIT releaseRequestedChanged();
    }
    if (self && onGuiChanged) {
        Q_EMIT renderOnGuiThreadChanged();
    }
}

void SolidView::refreshLoading() {
    // The item never attaches again after a failure, whatever the Viewer still has queued.
    const bool loading = graphicsError_.isEmpty() && viewer_->isLoading();
    if (std::exchange(loading_, loading) != loading) {
        Q_EMIT loadingChanged();
    }
}

void SolidView::setHasModel(bool value) {
    if (std::exchange(hasModel_, value) != value) {
        Q_EMIT hasModelChanged();
    }
}

} // namespace solid::qt
