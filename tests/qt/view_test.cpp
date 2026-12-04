// SolidView without a window and without OpenGL: the item is created from QML, the Viewer it
// owns gets a headless engine, and the notifications reach the GUI thread through the event
// loop. Rendering itself is covered by the window tests (tests/window).
#include "solid_graphics.hpp"
#include "solid_view.hpp"
#include "viewer_link.hpp"

#include "solid/engine.hpp"
#include "solid/viewer.hpp"

#include <gtest/gtest.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QEventLoop>
#include <QtCore/QMetaEnum>
#include <QtCore/QMetaMethod>
#include <QtCore/QPointer>
#include <QtCore/QThread>
#include <QtCore/QTimer>
#include <QtGui/QSurfaceFormat>
#include <QtQml/QQmlComponent>
#include <QtQml/QQmlEngine>
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <future>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <thread>
#include <utility>
#include <vector>

namespace solid::qt {

/// Test seam: SolidView befriends this struct (and nothing else outside the plugin) so the tests
/// can drive the ViewerLink of an item, which the render thread uses in production.
struct SolidViewTestAccess {
    static ViewerLink& link(SolidView& view) {
        return *view.link_;
    }
};

} // namespace solid::qt

namespace {

using solid::qt::SolidView;
using solid::qt::SolidViewTestAccess;

std::filesystem::path model() {
    return std::filesystem::path{SOLID_TEST_DATA_DIR} / "asym.obj";
}

/// Waits until the thread of @p viewer applied every request.
bool settle(const solid::Viewer& viewer) {
    return viewer.waitUntilIdle(std::chrono::seconds{30});
}

/// Runs the event loop until @p done is true or two seconds passed.
template <typename Predicate> bool waitFor(Predicate done) {
    QEventLoop loop;
    QTimer poll;
    QTimer timeout;
    timeout.setSingleShot(true);
    QObject::connect(&poll, &QTimer::timeout, &loop, [&] {
        if (done()) {
            loop.quit();
        }
    });
    QObject::connect(&timeout, &QTimer::timeout, &loop, &QEventLoop::quit);
    poll.start(5);
    timeout.start(2000);
    loop.exec();
    return done();
}

/// Creates a SolidView the way a QML file does, through the plugin of the build tree.
class QmlFixture : public ::testing::Test {
protected:
    void SetUp() override {
        engine_.addImportPath(QString::fromUtf8(SOLID_QML_IMPORT_PATH));
        QQmlComponent component(&engine_);
        component.setData(R"(
            import QtQuick
            import Solid.Viewer
            SolidView {
                width: 100
                height: 80
                property int topView: SolidView.StandardView.Top
                property int dollyKind: SolidView.GestureKind.Dolly
                property int clearedKind: SolidView.LoadErrorKind.ModelCleared
                property int sceneLight: SolidView.LightType.SceneLight
            }
        )",
                          QUrl{});
        ASSERT_FALSE(component.isError()) << component.errorString().toStdString();
        object_.reset(component.create());
        ASSERT_NE(object_, nullptr) << component.errorString().toStdString();
        view_ = qobject_cast<SolidView*>(object_.get());
        ASSERT_NE(view_, nullptr);
    }

    /// A headless engine: the thread of libsolid applies the requests, and draws nothing.
    void attachHeadless() {
        view_->viewer()->attachEngine(solid::Engine::createHeadless());
    }

    // NOLINTBEGIN(cppcoreguidelines-non-private-member-variables-in-classes): GoogleTest fixture
    QQmlEngine engine_;
    std::unique_ptr<QObject> object_;
    SolidView* view_ = nullptr;
    // NOLINTEND(cppcoreguidelines-non-private-member-variables-in-classes)
};

