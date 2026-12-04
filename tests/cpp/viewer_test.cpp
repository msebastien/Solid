#include "viewer_test_support.hpp"

#include "solid/runtime.hpp"
#include "solid/viewer.hpp"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstddef>
#include <format>
#include <future>
#include <mutex>
#include <optional>
#include <print>
#include <stdexcept>
#include <string>
#include <thread>
#include <variant>
#include <vector>

#include <unistd.h>

namespace {

using solid::Engine;
using solid::GraphicsFailed;
using solid::LoadFailed;
using solid::LoadStarted;
using solid::ModelLoaded;
using solid::NavigatorChanged;
using solid::OperationFailed;
using solid::Viewer;
using solid::ViewerEvent;
using solid::test::dataFile;
using solid::test::eventually;
using solid::test::NotifierProbe;
using solid::test::only;
using solid::test::pumpUntilSettled;
using solid::test::releaseAndWait;
using solid::test::RenderThreadsJoined;
using solid::test::ScopedPermissions;
using solid::test::settleTimeout;
using solid::test::TempDir;
using solid::test::timed;
using solid::test::unexpectedFailures;
using std::chrono::milliseconds;

/// Whether @p future holds a solid::Error without waiting for it.
bool failedAtOnce(std::future<solid::Image>& future) {
    if (future.wait_for(milliseconds{0}) != std::future_status::ready) {
        return false;
    }
    try {
        static_cast<void>(future.get());
    } catch (const solid::Error&) {
        return true;
    }
    return false;
}

class ViewerTest : public ::testing::Test {
protected:
    std::filesystem::path model(int number) const {
        return directory_.path() / std::format("model{}.obj", number);
    }

    void makeModels(int count) const {
        for (int number = 0; number < count; ++number) {
            std::filesystem::copy_file(dataFile("asym.obj"), model(number));
        }
    }

    static solid::ModelNavigator::Filter objFiles() {
        return [](std::string_view name) { return name.ends_with(".obj"); };
    }