TEST_F(QmlFixture, TheModuleExposesTheTypeItsEnumsAndItsInvokables) {
    const QMetaObject* meta = view_->metaObject();
    // QML instantiates a dynamic subclass of the type (it declares properties).
    EXPECT_TRUE(meta->inherits(&SolidView::staticMetaObject));
    for (const char* name : {"GestureKind", "StandardView", "LoadErrorKind", "LightType"}) {
        EXPECT_GE(meta->indexOfEnumerator(name), 0) << name;
    }
    const QMetaEnum views = meta->enumerator(meta->indexOfEnumerator("StandardView"));
    EXPECT_EQ(views.keyCount(), 7);
    EXPECT_EQ(object_->property("topView").toInt(), static_cast<int>(SolidView::StandardView::Top));
    EXPECT_EQ(object_->property("dollyKind").toInt(),
              static_cast<int>(SolidView::GestureKind::Dolly));
    EXPECT_EQ(object_->property("clearedKind").toInt(),
              static_cast<int>(SolidView::LoadErrorKind::ModelCleared));
    EXPECT_EQ(object_->property("sceneLight").toInt(),
              static_cast<int>(SolidView::LightType::SceneLight));

    for (const char* method :
         {"open(QString)", "next()", "previous()", "beginGesture(int,double,double)",
          "updateGesture(double,double)", "endGesture()", "scroll(double)",
          "pinch(double,double,double)", "rotate(double)", "resetView()", "setStandardView(int)",
          "setOrthographic(bool)", "setOption(QString,QVariant)",
          "setOptionString(QString,QString)", "addLight(QVariantMap)", "diagnostics()",
          "updateLight(uint,QVariantMap)", "removeLight(uint)", "removeAllLights()"}) {
        EXPECT_GE(meta->indexOfMethod(method), 0) << method;
    }
    for (const char* property : {"navigatorIndex", "navigatorCount", "currentPath", "hasModel",
                                 "hasGraphics", "releaseRequested", "graphicsError",
                                 "renderOnGuiThread", "mirrorVertically", "loading"}) {
        EXPECT_GE(meta->indexOfProperty(property), 0) << property;
    }
    EXPECT_GE(meta->indexOfSignal("graphicsFailed(QString)"), 0);
    EXPECT_GE(meta->indexOfSignal("graphicsErrorChanged()"), 0);
    EXPECT_GE(meta->indexOfSignal("loadStarted(QString)"), 0);
    EXPECT_GE(meta->indexOfSignal("loadingChanged()"), 0);
    EXPECT_TRUE(view_->mirrorVertically());
}

TEST_F(QmlFixture, InitialState) {
    EXPECT_EQ(view_->navigatorIndex(), 0);
    EXPECT_EQ(view_->navigatorCount(), 0);
    EXPECT_TRUE(view_->currentPath().isEmpty());
    EXPECT_FALSE(view_->hasModel());
    EXPECT_FALSE(view_->hasGraphics());
    EXPECT_FALSE(view_->releaseRequested());
    EXPECT_FALSE(view_->loading());
    EXPECT_TRUE(view_->graphicsError().isEmpty());
    EXPECT_FALSE(SolidViewTestAccess::link(*view_).graphicsFailed());
    EXPECT_FALSE(view_->renderOnGuiThread());
    const QVariantMap diagnostics = view_->diagnostics();
    EXPECT_EQ(diagnostics.value("frames").toULongLong(), 0U);
    EXPECT_EQ(diagnostics.value("renderers").toInt(), 0);
    EXPECT_EQ(diagnostics.value("firstContext").toString(), QStringLiteral("none"));
    EXPECT_EQ(diagnostics.value("releasesOnGuiThread").toInt(), 0);
    EXPECT_EQ(diagnostics.size(), 9);
}

TEST_F(QmlFixture, ModelLoadedReachesTheGuiThreadAsSignalsAndProperties) {
    attachHeadless();
    std::vector<QVariantMap> loaded;
    std::vector<bool> onGuiThread;
    int navigatorSignals = 0;
    QObject::connect(view_, &SolidView::modelLoaded, view_, [&](const QVariantMap& info) {
        loaded.push_back(info);
        onGuiThread.push_back(QThread::isMainThread());
    });
    QObject::connect(view_, &SolidView::navigatorChanged, view_,
                     [&](int, int, const QString&) { ++navigatorSignals; });

    ASSERT_TRUE(QMetaObject::invokeMethod(
        view_, "open", Q_ARG(QString, QString::fromStdString(model().string()))));
    // The thread of libsolid applies the request and notifies from there.
    ASSERT_TRUE(waitFor([&] { return !loaded.empty() && navigatorSignals > 0; }));
    EXPECT_EQ(loaded.size(), 1U);
    EXPECT_TRUE(onGuiThread.front());
    EXPECT_EQ(loaded.front().value("path").toString(), QString::fromStdString(model().string()));
    EXPECT_GT(loaded.front().value("numberOfPoints").toLongLong(), 0);
    EXPECT_TRUE(view_->hasModel());
    EXPECT_TRUE(view_->hasGraphics());
    EXPECT_EQ(view_->currentPath(), QString::fromStdString(model().string()));
    EXPECT_EQ(view_->navigatorIndex(), 0);
    EXPECT_GE(view_->navigatorCount(), 1);
}

TEST_F(QmlFixture, LoadingIsTrueAsSoonAsARequestReturnsAndFalseInTheOutcomeHandler) {
    std::vector<std::string> seen; // each signal, with the value of loading in its handler
    const auto note = [&](const char* signal) {
        seen.push_back(std::string{signal} +
                       (view_->property("loading").toBool() ? " true" : " false"));
    };
    QObject::connect(view_, &SolidView::loadingChanged, view_, [&] { note("changed"); });
    QObject::connect(view_, &SolidView::loadStarted, view_, [&](const QString& path) {
        EXPECT_EQ(path, QString::fromStdString(model().string()));
        EXPECT_TRUE(QThread::isMainThread());
        seen.emplace_back("started");
    });
    QObject::connect(view_, &SolidView::modelLoaded, view_,
                     [&](const QVariantMap&) { note("loaded"); });

    // Without graphics or a turn of the event loop: nothing but the request itself.
    ASSERT_TRUE(view_->open(QString::fromStdString(model().string())));
    EXPECT_TRUE(view_->loading());
    EXPECT_EQ(seen, std::vector<std::string>{"changed true"});

    attachHeadless();
    ASSERT_TRUE(waitFor([&] { return !seen.empty() && seen.back().starts_with("loaded"); }));
    EXPECT_FALSE(view_->loading());
    EXPECT_EQ(std::ranges::count(seen, "changed false"), 1);
    EXPECT_EQ(std::ranges::count(seen, "changed true"), 1) << "no flicker";
    EXPECT_EQ(seen.back(), "loaded false");
    EXPECT_EQ(std::ranges::count(seen, "started"), 1);
}

TEST_F(QmlFixture, LoadStartedArrivesBeforeTheLoadRuns) {
    attachHeadless();
    ASSERT_TRUE(settle(*view_->viewer()));
    solid::qt::ViewerLink& link = SolidViewTestAccess::link(*view_);
    std::promise<void> release;
    // The notifier of the item, which then holds the thread of libsolid in each of its calls.
    view_->viewer()->setNotifier(
        [&link, gui = std::this_thread::get_id(), released = release.get_future().share()] {
            link.wake();
            if (std::this_thread::get_id() != gui) {
                released.wait();
            }
        });
    std::vector<QString> started;
    int loaded = 0;
    QObject::connect(view_, &SolidView::loadStarted, view_,
                     [&](const QString& path) { started.push_back(path); });
    QObject::connect(view_, &SolidView::modelLoaded, view_, [&](const QVariantMap&) { ++loaded; });

    view_->open(QString::fromStdString(model().string()));
    EXPECT_TRUE(waitFor([&] { return !started.empty(); }));
    EXPECT_EQ(loaded, 0);
    EXPECT_TRUE(view_->loading());
    EXPECT_FALSE(view_->viewer()->waitUntilIdle(std::chrono::milliseconds{0}));
    release.set_value(); // before any assertion that would end the test with the thread held
    ASSERT_TRUE(waitFor([&] { return loaded == 1; }));
    EXPECT_EQ(started, std::vector<QString>{QString::fromStdString(model().string())});
    EXPECT_FALSE(view_->loading());
    ASSERT_TRUE(settle(*view_->viewer())); // no call left that uses the link
}