    // NOLINTBEGIN(cppcoreguidelines-non-private-member-variables-in-classes): GoogleTest fixture
    TempDir directory_;
    Viewer viewer_{objFiles()};
    // NOLINTEND(cppcoreguidelines-non-private-member-variables-in-classes)
};

TEST_F(ViewerTest, RequestsAreKeptWhileDetached) {
    makeModels(1);
    viewer_.requestOpen(model(0));
    EXPECT_FALSE(viewer_.hasGraphics());
    EXPECT_FALSE(viewer_.releaseRequested());
    EXPECT_FALSE(viewer_.waitUntilIdle(settleTimeout)) << "nothing applies the requests";
    EXPECT_FALSE(viewer_.presentFrame());
    EXPECT_TRUE(only<ModelLoaded>(viewer_.drainEvents()).empty());

    viewer_.attachEngine(Engine::createHeadless());
    EXPECT_TRUE(viewer_.hasGraphics());
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    EXPECT_FALSE(viewer_.presentFrame()) << "a headless engine draws nothing";
    EXPECT_FALSE(viewer_.needsRedraw());
    const auto events = viewer_.drainEvents();
    ASSERT_EQ(only<ModelLoaded>(events).size(), 1U);
    EXPECT_TRUE(only<OperationFailed>(events).empty());
    EXPECT_EQ(viewer_.sceneModel().modelPath, model(0));
}

TEST_F(ViewerTest, OpenAndNavigationRequestsAreCoalesced) {
    makeModels(12);
    NotifierProbe probe;
    probe.install(viewer_);
    viewer_.attachEngine(Engine::createHeadless());
    ASSERT_TRUE(pumpUntilSettled(viewer_));

    // The render thread is held after the first load: the ten clicks meet a busy thread.
    probe.close(1); // past LoadStarted
    viewer_.requestOpen(model(0));
    ASSERT_TRUE(probe.waitUntilHeld());
    static_cast<void>(viewer_.drainEvents());
    for (int click = 0; click < 10; ++click) {
        EXPECT_TRUE(viewer_.requestNext());
    }
    // The navigator moves immediately.
    EXPECT_EQ(viewer_.navigatorState().current, model(10));
    EXPECT_EQ(viewer_.navigatorState().index, 10U);
    EXPECT_EQ(viewer_.navigatorState().count, 12U);
    probe.open();
    ASSERT_TRUE(pumpUntilSettled(viewer_));

    const auto events = viewer_.drainEvents();
    EXPECT_EQ(only<NavigatorChanged>(events).size(), 10U);
    const auto loaded = only<ModelLoaded>(events);
    ASSERT_EQ(loaded.size(), 1U) << "ten clicks must produce one load";
    EXPECT_EQ(loaded.front().info.path, model(10));

    probe.close(1); // past LoadStarted
    viewer_.requestOpen(model(5));
    ASSERT_TRUE(probe.waitUntilHeld());
    static_cast<void>(viewer_.drainEvents());
    viewer_.requestOpen(model(1));
    viewer_.requestOpen(model(2));
    EXPECT_TRUE(viewer_.requestPrevious());
    probe.open();
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    const auto last = only<ModelLoaded>(viewer_.drainEvents());
    ASSERT_EQ(last.size(), 1U) << "the last request wins";
    EXPECT_EQ(last.front().info.path, model(1));
    EXPECT_EQ(viewer_.sceneModel().modelPath, model(1));
}

TEST_F(ViewerTest, NavigationWithoutAnotherFileDoesNothing) {
    EXPECT_FALSE(viewer_.requestNext());
    EXPECT_FALSE(viewer_.requestPrevious());
    EXPECT_TRUE(viewer_.drainEvents().empty());
    makeModels(1);
    viewer_.requestOpen(model(0));
    EXPECT_FALSE(viewer_.requestNext());
}

TEST_F(ViewerTest, FailuresBecomeEvents) {
    makeModels(1);
    viewer_.attachEngine(Engine::createHeadless());
    viewer_.requestOpen(model(0));
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    viewer_.requestOpen(dataFile("truncated.ply"));
    viewer_.requestSetOption("no.such.option", solid::OptionValue{true});
    viewer_.requestRemoveLight(99U);
    // Camera input is silently meaningless without a camera.
    viewer_.beginGesture(solid::GestureKind::Orbit, 1.0, 1.0);
    viewer_.updateGesture(2.0, 2.0);
    viewer_.endGesture();
    viewer_.scroll(1.0);
    viewer_.pinch(2.0, 1.0, 1.0);
    viewer_.rotate(3.0);
    viewer_.resetView();
    viewer_.setStandardView(solid::StandardView::Top);
    viewer_.requestResize(100, 100);
    ASSERT_TRUE(pumpUntilSettled(viewer_));

    const auto events = viewer_.drainEvents();
    const auto failures = only<LoadFailed>(events);
    ASSERT_EQ(failures.size(), 1U);
    EXPECT_EQ(failures.front().error.kind, solid::LoadErrorKind::ReaderFailed);
    EXPECT_EQ(failures.front().path, dataFile("truncated.ply"));
    EXPECT_EQ(only<OperationFailed>(events).size(), 2U);
    EXPECT_EQ(viewer_.sceneModel().modelPath, model(0)) << "previous model kept";
}

TEST_F(ViewerTest, AMissingRequestedFileDoesNotBecomeItsNeighbor) {
    // a.obj and c.obj exist, b.obj does not.
    std::filesystem::copy_file(dataFile("asym.obj"), directory_.path() / "a.obj");
    std::filesystem::copy_file(dataFile("asym.obj"), directory_.path() / "c.obj");
    viewer_.attachEngine(Engine::createHeadless());
    viewer_.requestOpen(directory_.path() / "a.obj");
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    static_cast<void>(viewer_.drainEvents());

    viewer_.requestOpen(directory_.path() / "b.obj");
    ASSERT_TRUE(pumpUntilSettled(viewer_));

    const auto events = viewer_.drainEvents();
    const auto failures = only<LoadFailed>(events);
    ASSERT_EQ(failures.size(), 1U);
    EXPECT_EQ(failures.front().path, directory_.path() / "b.obj");
    EXPECT_EQ(failures.front().error.kind, solid::LoadErrorKind::NotFound);
    const solid::NavigatorState expected{directory_.path() / "a.obj", 0U, 2U};
    EXPECT_EQ(viewer_.navigatorState(), expected) << "the model actually shown is a.obj";
    const auto changes = only<NavigatorChanged>(events);
    ASSERT_FALSE(changes.empty());
    EXPECT_EQ(changes.back().state, expected) << "the GUI is told";
    EXPECT_EQ(viewer_.sceneModel().modelPath, directory_.path() / "a.obj");

    // The browsing goes on from the requested position: c.obj is not skipped.
    EXPECT_TRUE(viewer_.requestNext());
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    const auto loaded = only<ModelLoaded>(viewer_.drainEvents());
    ASSERT_EQ(loaded.size(), 1U);
    EXPECT_EQ(loaded.front().info.path, directory_.path() / "c.obj");
    EXPECT_EQ(viewer_.navigatorState().current, directory_.path() / "c.obj");
    EXPECT_EQ(viewer_.navigatorState().index, 1U);
}

TEST_F(ViewerTest, AFailedOpenInAnotherDirectoryKeepsTheStateOfTheLoadedModel) {
    // A recent-files entry that points into another directory, which has an a.obj too.
    const TempDir other;
    std::filesystem::copy_file(dataFile("asym.obj"), directory_.path() / "a.obj");
    std::filesystem::copy_file(dataFile("asym.obj"), directory_.path() / "b.obj");
    std::filesystem::copy_file(dataFile("asym.obj"), other.path() / "a.obj");
    std::filesystem::copy_file(dataFile("asym.obj"), other.path() / "c.obj");
    std::filesystem::copy_file(dataFile("asym.obj"), other.path() / "d.obj");
    viewer_.attachEngine(Engine::createHeadless());
    viewer_.requestOpen(directory_.path() / "b.obj");
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    static_cast<void>(viewer_.drainEvents());
    const solid::NavigatorState shown{directory_.path() / "b.obj", 1U, 2U};
    ASSERT_EQ(viewer_.navigatorState(), shown);

    viewer_.requestOpen(other.path() / "b.obj"); // missing there
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    ASSERT_EQ(only<LoadFailed>(viewer_.drainEvents()).size(), 1U);
    EXPECT_EQ(viewer_.navigatorState(), shown) << "b.obj of the first directory is still shown";
    EXPECT_EQ(viewer_.sceneModel().modelPath, directory_.path() / "b.obj");
}

TEST_F(ViewerTest, AFailedFirstOpenPublishesNoCurrentFile) {
    std::filesystem::copy_file(dataFile("asym.obj"), directory_.path() / "a.obj");
    viewer_.attachEngine(Engine::createHeadless());
    viewer_.requestOpen(directory_.path() / "b.obj");
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    ASSERT_EQ(only<LoadFailed>(viewer_.drainEvents()).size(), 1U);
    EXPECT_FALSE(viewer_.navigatorState().current) << "nothing was ever loaded";
    EXPECT_EQ(viewer_.navigatorState().count, 1U);
}

TEST_F(ViewerTest, ABrokenFileInTheMiddleDoesNotStopTheBrowsing) {
    std::filesystem::copy_file(dataFile("asym.obj"), directory_.path() / "a.obj");
    std::filesystem::copy_file(dataFile("broken.obj"), directory_.path() / "b.obj");
    std::filesystem::copy_file(dataFile("asym.obj"), directory_.path() / "c.obj");
    viewer_.attachEngine(Engine::createHeadless());
    viewer_.requestOpen(directory_.path() / "a.obj");
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    static_cast<void>(viewer_.drainEvents());

    EXPECT_TRUE(viewer_.requestNext());
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    EXPECT_EQ(only<LoadFailed>(viewer_.drainEvents()).size(), 1U);
    EXPECT_EQ(viewer_.navigatorState().current, directory_.path() / "a.obj")
        << "the file shown stays current";
    EXPECT_EQ(viewer_.navigatorState().index, 0U);

    EXPECT_TRUE(viewer_.requestNext()) << "not stuck on the broken file";
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    const auto loaded = only<ModelLoaded>(viewer_.drainEvents());
    ASSERT_EQ(loaded.size(), 1U);
    EXPECT_EQ(loaded.front().info.path, directory_.path() / "c.obj");
    EXPECT_EQ(viewer_.navigatorState().current, directory_.path() / "c.obj");
    EXPECT_EQ(viewer_.navigatorState().index, 2U);

    // Back over the broken file, then onto the loaded one: nothing to load again.
    EXPECT_TRUE(viewer_.requestPrevious());
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    EXPECT_EQ(only<LoadFailed>(viewer_.drainEvents()).size(), 1U);
    EXPECT_EQ(viewer_.navigatorState().current, directory_.path() / "c.obj");
    EXPECT_FALSE(viewer_.requestNext()) << "c.obj is shown, and it follows the cursor on b.obj";
}

TEST_F(ViewerTest, AFileInAnUnlistableDirectoryIsLoadedAndNavigable) {
    if (geteuid() == 0) {
        GTEST_SKIP() << "root ignores directory permissions";
    }
    makeModels(1);
    // Traversable but not listable: the file can be opened by name.
    const ScopedPermissions restricted{directory_.path(), std::filesystem::perms::owner_write |
                                                              std::filesystem::perms::owner_exec};
    if (!ScopedPermissions::cannotList(directory_.path())) {
        GTEST_SKIP() << "this filesystem still lists a directory without read permission";
    }

    viewer_.attachEngine(Engine::createHeadless());
    viewer_.requestOpen(model(0));
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    const auto events = viewer_.drainEvents();
    ASSERT_EQ(only<ModelLoaded>(events).size(), 1U);
    EXPECT_TRUE(only<LoadFailed>(events).empty());
    const solid::NavigatorState expected{model(0), 0U, 1U};
    EXPECT_EQ(viewer_.navigatorState(), expected);
    const auto problems = only<OperationFailed>(events);
    ASSERT_EQ(problems.size(), 1U) << "the incomplete listing is reported";
    EXPECT_NE(problems.front().message.find("cannot list"), std::string::npos)
        << problems.front().message;
    EXPECT_FALSE(viewer_.requestNext()) << "the only file";
}

TEST_F(ViewerTest, TheDefaultFilterIsPrimedBeforeAnyLockIsTaken) {
    // The default filter needs the formats of f3d, which must never be queried (and so f3d
    // initialized) while a viewer lock is held. A request therefore primes them first, even
    // in a directory where the filter would never be called.
    if (solid::Runtime::isInitialized()) {
        GTEST_SKIP() << "the runtime was initialized by an earlier test of this process";
    }
    Viewer plain;
    plain.requestOpen(directory_.path() / "empty" / "model.obj");
    EXPECT_TRUE(solid::Runtime::isInitialized());
}

TEST_F(ViewerTest, SceneSurvivesReleasingTheGraphics) {
    makeModels(1);
    solid::LightState light;
    light.color = {1.0, 0.0, 0.0};
    viewer_.requestOpen(model(0));
    viewer_.requestSetOption("render.grid.enable", solid::OptionValue{true});
    viewer_.requestSetOptionString("render.light.intensity", "2.0");
    viewer_.setOrthographic(true);
    const auto kept = viewer_.requestAddLight(light);
    const auto removed = viewer_.requestAddLight(light);
    EXPECT_NE(kept, removed);
    viewer_.requestRemoveLight(removed);
    light.intensity = 0.5;
    viewer_.requestUpdateLight(kept, light);

    viewer_.attachEngine(Engine::createHeadless());
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    EXPECT_TRUE(only<OperationFailed>(viewer_.drainEvents()).empty());
    const solid::SceneModel scene = viewer_.sceneModel();
    ASSERT_EQ(scene.lights.size(), 1U);
    EXPECT_EQ(scene.lights.front(), (solid::Light{kept, light}));
    EXPECT_EQ(scene.options.size(), 3U);

    viewer_.releaseGraphics();
    viewer_.releaseGraphics();
    EXPECT_TRUE(viewer_.releaseRequested());
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    EXPECT_FALSE(viewer_.hasGraphics());
    EXPECT_EQ(viewer_.sceneModel(), scene);

    // Released again at once: nothing may be lost, whatever the thread had done.
    viewer_.attachEngine(Engine::createHeadless());
    EXPECT_FALSE(viewer_.releaseRequested());
    viewer_.releaseGraphics();
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    EXPECT_EQ(viewer_.sceneModel(), scene);
    static_cast<void>(viewer_.drainEvents());

    viewer_.attachEngine(Engine::createHeadless());
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    EXPECT_EQ(viewer_.sceneModel(), scene);
    const auto events = viewer_.drainEvents();
    ASSERT_EQ(only<ModelLoaded>(events).size(), 1U) << "the GUI learns the model is back";
    viewer_.requestRemoveAllLights();
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    EXPECT_TRUE(viewer_.sceneModel().lights.empty());
}

TEST_F(ViewerTest, ReportsAModelThatVanishedWhileDetached) {
    makeModels(1);
    viewer_.attachEngine(Engine::createHeadless());
    viewer_.requestOpen(model(0));
    viewer_.requestSetOption("render.grid.enable", solid::OptionValue{true});
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    viewer_.releaseGraphics();
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    static_cast<void>(viewer_.drainEvents());
    std::filesystem::remove(model(0));

    viewer_.attachEngine(Engine::createHeadless());
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    const auto failures = only<LoadFailed>(viewer_.drainEvents());
    ASSERT_EQ(failures.size(), 1U);
    EXPECT_EQ(failures.front().error.kind, solid::LoadErrorKind::NotFound);
    EXPECT_TRUE(viewer_.sceneModel().options.contains("render.grid.enable"));
}

TEST_F(ViewerTest, NotifierIsCalledWithoutAnyLockHeld) {
    makeModels(2);
    // Shared: a call on the render thread may outlive the test body.
    struct Seen {
        std::mutex mutex;
        int calls = 0;
        std::vector<ViewerEvent> events;
    };
    const auto seen = std::make_shared<Seen>();
    viewer_.setNotifier([this, seen] {
        // Would deadlock if the viewer still held one of its locks.
        auto events = viewer_.drainEvents();
        static_cast<void>(viewer_.navigatorState());
        static_cast<void>(viewer_.sceneModel());
        static_cast<void>(viewer_.hasGraphics());
        viewer_.requestResize(10, 10);
        const std::scoped_lock lock{seen->mutex};
        ++seen->calls;
        seen->events.insert(seen->events.end(), events.begin(), events.end());
    });
    const auto calls = [seen] {
        const std::scoped_lock lock{seen->mutex};
        return seen->calls;
    };
    viewer_.requestOpen(model(0));
    EXPECT_EQ(calls(), 1);
    EXPECT_TRUE(viewer_.requestNext());
    EXPECT_EQ(calls(), 2);
    viewer_.attachEngine(Engine::createHeadless());
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    EXPECT_EQ(calls(), 4) << "the render thread tells the start of the one load, then its outcome";
    {
        const std::scoped_lock lock{seen->mutex};
        EXPECT_EQ(only<LoadStarted>(seen->events).size(), 1U);
        EXPECT_EQ(only<ModelLoaded>(seen->events).size(), 1U);
    }

    viewer_.setNotifier([] { throw std::runtime_error("contained"); });
    EXPECT_NO_THROW(viewer_.requestOpen(model(0)));
    ASSERT_TRUE(pumpUntilSettled(viewer_)) << "a throwing notifier does not stop the thread";
    viewer_.setNotifier({});
    EXPECT_NO_THROW(viewer_.requestOpen(model(1)));
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    EXPECT_EQ(calls(), 4);
}

TEST_F(ViewerTest, RejectsMisuse) {
    EXPECT_THROW(viewer_.attachEngine(std::unique_ptr<Engine>{}), solid::Error);
    EXPECT_THROW(viewer_.attachEngine(Viewer::EngineFactory{}), solid::Error);
    EXPECT_THROW(viewer_.attachGraphics(), solid::ContextError);
    EXPECT_FALSE(viewer_.hasGraphics());
    EXPECT_FALSE(viewer_.graphicsError()) << "a missing context is the caller's to handle";
    viewer_.attachEngine(Engine::createHeadless());
    EXPECT_THROW(viewer_.attachEngine(Engine::createHeadless()), solid::Error);
    EXPECT_THROW(viewer_.attachEngine([] { return Engine::createHeadless(); }), solid::Error);
    EXPECT_THROW(viewer_.attachGraphics(), solid::Error);
}

TEST_F(ViewerTest, AnAttachWhileOneIsPendingIsIgnored) {
    std::promise<void> release;
    viewer_.attachEngine([released = release.get_future().share()] {
        released.wait();
        return Engine::createHeadless();
    });
    EXPECT_TRUE(viewer_.hasGraphics());
    EXPECT_FALSE(viewer_.waitUntilIdle(milliseconds{50})) << "the engine is not made yet";
    // As a Qt renderer might, with no context current: nothing happens.
    EXPECT_NO_THROW(viewer_.attachGraphics());
    release.set_value();
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    EXPECT_THROW(viewer_.attachGraphics(), solid::Error);
}

TEST_F(ViewerTest, AGraphicsFailureIsReportedOnceAndLatched) {
    for (const bool throwing : {true, false}) {
        makeModels(throwing ? 1 : 0);
        Viewer viewer{objFiles()};
        NotifierProbe probe;
        probe.install(viewer);
        std::promise<void> fail;
        viewer.attachEngine(
            [failed = fail.get_future().share(), throwing]() -> std::unique_ptr<Engine> {
                failed.wait();
                if (throwing) {
                    throw solid::Error("no graphics today");
                }
                return nullptr;
            });
        auto pending = viewer.requestSnapshot();
        fail.set_value();
        EXPECT_FALSE(viewer.waitUntilIdle(settleTimeout));
        ASSERT_TRUE(eventually([&] { return probe.foreignCalls() > 0; }));

        EXPECT_FALSE(viewer.hasGraphics());
        const auto failures = only<GraphicsFailed>(viewer.drainEvents());
        ASSERT_EQ(failures.size(), 1U);
        ASSERT_TRUE(viewer.graphicsError());
        EXPECT_EQ(failures.front().message, *viewer.graphicsError());
        if (throwing) {
            EXPECT_EQ(failures.front().message, "no graphics today");
        }
        EXPECT_TRUE(failedAtOnce(pending)) << "a pending snapshot fails with the graphics";
        auto refused = viewer.requestSnapshot();
        EXPECT_TRUE(failedAtOnce(refused));

        EXPECT_THROW(viewer.attachEngine(Engine::createHeadless()), solid::Error);
        // Refused for the latch, before the missing context is noticed.
        try {
            viewer.attachGraphics();
            ADD_FAILURE() << "attachGraphics() was accepted";
        } catch (const solid::ContextError& error) {
            ADD_FAILURE() << error.what();
        } catch (const solid::Error&) {
        }
        viewer.releaseGraphics();
        EXPECT_TRUE(viewer.drainEvents().empty());
    }
}

TEST_F(ViewerTest, SnapshotsFailWhenThereIsNothingToRender) {
    auto without = viewer_.requestSnapshot();
    EXPECT_TRUE(failedAtOnce(without)) << "no graphics";

    viewer_.attachEngine(Engine::createHeadless());
    auto headless = viewer_.requestSnapshot();
    ASSERT_EQ(headless.wait_for(settleTimeout), std::future_status::ready);
    EXPECT_THROW(static_cast<void>(headless.get()), solid::Error);

    NotifierProbe probe;
    probe.install(viewer_);
    probe.close();
    makeModels(1);
    viewer_.requestOpen(model(0));
    ASSERT_TRUE(probe.waitUntilHeld());
    auto pending = viewer_.requestSnapshot();
    EXPECT_EQ(pending.wait_for(milliseconds{0}), std::future_status::timeout);
    viewer_.releaseGraphics();
    EXPECT_TRUE(failedAtOnce(pending)) << "released";
    auto detaching = viewer_.requestSnapshot();
    EXPECT_TRUE(failedAtOnce(detaching)) << "during a detach";
    probe.open();
    ASSERT_TRUE(pumpUntilSettled(viewer_));

    std::future<solid::Image> orphan;
    {
        Viewer doomed;
        std::promise<void> release;
        doomed.attachEngine([released = release.get_future().share()] {
            released.wait();
            return Engine::createHeadless();
        });
        orphan = doomed.requestSnapshot();
        release.set_value();
    }
    ASSERT_EQ(orphan.wait_for(settleTimeout), std::future_status::ready);
    EXPECT_THROW(static_cast<void>(orphan.get()), solid::Error);
}

TEST_F(ViewerTest, WaitUntilIdleTimesOutWhileTheThreadIsBusy) {
    makeModels(1);
    NotifierProbe probe;
    probe.install(viewer_);
    viewer_.attachEngine(Engine::createHeadless());
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    probe.close();
    viewer_.requestOpen(model(0));
    ASSERT_TRUE(probe.waitUntilHeld());
    EXPECT_FALSE(viewer_.waitUntilIdle(milliseconds{20}));
    probe.open();
    EXPECT_TRUE(viewer_.waitUntilIdle(milliseconds::max()));
}

TEST_F(ViewerTest, AReleaseKeepsTheRequestsNotStartedAndSavesTheScene) {
    makeModels(2);
    NotifierProbe probe;
    probe.install(viewer_);
    viewer_.attachEngine(Engine::createHeadless());
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    probe.close(1);
    viewer_.requestOpen(model(0));
    ASSERT_TRUE(probe.waitUntilHeld());
    viewer_.requestOpen(model(1));
    viewer_.releaseGraphics();
    EXPECT_TRUE(viewer_.releaseRequested());
    EXPECT_TRUE(viewer_.hasGraphics()) << "until the thread is done";
    const int before = probe.foreignCalls();
    probe.open();
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    ASSERT_TRUE(probe.waitForForeignCall(before, settleTimeout)) << "the release is notified";
    EXPECT_FALSE(viewer_.hasGraphics());
    EXPECT_EQ(viewer_.sceneModel().modelPath, model(0));

    static_cast<void>(viewer_.drainEvents());
    viewer_.attachEngine(Engine::createHeadless());
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    const auto loaded = only<ModelLoaded>(viewer_.drainEvents());
    ASSERT_EQ(loaded.size(), 2U) << "the restored model, then the queued one";
    EXPECT_EQ(loaded.back().info.path, model(1));
}

TEST_F(ViewerTest, AReAttachDuringADetachWaitsForTheOldThread) {
    makeModels(1);
    NotifierProbe probe;
    probe.install(viewer_);
    viewer_.attachEngine(Engine::createHeadless());
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    probe.close(1); // past LoadStarted
    viewer_.requestOpen(model(0));
    ASSERT_TRUE(probe.waitUntilHeld()); // the old thread cannot finish
    viewer_.releaseGraphics();

    const auto created = std::make_shared<std::atomic<bool>>(false);
    viewer_.attachEngine([created] {
        created->store(true);
        return Engine::createHeadless();
    });
    EXPECT_TRUE(viewer_.hasGraphics());
    EXPECT_FALSE(viewer_.releaseRequested()) << "that was the previous attach";
    std::this_thread::sleep_for(milliseconds{200});
    EXPECT_FALSE(created->load()) << "the new engine waits for the old one to be gone";
    static_cast<void>(viewer_.drainEvents());
    probe.open();
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    EXPECT_TRUE(created->load());
    EXPECT_TRUE(viewer_.hasGraphics());
    const auto loaded = only<ModelLoaded>(viewer_.drainEvents());
    ASSERT_EQ(loaded.size(), 1U) << "the new engine restored the scene of the old one";
    EXPECT_EQ(loaded.front().info.path, model(0));
}

TEST_F(ViewerTest, DestroyingTheViewerDropsTheQueuedRequests) {
    makeModels(1);
    NotifierProbe probe;
    const auto made = std::make_shared<std::atomic<int>>(0);
    auto viewer = std::make_unique<Viewer>([made](std::string_view name) {
        ++*made;
        return name.ends_with(".obj");
    });
    probe.install(*viewer);
    viewer->attachEngine(Engine::createHeadless());
    ASSERT_TRUE(pumpUntilSettled(*viewer));
    probe.close();
    viewer->requestSetOption("render.grid.enable", solid::OptionValue{true});
    viewer->requestOpen(model(0));
    ASSERT_TRUE(probe.waitUntilHeld());
    viewer->requestOpen(model(0));
    const int calls = probe.foreignCalls();
    // A held notifier does not hold the destructor.
    EXPECT_LT(timed([&] { viewer.reset(); }), milliseconds{1000});
    probe.open();
    EXPECT_FALSE(probe.waitForForeignCall(calls, milliseconds{300})) << "the queue was dropped";
}

// -- during a load -----------------------------------------------------------------------------

/// A model that takes about a second to load, written once per test.
class LoadingViewerTest : public ViewerTest {
protected:
    void SetUp() override {
        large_ = directory_.path() / "large.obj";
        solid::test::writeLargeModel(large_, 600);
        viewer_.attachEngine(Engine::createHeadless());
        ASSERT_TRUE(pumpUntilSettled(viewer_));
    }