TEST_F(QmlFixture, NavigationShowsLoadingAtOnce) {
    // Requested behind the back of the item, which has not run its event loop since.
    view_->viewer()->requestOpen(model());
    ASSERT_FALSE(view_->loading());
    ASSERT_TRUE(view_->next());
    EXPECT_TRUE(view_->loading());

    view_->viewer()->releaseGraphics(); // nothing attached: the requests still count
    attachHeadless();
    view_->viewer()->releaseGraphics();
    SolidViewTestAccess::link(*view_).wake(); // as the renderer does
    EXPECT_TRUE(waitFor([&] { return !view_->loading(); }));
    ASSERT_TRUE(settle(*view_->viewer()));
    ASSERT_TRUE(view_->previous());
    EXPECT_TRUE(view_->loading()) << "a request while released";
}

TEST_F(QmlFixture, LoadingIsFalseOnceTheItemGivesUpOnTheGraphics) {
    bool loadingInHandler = true;
    QObject::connect(view_, &SolidView::graphicsFailed, view_,
                     [&](const QString&) { loadingInHandler = view_->loading(); });
    view_->open(QString::fromStdString(model().string()));
    ASSERT_TRUE(view_->loading());
    // As the renderer does when attachGraphics() throws: the Viewer still holds the request.
    SolidViewTestAccess::link(*view_).reportGraphicsFailure(QStringLiteral("no OpenGL"));
    ASSERT_TRUE(waitFor([&] { return !view_->graphicsError().isEmpty(); }));
    EXPECT_FALSE(loadingInHandler);
    EXPECT_FALSE(view_->loading());
    view_->open(QString::fromStdString(model().string()));
    EXPECT_FALSE(view_->loading());
}

TEST_F(QmlFixture, OpenReturnsWhetherTheRequestWasQueued) {
    std::vector<QString> failures;
    QObject::connect(view_, &SolidView::operationFailed, view_,
                     [&](const QString& message) { failures.push_back(message); });
    EXPECT_FALSE(view_->viewer()->navigatorState().current);
    EXPECT_TRUE(view_->open(QString::fromStdString(model().string())));
    EXPECT_EQ(view_->viewer()->navigatorState().current, model());
    EXPECT_TRUE(failures.empty());

    // Through the meta-object system, as QML and PySide6 call it.
    bool queued = false;
    ASSERT_TRUE(QMetaObject::invokeMethod(view_, "open", qReturnArg(queued),
                                          QString::fromStdString(model().string())));
    EXPECT_TRUE(queued);
    EXPECT_TRUE(failures.empty());
}

TEST_F(QmlFixture, AGraphicsFailureIsATypedEventDeliveredOnce) {
    solid::qt::ViewerLink& link = SolidViewTestAccess::link(*view_);
    std::vector<QString> graphicsFailures;
    std::vector<QString> propertyInHandler;
    std::vector<QString> operationFailures;
    int errorChanged = 0;
    std::vector<bool> onGuiThread;
    QObject::connect(view_, &SolidView::graphicsErrorChanged, view_, [&] { ++errorChanged; });
    QObject::connect(view_, &SolidView::graphicsFailed, view_, [&](const QString& message) {
        graphicsFailures.push_back(message);
        propertyInHandler.push_back(view_->property("graphicsError").toString());
        onGuiThread.push_back(QThread::isMainThread());
    });
    QObject::connect(view_, &SolidView::operationFailed, view_,
                     [&](const QString& message) { operationFailures.push_back(message); });
    ASSERT_FALSE(link.graphicsFailed());

    // The render thread reports it; the latch is visible from any thread at once.
    const QString message = QStringLiteral("cannot attach the graphics: no OpenGL");
    std::thread renderThread{[&link, &message] { link.reportGraphicsFailure(message); }};
    renderThread.join();
    EXPECT_TRUE(link.graphicsFailed());
    EXPECT_TRUE(view_->graphicsError().isEmpty()); // not delivered before the GUI thread runs

    ASSERT_TRUE(waitFor([&] { return !graphicsFailures.empty(); }));
    EXPECT_EQ(graphicsFailures, std::vector<QString>{message});
    EXPECT_EQ(propertyInHandler, std::vector<QString>{message}); // property set before the signal
    EXPECT_EQ(onGuiThread, std::vector<bool>{true});
    EXPECT_EQ(errorChanged, 1);
    EXPECT_EQ(view_->graphicsError(), message);
    EXPECT_EQ(view_->property("graphicsError").toString(), message);

    // Latched and delivered once: later reports (a new renderer failing too) change nothing.
    link.reportGraphicsFailure(QStringLiteral("a second failure"));
    link.wake();
    QCoreApplication::processEvents();
    QCoreApplication::processEvents();
    EXPECT_TRUE(link.graphicsFailed());
    EXPECT_FALSE(link.takeGraphicsFailure().has_value());
    EXPECT_EQ(graphicsFailures.size(), 1U);
    EXPECT_EQ(errorChanged, 1);
    EXPECT_EQ(view_->graphicsError(), message);
    EXPECT_TRUE(operationFailures.empty()); // no toast on top of the error page
}

TEST_F(QmlFixture, AHandlerMayDeleteTheItemOnAGraphicsFailure) {
    solid::qt::ViewerLink& link = SolidViewTestAccess::link(*view_);
    const QPointer<SolidView> guard{view_};
    int handlers = 0;
    QObject::connect(view_, &SolidView::graphicsErrorChanged, view_, [&] {
        ++handlers;
        object_.reset(); // deletes the item inside the emission
    });
    QObject::connect(view_, &SolidView::graphicsFailed, view_, [&](const QString&) { ++handlers; });
    link.reportGraphicsFailure(QStringLiteral("boom"));
    EXPECT_TRUE(waitFor([&] { return handlers > 0; }));
    view_ = nullptr;
    EXPECT_TRUE(guard.isNull());
    EXPECT_EQ(handlers, 1); // the item was gone: graphicsFailed() is not emitted
}

TEST_F(QmlFixture, LoadFailuresAreSignalsWithTheKind) {
    attachHeadless();
    std::vector<std::pair<QString, int>> failures;
    QObject::connect(view_, &SolidView::loadFailed, view_,
                     [&](const QString& path, int kind, const QString& message) {
                         EXPECT_FALSE(view_->loading());
                         EXPECT_FALSE(message.isEmpty());
                         failures.emplace_back(path, kind);
                     });
    view_->open(QStringLiteral("/nonexistent/model.obj"));
    ASSERT_TRUE(waitFor([&] { return !failures.empty(); }));
    EXPECT_EQ(failures.front().second, static_cast<int>(SolidView::LoadErrorKind::NotFound));
    EXPECT_FALSE(view_->hasModel());
}

TEST_F(QmlFixture, InvalidArgumentsAreReportedNotThrown) {
    std::vector<QString> failures;
    QObject::connect(view_, &SolidView::operationFailed, view_,
                     [&](const QString& message) { failures.push_back(message); });
    EXPECT_FALSE(view_->setOption(QStringLiteral("render.background.color"),
                                  QVariantMap{{QStringLiteral("a"), 1}}));
    EXPECT_EQ(view_->addLight({{QStringLiteral("bogus"), 1}}), 0U);
    EXPECT_FALSE(view_->updateLight(1, {{QStringLiteral("color"), 1}}));
    EXPECT_EQ(failures.size(), 3U);
}

TEST_F(QmlFixture, EngineSideErrorsComeBackAsOperationFailed) {
    attachHeadless();
    std::vector<QString> failures;
    QObject::connect(view_, &SolidView::operationFailed, view_,
                     [&](const QString& message) { failures.push_back(message); });
    EXPECT_TRUE(view_->setOption(QStringLiteral("no.such.option"), true));
    view_->removeLight(12345);
    ASSERT_TRUE(waitFor([&] { return failures.size() >= 2; }));
}