    /// Requests the large model and returns once its load has begun.
    void beginLoad() {
        viewer_.requestOpen(large_);
        // The thread was idle: it takes the request within this time.
        std::this_thread::sleep_for(milliseconds{50});
        ASSERT_FALSE(viewer_.waitUntilIdle(milliseconds{0})) << "the load ended too soon";
    }

    // NOLINTNEXTLINE(cppcoreguidelines-non-private-member-variables-in-classes): fixture
    std::filesystem::path large_;
};

TEST_F(LoadingViewerTest, RequestsReturnQuickly) {
    beginLoad();
    static_cast<void>(viewer_.drainEvents());
    const milliseconds slowest = std::max({
        timed([&] { viewer_.requestResize(200, 100); }),
        timed([&] { viewer_.updateGesture(1.0, 1.0); }),
        timed([&] { viewer_.requestSetOption("render.grid.enable", solid::OptionValue{true}); }),
        timed([&] { static_cast<void>(viewer_.requestAddLight({})); }),
        timed([&] { static_cast<void>(viewer_.requestNext()); }),
        timed([&] { viewer_.requestOpen(large_); }),
        timed([&] { static_cast<void>(viewer_.drainEvents()); }),
        timed([&] { static_cast<void>(viewer_.navigatorState()); }),
        timed([&] { static_cast<void>(viewer_.sceneModel()); }),
        timed([&] { static_cast<void>(viewer_.hasGraphics()); }),
        timed([&] { static_cast<void>(viewer_.needsRedraw()); }),
        timed([&] { static_cast<void>(viewer_.presentFrame()); }),
    });
    EXPECT_FALSE(viewer_.waitUntilIdle(milliseconds{0})) << "measured during the load";
    EXPECT_LT(slowest, milliseconds{50});
    std::println("[ TIMING ] slowest call during a load: {} ms", slowest.count());
}

TEST_F(LoadingViewerTest, AReleaseDoesNotWaitAndKeepsTheModelBeingLoaded) {
    beginLoad();
    const milliseconds release = timed([&] { viewer_.releaseGraphics(); });
    EXPECT_LT(release, milliseconds{50});
    EXPECT_TRUE(viewer_.releaseRequested());
    EXPECT_TRUE(viewer_.hasGraphics()) << "the load goes on";
    const milliseconds detach = timed([&] { ASSERT_TRUE(pumpUntilSettled(viewer_)); });
    std::println("[ TIMING ] release {} ms, detach {} ms later", release.count(), detach.count());
    EXPECT_FALSE(viewer_.hasGraphics());
    EXPECT_EQ(viewer_.sceneModel().modelPath, large_);
    EXPECT_EQ(only<ModelLoaded>(viewer_.drainEvents()).size(), 1U);
}

TEST_F(LoadingViewerTest, DestroyingTheViewerDoesNotWait) {
    auto viewer = std::make_unique<Viewer>();
    viewer->attachEngine(Engine::createHeadless());
    ASSERT_TRUE(pumpUntilSettled(*viewer));
    viewer->requestOpen(large_);
    std::this_thread::sleep_for(milliseconds{50});
    ASSERT_FALSE(viewer->waitUntilIdle(milliseconds{0}));
    const RenderThreadsJoined joined;
    const milliseconds destruction = timed([&] { viewer.reset(); });
    const milliseconds join = timed([] { solid::Runtime::joinRenderThreads(); });
    std::println("[ TIMING ] ~Viewer {} ms, join {} ms later", destruction.count(), join.count());
    EXPECT_LT(destruction, milliseconds{50});
    EXPECT_GT(join, milliseconds{100}) << "the load was still running";
}

TEST_F(LoadingViewerTest, JoiningTheRenderThreadsWaitsForTheLoadAndIsFinal) {
    beginLoad();
    viewer_.requestOpen(dataFile("cube.obj")); // not started: dropped by the shut down
    const RenderThreadsJoined joined;
    const milliseconds join = timed([] { solid::Runtime::joinRenderThreads(); });
    std::println("[ TIMING ] joinRenderThreads during a load: {} ms", join.count());
    EXPECT_GT(join, milliseconds{100});
    solid::Runtime::joinRenderThreads(); // idempotent
    EXPECT_FALSE(viewer_.hasGraphics());
    EXPECT_FALSE(viewer_.releaseRequested());
    EXPECT_FALSE(viewer_.waitUntilIdle(settleTimeout));
    EXPECT_FALSE(viewer_.isLoading()) << "the queued request will not load";
    EXPECT_EQ(viewer_.sceneModel().modelPath, large_) << "the scene is saved";
    auto snapshot = viewer_.requestSnapshot();
    EXPECT_TRUE(failedAtOnce(snapshot));
    viewer_.releaseGraphics();
    static_cast<void>(viewer_.drainEvents());

    // Any later attach reports the failure and starts no thread.
    const auto created = std::make_shared<std::atomic<bool>>(false);
    Viewer later;
    later.attachEngine([created] {
        created->store(true);
        return Engine::createHeadless();
    });
    EXPECT_FALSE(later.hasGraphics());
    EXPECT_EQ(only<GraphicsFailed>(later.drainEvents()).size(), 1U);
    EXPECT_TRUE(later.graphicsError());
    Viewer toolkit;
    EXPECT_NO_THROW(toolkit.attachGraphics()) << "no context is needed to be told";
    EXPECT_EQ(only<GraphicsFailed>(toolkit.drainEvents()).size(), 1U);
    solid::Runtime::joinRenderThreads();
    EXPECT_FALSE(created->load());
}

// -- the loading state -------------------------------------------------------------------------

/// The index of the first event of type Event, or the number of events.
template <typename Event> std::ptrdiff_t firstOf(const std::vector<ViewerEvent>& events) {
    return std::ranges::find_if(
               events,
               [](const ViewerEvent& event) { return std::holds_alternative<Event>(event); }) -
           events.begin();
}

TEST_F(ViewerTest, LoadStartedIsNotifiedBeforeTheLoadAndAfterTheEarlierEvents) {
    makeModels(1);
    NotifierProbe probe;
    probe.install(viewer_);
    // One batch: the failing option comes before the load.
    viewer_.requestSetOption("no.such.option", solid::OptionValue{true});
    viewer_.requestOpen(model(0));
    probe.close();
    viewer_.attachEngine(Engine::createHeadless());
    ASSERT_TRUE(probe.waitUntilHeld()); // in the notification of LoadStarted

    const auto before = viewer_.drainEvents();
    ASSERT_EQ(before.size(), 3U);
    ASSERT_EQ(only<LoadStarted>(before).size(), 1U);
    EXPECT_LT(firstOf<OperationFailed>(before), firstOf<LoadStarted>(before));
    EXPECT_EQ(only<LoadStarted>(before).front().path, model(0));
    EXPECT_TRUE(viewer_.isLoading());
    EXPECT_FALSE(viewer_.sceneModel().modelPath) << "the load has not started";
    probe.open();
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    EXPECT_FALSE(viewer_.isLoading());
    const auto after = viewer_.drainEvents();
    EXPECT_EQ(only<ModelLoaded>(after).size(), 1U);
    EXPECT_TRUE(only<LoadStarted>(after).empty());
}

TEST_F(LoadingViewerTest, LoadStartedArrivesWhileTheLoadIsStillRunning) {
    NotifierProbe probe;
    probe.install(viewer_);
    EXPECT_FALSE(viewer_.isLoading());
    viewer_.requestOpen(large_);
    EXPECT_TRUE(viewer_.isLoading()) << "already when the request returns";
    // The first call of the render thread; the next one is for the outcome, a second later.
    ASSERT_TRUE(probe.waitForForeignCall(0, settleTimeout));
    const auto events = viewer_.drainEvents();
    EXPECT_FALSE(viewer_.waitUntilIdle(milliseconds{0})) << "the load goes on";
    ASSERT_EQ(only<LoadStarted>(events).size(), 1U);
    EXPECT_EQ(only<LoadStarted>(events).front().path, large_);
    EXPECT_TRUE(only<ModelLoaded>(events).empty());
    EXPECT_TRUE(viewer_.isLoading());
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    EXPECT_FALSE(viewer_.isLoading());
    EXPECT_EQ(only<ModelLoaded>(viewer_.drainEvents()).size(), 1U);
}

TEST_F(ViewerTest, IsLoadingStaysTrueUntilTheOutcomeOfTheLastPendingOpen) {
    makeModels(2);
    NotifierProbe probe;
    probe.install(viewer_);
    viewer_.attachEngine(Engine::createHeadless());
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    probe.close();
    viewer_.requestOpen(model(0));
    ASSERT_TRUE(probe.waitUntilHeld()); // LoadStarted of the first
    EXPECT_TRUE(viewer_.requestNext());
    probe.open();
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    EXPECT_FALSE(viewer_.isLoading());
    static_cast<void>(viewer_.drainEvents());

    // Held after the first load: its outcome is out, the second still waits.
    probe.close(1);
    viewer_.requestOpen(model(0));
    ASSERT_TRUE(probe.waitUntilHeld());
    viewer_.requestOpen(model(1));
    EXPECT_EQ(only<ModelLoaded>(viewer_.drainEvents()).size(), 1U);
    EXPECT_TRUE(viewer_.isLoading());
    probe.open();
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    EXPECT_FALSE(viewer_.isLoading());
    const auto events = viewer_.drainEvents();
    ASSERT_EQ(only<LoadStarted>(events).size(), 1U);
    EXPECT_EQ(only<LoadStarted>(events).front().path, model(1));
}

TEST_F(ViewerTest, IsLoadingNeverFlickersWhileTheThreadWorksThroughABatch) {
    makeModels(2);
    NotifierProbe probe;
    probe.install(viewer_);
    viewer_.attachEngine(Engine::createHeadless());
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    probe.close(1);
    viewer_.requestOpen(model(0));
    ASSERT_TRUE(probe.waitUntilHeld());
    static_cast<void>(viewer_.drainEvents());
    // The open comes last in a long batch: the thread holds it for a while before its turn.
    for (int count = 0; count < 20000; ++count) {
        viewer_.requestSetOption("render.grid.enable", solid::OptionValue{count % 2 == 0});
    }
    viewer_.requestOpen(model(1));
    probe.open();

    const auto deadline = std::chrono::steady_clock::now() + settleTimeout;
    while (true) {
        const bool loading = viewer_.isLoading(); // read before the events, on purpose
        if (!only<ModelLoaded>(viewer_.drainEvents()).empty()) {
            break;
        }
        ASSERT_TRUE(loading) << "false before the outcome was published";
        ASSERT_LT(std::chrono::steady_clock::now(), deadline);
    }
    EXPECT_FALSE(viewer_.isLoading()) << "published with the outcome";
}

TEST_F(ViewerTest, IsLoadingIsFalseAfterAFailedLoad) {
    makeModels(0);
    viewer_.attachEngine(Engine::createHeadless());
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    for (const auto& file : {model(7), dataFile("truncated.ply")}) {
        viewer_.requestOpen(file);
        ASSERT_TRUE(pumpUntilSettled(viewer_));
        EXPECT_FALSE(viewer_.isLoading());
        const auto events = viewer_.drainEvents();
        ASSERT_EQ(only<LoadStarted>(events).size(), 1U);
        EXPECT_EQ(only<LoadStarted>(events).front().path, file);
        EXPECT_EQ(only<LoadFailed>(events).size(), 1U);
        EXPECT_LT(firstOf<LoadStarted>(events), firstOf<LoadFailed>(events));
    }
}

TEST_F(ViewerTest, IsLoadingFollowsTheReleaseAndTheRequestsMadeWhileDetached) {
    makeModels(2);
    EXPECT_FALSE(viewer_.isLoading());
    viewer_.requestOpen(model(0));
    EXPECT_TRUE(viewer_.isLoading()) << "queued before the first attach";
    EXPECT_TRUE(only<LoadStarted>(viewer_.drainEvents()).empty());

    NotifierProbe probe;
    probe.install(viewer_);
    viewer_.attachEngine(Engine::createHeadless());
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    EXPECT_FALSE(viewer_.isLoading());
    static_cast<void>(viewer_.drainEvents());

    // Released with a load running and another one queued.
    probe.close();
    viewer_.requestOpen(model(0));
    ASSERT_TRUE(probe.waitUntilHeld());
    viewer_.requestOpen(model(1));
    viewer_.releaseGraphics();
    EXPECT_FALSE(viewer_.isLoading()) << "while the release goes on";
    const int held = probe.foreignCalls();
    probe.open();
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    // The outcome, then the release: both made before the probe is closed again.
    ASSERT_TRUE(probe.waitForForeignCall(held + 1, settleTimeout));
    ASSERT_FALSE(viewer_.hasGraphics());
    EXPECT_FALSE(viewer_.isLoading()) << "the queued request is kept, but nothing loads";

    // A request made while detached shows at once.
    viewer_.requestOpen(model(1));
    EXPECT_TRUE(viewer_.isLoading());
    viewer_.releaseGraphics(); // nothing to release: no change
    EXPECT_TRUE(viewer_.isLoading());
    static_cast<void>(viewer_.drainEvents());

    // The restore of model 0 comes first, then the queued open.
    probe.close(1); // held in LoadStarted of the second
    viewer_.attachEngine(Engine::createHeadless());
    ASSERT_TRUE(probe.waitUntilHeld());
    EXPECT_TRUE(viewer_.isLoading());
    probe.open();
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    EXPECT_FALSE(viewer_.isLoading());
    const auto events = viewer_.drainEvents();
    const auto started = only<LoadStarted>(events);
    ASSERT_EQ(started.size(), 2U);
    EXPECT_EQ(started.front().path, model(0)) << "the restored model";
    EXPECT_EQ(started.back().path, model(1));
    EXPECT_EQ(only<ModelLoaded>(events).size(), 2U);
    EXPECT_LT(firstOf<LoadStarted>(events), firstOf<ModelLoaded>(events));
}

TEST_F(ViewerTest, ARestoreIsLoadingFromTheAttach) {
    makeModels(1);
    NotifierProbe probe;
    probe.install(viewer_);
    viewer_.attachEngine(Engine::createHeadless());
    viewer_.requestOpen(model(0));
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    ASSERT_TRUE(releaseAndWait(viewer_, probe));
    static_cast<void>(viewer_.drainEvents());
    EXPECT_FALSE(viewer_.isLoading());

    std::promise<void> release;
    viewer_.attachEngine([released = release.get_future().share()] {
        released.wait();
        return Engine::createHeadless();
    });
    EXPECT_TRUE(viewer_.isLoading()) << "before the engine exists";
    probe.close();
    release.set_value();
    ASSERT_TRUE(probe.waitUntilHeld());
    const auto events = viewer_.drainEvents();
    ASSERT_EQ(only<LoadStarted>(events).size(), 1U);
    EXPECT_EQ(only<LoadStarted>(events).front().path, model(0));
    EXPECT_TRUE(only<ModelLoaded>(events).empty());
    probe.open();
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    EXPECT_FALSE(viewer_.isLoading());

    // With nothing to restore, an attach loads nothing.
    Viewer empty;
    std::promise<void> never;
    empty.attachEngine([released = never.get_future().share()] {
        released.wait();
        return Engine::createHeadless();
    });
    EXPECT_FALSE(empty.isLoading());
    never.set_value();
}

TEST_F(ViewerTest, AReAttachDuringALoadStaysLoadingAndTheEndIsNotified) {
    makeModels(0);
    NotifierProbe probe;
    probe.install(viewer_);
    viewer_.attachEngine(Engine::createHeadless());
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    probe.close();
    viewer_.requestOpen(model(0)); // missing: nothing will be left to restore
    ASSERT_TRUE(probe.waitUntilHeld());
    viewer_.releaseGraphics();
    viewer_.attachEngine(Engine::createHeadless());
    EXPECT_TRUE(viewer_.isLoading()) << "the old thread still holds the load";
    const int calls = probe.foreignCalls();
    probe.open();
    // The failure, the end of the old thread, and the new thread: no event, yet it must say
    // that it stopped loading.
    ASSERT_TRUE(probe.waitForForeignCall(calls + 2, settleTimeout));
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    EXPECT_FALSE(viewer_.isLoading());
    EXPECT_EQ(only<LoadFailed>(viewer_.drainEvents()).size(), 1U);
}

TEST_F(ViewerTest, IsLoadingIsFalseWhenTheGraphicsCannotLoad) {
    makeModels(1);
    viewer_.requestOpen(model(0));
    ASSERT_TRUE(viewer_.isLoading());
    EXPECT_THROW(viewer_.attachGraphics(), solid::ContextError);
    EXPECT_FALSE(viewer_.isLoading()) << "no context";

    viewer_.attachEngine(Engine::createHeadless()); // a later attach works
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    EXPECT_EQ(only<ModelLoaded>(viewer_.drainEvents()).size(), 1U);
    viewer_.releaseGraphics();
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    viewer_.requestOpen(model(0));
    EXPECT_TRUE(viewer_.isLoading());

    std::promise<void> fail;
    viewer_.attachEngine([failed = fail.get_future().share()]() -> std::unique_ptr<Engine> {
        failed.wait();
        throw solid::Error("no graphics today");
    });
    EXPECT_TRUE(viewer_.isLoading());
    fail.set_value();
    EXPECT_FALSE(viewer_.waitUntilIdle(settleTimeout));
    EXPECT_FALSE(viewer_.isLoading()) << "GraphicsFailed";
    viewer_.requestOpen(model(0));
    EXPECT_FALSE(viewer_.isLoading()) << "latched";
}

TEST_F(ViewerTest, ARenderThreadThatCannotStartChangesNothing) {
    makeModels(1);
    NotifierProbe probe;
    probe.install(viewer_);

    // After a failed attach: still nothing is going to load.
    viewer_.requestOpen(model(0));
    EXPECT_THROW(viewer_.attachGraphics(), solid::ContextError);
    solid::internal::failNextRenderThreadStartForTests();
    EXPECT_THROW(viewer_.attachEngine(Engine::createHeadless()), solid::Error);
    EXPECT_FALSE(viewer_.isLoading());
    EXPECT_FALSE(viewer_.hasGraphics());
    EXPECT_FALSE(viewer_.graphicsError());
    auto snapshot = viewer_.requestSnapshot();
    EXPECT_TRUE(failedAtOnce(snapshot));

    viewer_.attachEngine(Engine::createHeadless());
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    EXPECT_EQ(only<ModelLoaded>(viewer_.drainEvents()).size(), 1U);

    // While the previous thread is still detaching, with a request kept.
    probe.close();
    viewer_.requestOpen(model(0));
    ASSERT_TRUE(probe.waitUntilHeld());
    viewer_.requestOpen(model(0));
    viewer_.releaseGraphics();
    solid::internal::failNextRenderThreadStartForTests();
    EXPECT_THROW(viewer_.attachEngine(Engine::createHeadless()), solid::Error);
    EXPECT_FALSE(viewer_.isLoading()) << "released, and no attach succeeded since";
    EXPECT_TRUE(viewer_.hasGraphics()) << "the previous thread is still there";
    EXPECT_TRUE(viewer_.releaseRequested());
    auto detaching = viewer_.requestSnapshot();
    EXPECT_TRUE(failedAtOnce(detaching));
    probe.open();
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    static_cast<void>(viewer_.drainEvents());
    viewer_.attachEngine(Engine::createHeadless());
    ASSERT_TRUE(pumpUntilSettled(viewer_));
    EXPECT_EQ(only<ModelLoaded>(viewer_.drainEvents()).size(), 2U)
        << "the restored model, then the kept request";
}

TEST_F(ViewerTest, GuiAndGraphicsThreadsRunConcurrently) {
    constexpr int modelCount = 5;
    constexpr int iterations = 300;
    makeModels(modelCount);

    const auto notifications = std::make_shared<std::atomic<int>>(0);
    viewer_.setNotifier([notifications] { ++*notifications; });
    viewer_.requestOpen(model(0));
    viewer_.attachEngine(Engine::createHeadless());

    std::vector<ViewerEvent> events;
    std::atomic<bool> producerDone{false};

    std::jthread gui{[this, &events, &producerDone, notifications] {
        for (int step = 0; step < iterations; ++step) {
            if (step % 7 == 0) {
                viewer_.requestOpen(model(step % modelCount));
            } else if (step % 2 == 0) {
                viewer_.requestNext();
            } else {
                viewer_.requestPrevious();
            }
            viewer_.requestResize(100 + step, 100);
            viewer_.beginGesture(solid::GestureKind::Orbit, 0.0, 0.0);
            viewer_.updateGesture(step, step);
            viewer_.updateGesture(step + 1, step);
            viewer_.endGesture();
            viewer_.requestSetOption("render.grid.enable", solid::OptionValue{step % 2 == 0});
            const auto light = viewer_.requestAddLight({});
            viewer_.requestRemoveLight(light);
            if (step % 50 == 0) {
                viewer_.setNotifier([notifications] { ++*notifications; });
            }
            static_cast<void>(viewer_.sceneModel());
            static_cast<void>(viewer_.navigatorState());
            static_cast<void>(viewer_.hasGraphics());
            auto drained = viewer_.drainEvents();
            events.insert(events.end(), drained.begin(), drained.end());
            // Regularly wait for the render thread to take the queue, so that many batches
            // really overlap with the requests instead of everything being coalesced.
            if (step % 5 == 0) {
                static_cast<void>(viewer_.waitUntilIdle(settleTimeout));
            }
            // Detach and re-attach while the previous thread may still be working.
            if (step % 97 == 96) {
                viewer_.releaseGraphics();
                viewer_.attachEngine(Engine::createHeadless());
            }
        }
        producerDone.store(true);
    }};

    // Polls the state and nothing else: no other call of this thread synchronizes it with
    // the writers, so an unprotected member shows up under ThreadSanitizer.
    std::jthread observer{[this, &producerDone] {
        std::size_t seen = 0;
        while (!producerDone.load()) {
            seen += viewer_.sceneModel().options.size();
            static_cast<void>(viewer_.needsRedraw());
            static_cast<void>(viewer_.releaseRequested());
            std::this_thread::yield();
        }
        static_cast<void>(seen);
    }};

    gui.join();
    observer.join();
    ASSERT_TRUE(pumpUntilSettled(viewer_));

    auto remaining = viewer_.drainEvents();
    events.insert(events.end(), remaining.begin(), remaining.end());
    for (const auto& failure : only<OperationFailed>(events)) {
        ADD_FAILURE() << failure.message;
    }
    EXPECT_TRUE(only<LoadFailed>(events).empty());
    const auto loaded = only<ModelLoaded>(events);
    EXPECT_GT(loaded.size(), 5U) << "the threads did not interleave";
    ASSERT_FALSE(loaded.empty());
    // The last request wins, whatever was coalesced on the way.
    EXPECT_EQ(loaded.back().info.path, viewer_.navigatorState().current);
    EXPECT_EQ(viewer_.sceneModel().modelPath, viewer_.navigatorState().current);
    EXPECT_TRUE(viewer_.sceneModel().lights.empty());
    EXPECT_GT(notifications->load(), 0);
}

// Several viewers, each with its own graphics thread, as in an application with several
// windows. Headless engines draw nothing, so this does not show the f3d state that the lock of
// libsolid protects (the GpuThreads tests do), but it runs under ThreadSanitizer and checks that
// the libsolid state behind the lock (engines, models, options, lights) is race free.
TEST(ViewersOnSeveralThreads, EachGraphicsThreadLoadsAndReleasesItsOwnScene) {
    constexpr int threadCount = 3;
    constexpr int frames = 40;
    std::vector<std::string> failures(threadCount);
    {
        std::vector<std::jthread> threads;
        for (int index = 0; index < threadCount; ++index) {
            threads.emplace_back([index, &failures] {
                try {
                    Viewer viewer;
                    viewer.requestOpen(dataFile(index % 2 == 0 ? "asym.obj" : "cube.obj"));
                    viewer.attachEngine(Engine::createHeadless());
                    for (int frame = 0; frame < frames; ++frame) {
                        viewer.requestSetOption("render.grid.enable",
                                                solid::OptionValue{frame % 2 == 0});
                        const auto light = viewer.requestAddLight({});
                        viewer.requestRemoveLight(light);
                        if (frame % 3 == 0 && !pumpUntilSettled(viewer)) {
                            failures[static_cast<std::size_t>(index)] = "not settled";
                        }
                        if (frame % 10 == 9) {
                            viewer.releaseGraphics();
                            viewer.attachEngine(Engine::createHeadless());
                        }
                    }
                    if (!pumpUntilSettled(viewer)) {
                        failures[static_cast<std::size_t>(index)] = "not settled";
                    }
                    for (const ViewerEvent& event : viewer.drainEvents()) {
                        if (const auto* failed = std::get_if<OperationFailed>(&event)) {
                            failures[static_cast<std::size_t>(index)] = failed->message;
                        }
                    }
                    if (!viewer.sceneModel().modelPath) {
                        failures[static_cast<std::size_t>(index)] = "no model";
                    }
                    viewer.releaseGraphics();
                } catch (const std::exception& exception) {
                    failures[static_cast<std::size_t>(index)] = exception.what();
                }
            });
        }
    }
    for (const std::string& failure : failures) {
        EXPECT_EQ(failure, "");
    }
}

} // namespace