TEST_F(QmlFixture, OptionsAndLightsAreQueuedInTheViewer) {
    EXPECT_TRUE(view_->setOption(QStringLiteral("render.effect.tone_mapping"), true));
    EXPECT_TRUE(
        view_->setOption(QStringLiteral("render.background.color"), QVariantList{0.1, 0.2, 0.3}));
    EXPECT_TRUE(view_->setOption(QStringLiteral("render.show_edges"), QVariant{}));
    view_->setOptionString(QStringLiteral("render.light.intensity"), QStringLiteral("1.5"));
    const unsigned first =
        view_->addLight({{QStringLiteral("type"), QStringLiteral("SceneLight")}});
    const unsigned second = view_->addLight({});
    EXPECT_NE(first, 0U);
    EXPECT_NE(second, first);
    EXPECT_TRUE(view_->updateLight(first, {{QStringLiteral("intensity"), 0.5}}));
    view_->removeLight(second);
    // Kept until there are graphics, then applied in order.
    attachHeadless();
    ASSERT_TRUE(settle(*view_->viewer()));
    const solid::SceneModel scene = view_->viewer()->sceneModel();
    EXPECT_EQ(scene.options.count("render.effect.tone_mapping"), 1U);
    EXPECT_EQ(scene.options.count("render.background.color"), 1U);
    ASSERT_EQ(scene.lights.size(), 1U);
    view_->removeAllLights();
    ASSERT_TRUE(settle(*view_->viewer()));
    EXPECT_TRUE(view_->viewer()->sceneModel().lights.empty());
}

TEST_F(QmlFixture, AFailureOfTheEngineIsAGraphicsFailureNotAnOperationFailure) {
    std::vector<QString> graphicsFailures;
    std::vector<QString> operationFailures;
    std::vector<bool> onGuiThread;
    QObject::connect(view_, &SolidView::graphicsFailed, view_, [&](const QString& message) {
        graphicsFailures.push_back(message);
        onGuiThread.push_back(QThread::isMainThread());
    });
    QObject::connect(view_, &SolidView::operationFailed, view_,
                     [&](const QString& message) { operationFailures.push_back(message); });
    view_->viewer()->attachEngine(
        []() -> std::unique_ptr<solid::Engine> { throw std::runtime_error("no graphics today"); });
    ASSERT_TRUE(waitFor([&] { return !graphicsFailures.empty(); }));
    EXPECT_EQ(graphicsFailures, std::vector<QString>{QStringLiteral(
                                    "cannot attach the graphics: no graphics today")});
    EXPECT_EQ(onGuiThread, std::vector<bool>{true});
    EXPECT_EQ(view_->graphicsError(), graphicsFailures.front());
    EXPECT_TRUE(SolidViewTestAccess::link(*view_).graphicsFailed());
    EXPECT_TRUE(waitFor([&] { return !view_->hasGraphics(); }));
    EXPECT_TRUE(operationFailures.empty());
}

TEST_F(QmlFixture, ReleaseRequestedTurnsTrueBeforeTheGraphicsAreGone) {
    int requestedChanges = 0;
    QObject::connect(view_, &SolidView::releaseRequestedChanged, view_,
                     [&] { ++requestedChanges; });
    std::promise<void> entered;
    std::promise<void> create;
    // The engine takes as long as the test wants, as a long load would.
    view_->viewer()->attachEngine([&entered, created = create.get_future().share()] {
        entered.set_value();
        created.wait();
        return solid::Engine::createHeadless();
    });
    entered.get_future().wait();
    view_->viewer()->releaseGraphics();
    SolidViewTestAccess::link(*view_).wake(); // as the renderer does
    EXPECT_TRUE(waitFor([&] { return view_->releaseRequested(); }));
    EXPECT_TRUE(view_->hasGraphics());
    EXPECT_TRUE(view_->property("releaseRequested").toBool());
    EXPECT_EQ(requestedChanges, 1);
    create.set_value();
    EXPECT_TRUE(waitFor([&] { return !view_->hasGraphics(); }));
}

TEST_F(QmlFixture, GesturesNavigationAndViewsNeverThrowWithoutGraphics) {
    view_->beginGesture(static_cast<int>(SolidView::GestureKind::Orbit), 10, 10);
    view_->updateGesture(20, 20);
    view_->endGesture();
    view_->scroll(1);
    view_->pinch(1.1, 5, 5);
    view_->rotate(15);
    view_->resetView();
    view_->setStandardView(static_cast<int>(SolidView::StandardView::Top));
    view_->setOrthographic(true);
    std::vector<QString> failures;
    QObject::connect(view_, &SolidView::operationFailed, view_,
                     [&](const QString& message) { failures.push_back(message); });
    view_->beginGesture(99, 0, 0);
    view_->setStandardView(-1);
    EXPECT_EQ(failures.size(), 2U);
    EXPECT_FALSE(view_->next());
    EXPECT_FALSE(view_->previous());
}

TEST_F(QmlFixture, DestroyingTheItemWithQueuedNotificationsIsSafe) {
    attachHeadless();
    auto viewer = view_->viewer();
    view_->open(QString::fromStdString(model().string()));
    ASSERT_TRUE(settle(*viewer)); // the thread of libsolid queued a wake-up for the item
    object_.reset();              // the item dies before the function runs
    view_ = nullptr;
    QCoreApplication::processEvents();
    QCoreApplication::processEvents();
    // The Viewer outlives the item (the renderer would still own it) and stays usable.
    viewer->requestOpen(model());
    ASSERT_TRUE(settle(*viewer));
    viewer->releaseGraphics();
    ASSERT_TRUE(settle(*viewer));
    EXPECT_FALSE(viewer->hasGraphics());
    QCoreApplication::processEvents();
}

TEST(SolidViewFailures, AnExceptionOfTheViewerNeverLeavesAnInvokable) {
    // A filter that throws makes every request that lists the directory throw: an exception
    // escaping an invokable would terminate the program through Qt's meta-call machinery.
    auto viewer = std::make_shared<solid::Viewer>(
        [](std::string_view) -> bool { throw std::runtime_error("the filter exploded"); });
    SolidView view{viewer};
    std::vector<QString> failures;
    QObject::connect(&view, &SolidView::operationFailed, &view,
                     [&](const QString& message) { failures.push_back(message); });

    EXPECT_NO_THROW(EXPECT_FALSE(view.open(QString::fromStdString(model().string()))));
    ASSERT_EQ(failures.size(), 1U);
    EXPECT_TRUE(failures.front().contains(QStringLiteral("the filter exploded")))
        << failures.front().toStdString();
    EXPECT_NO_THROW(EXPECT_FALSE(view.next()));
    EXPECT_NO_THROW(EXPECT_FALSE(view.previous()));
    EXPECT_EQ(failures.size(), 3U);

    // Through the meta-object system, as QML calls them.
    bool queued = true;
    EXPECT_TRUE(QMetaObject::invokeMethod(&view, "open", qReturnArg(queued),
                                          QString::fromStdString(model().string())));
    EXPECT_FALSE(queued);
    EXPECT_EQ(failures.size(), 4U);
    // The item stays usable for what does not list a directory.
    view.scroll(1.0);
    view.setOrthographic(true);
    EXPECT_EQ(failures.size(), 4U);
}

TEST(SolidGraphics, SelectsDesktopOpenGLBeforeAnyWindowExists) {
    EXPECT_TRUE(solid::qt::SolidGraphics::configureGraphics());
    EXPECT_TRUE(solid::qt::SolidGraphics::configureGraphics()); // idempotent
    const QSurfaceFormat format = QSurfaceFormat::defaultFormat();
    // Left unset, Qt may pick OpenGL ES (it does on NVIDIA Wayland), which libsolid refuses.
    EXPECT_EQ(format.renderableType(), QSurfaceFormat::OpenGL);
    EXPECT_EQ(format.profile(), QSurfaceFormat::CoreProfile);
    EXPECT_EQ(format.majorVersion(), 3);
    EXPECT_EQ(format.minorVersion(), 2);
    EXPECT_GE(format.depthBufferSize(), 24);
    EXPECT_GE(format.stencilBufferSize(), 8);
    const solid::qt::SolidGraphics singleton;
    EXPECT_TRUE(singleton.configure());
}

} // namespace
