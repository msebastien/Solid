#include "test_support.hpp"

#include "solid/runtime.hpp"
#include "solid/viewer.hpp"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <format>
#include <optional>
#include <stdexcept>
#include <string>
#include <thread>
#include <variant>
#include <vector>

#include <unistd.h>

namespace {

using solid::Engine;
using solid::LoadFailed;
using solid::ModelLoaded;
using solid::NavigatorChanged;
using solid::OperationFailed;
using solid::Viewer;
using solid::ViewerEvent;
using solid::test::dataFile;
using solid::test::ScopedPermissions;
using solid::test::TempDir;

template <typename Event> std::vector<Event> only(const std::vector<ViewerEvent>& events) {
    std::vector<Event> result;
    for (const ViewerEvent& event : events) {
        if (const auto* typed = std::get_if<Event>(&event)) {
            result.push_back(*typed);
        }
    }
    return result;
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
    EXPECT_FALSE(viewer_.needsRedraw());
    viewer_.requestOpen(model(0));
    EXPECT_TRUE(viewer_.needsRedraw());
    EXPECT_FALSE(viewer_.hasGraphics());
    EXPECT_FALSE(viewer_.renderFrame());
    EXPECT_TRUE(viewer_.needsRedraw());
    EXPECT_TRUE(only<ModelLoaded>(viewer_.drainEvents()).empty());

    viewer_.attachEngine(Engine::createHeadless());
    EXPECT_TRUE(viewer_.hasGraphics());
    EXPECT_FALSE(viewer_.renderFrame()) << "a headless engine draws nothing";
    EXPECT_FALSE(viewer_.needsRedraw());
    const auto events = viewer_.drainEvents();
    ASSERT_EQ(only<ModelLoaded>(events).size(), 1U);
    EXPECT_TRUE(only<OperationFailed>(events).empty());
    EXPECT_EQ(viewer_.sceneModel().modelPath, model(0));
}

TEST_F(ViewerTest, OpenAndNavigationRequestsAreCoalesced) {
    makeModels(12);
    viewer_.attachEngine(Engine::createHeadless());
    viewer_.requestOpen(model(0));
    viewer_.renderFrame();
    static_cast<void>(viewer_.drainEvents());

    for (int click = 0; click < 10; ++click) {
        EXPECT_TRUE(viewer_.requestNext());
    }
    // The navigator moves immediately.
    EXPECT_EQ(viewer_.navigatorState().current, model(10));
    EXPECT_EQ(viewer_.navigatorState().index, 10U);
    EXPECT_EQ(viewer_.navigatorState().count, 12U);
    viewer_.renderFrame();

    const auto events = viewer_.drainEvents();
    EXPECT_EQ(only<NavigatorChanged>(events).size(), 10U);
    const auto loaded = only<ModelLoaded>(events);
    ASSERT_EQ(loaded.size(), 1U) << "ten clicks must produce one load";
    EXPECT_EQ(loaded.front().info.path, model(10));

    viewer_.requestOpen(model(1));
    viewer_.requestOpen(model(2));
    EXPECT_TRUE(viewer_.requestPrevious());
    viewer_.renderFrame();
    const auto last = only<ModelLoaded>(viewer_.drainEvents());
    ASSERT_EQ(last.size(), 1U);
    EXPECT_EQ(last.front().info.path, model(1));
}

TEST_F(ViewerTest, NavigationWithoutAnotherFileDoesNothing) {
    EXPECT_FALSE(viewer_.requestNext());
    EXPECT_FALSE(viewer_.requestPrevious());
    EXPECT_TRUE(viewer_.drainEvents().empty());
    EXPECT_FALSE(viewer_.needsRedraw());
    makeModels(1);
    viewer_.requestOpen(model(0));
    EXPECT_FALSE(viewer_.requestNext());
}

TEST_F(ViewerTest, FailuresBecomeEvents) {
    makeModels(1);
    viewer_.attachEngine(Engine::createHeadless());
    viewer_.requestOpen(model(0));
    viewer_.renderFrame();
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
    viewer_.renderFrame();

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
    viewer_.renderFrame();
    static_cast<void>(viewer_.drainEvents());

    viewer_.requestOpen(directory_.path() / "b.obj");
    viewer_.renderFrame();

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
    viewer_.renderFrame();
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
    viewer_.renderFrame();
    static_cast<void>(viewer_.drainEvents());
    const solid::NavigatorState shown{directory_.path() / "b.obj", 1U, 2U};
    ASSERT_EQ(viewer_.navigatorState(), shown);

    viewer_.requestOpen(other.path() / "b.obj"); // missing there
    viewer_.renderFrame();
    ASSERT_EQ(only<LoadFailed>(viewer_.drainEvents()).size(), 1U);
    EXPECT_EQ(viewer_.navigatorState(), shown) << "b.obj of the first directory is still shown";
    EXPECT_EQ(viewer_.sceneModel().modelPath, directory_.path() / "b.obj");
}

TEST_F(ViewerTest, AFailedFirstOpenPublishesNoCurrentFile) {
    std::filesystem::copy_file(dataFile("asym.obj"), directory_.path() / "a.obj");
    viewer_.attachEngine(Engine::createHeadless());
    viewer_.requestOpen(directory_.path() / "b.obj");
    viewer_.renderFrame();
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
    viewer_.renderFrame();
    static_cast<void>(viewer_.drainEvents());

    EXPECT_TRUE(viewer_.requestNext());
    viewer_.renderFrame();
    EXPECT_EQ(only<LoadFailed>(viewer_.drainEvents()).size(), 1U);
    EXPECT_EQ(viewer_.navigatorState().current, directory_.path() / "a.obj")
        << "the file shown stays current";
    EXPECT_EQ(viewer_.navigatorState().index, 0U);

    EXPECT_TRUE(viewer_.requestNext()) << "not stuck on the broken file";
    viewer_.renderFrame();
    const auto loaded = only<ModelLoaded>(viewer_.drainEvents());
    ASSERT_EQ(loaded.size(), 1U);
    EXPECT_EQ(loaded.front().info.path, directory_.path() / "c.obj");
    EXPECT_EQ(viewer_.navigatorState().current, directory_.path() / "c.obj");
    EXPECT_EQ(viewer_.navigatorState().index, 2U);

    // Back over the broken file, then onto the loaded one: nothing to load again.
    EXPECT_TRUE(viewer_.requestPrevious());
    viewer_.renderFrame();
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
    viewer_.renderFrame();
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
    viewer_.renderFrame();
    EXPECT_TRUE(only<OperationFailed>(viewer_.drainEvents()).empty());
    const solid::SceneModel scene = viewer_.sceneModel();
    ASSERT_EQ(scene.lights.size(), 1U);
    EXPECT_EQ(scene.lights.front(), (solid::Light{kept, light}));
    EXPECT_EQ(scene.options.size(), 3U);

    viewer_.releaseGraphics();
    viewer_.releaseGraphics();
    EXPECT_FALSE(viewer_.hasGraphics());
    EXPECT_EQ(viewer_.sceneModel(), scene);

    // Released again before any frame: nothing may be lost.
    viewer_.attachEngine(Engine::createHeadless());
    viewer_.releaseGraphics();
    EXPECT_EQ(viewer_.sceneModel(), scene);

    viewer_.attachEngine(Engine::createHeadless());
    viewer_.renderFrame();
    EXPECT_EQ(viewer_.sceneModel(), scene);
    const auto events = viewer_.drainEvents();
    ASSERT_EQ(only<ModelLoaded>(events).size(), 1U) << "the GUI learns the model is back";
    viewer_.requestRemoveAllLights();
    viewer_.renderFrame();
    EXPECT_TRUE(viewer_.sceneModel().lights.empty());
}

TEST_F(ViewerTest, ReportsAModelThatVanishedWhileDetached) {
    makeModels(1);
    viewer_.attachEngine(Engine::createHeadless());
    viewer_.requestOpen(model(0));
    viewer_.requestSetOption("render.grid.enable", solid::OptionValue{true});
    viewer_.renderFrame();
    viewer_.releaseGraphics();
    static_cast<void>(viewer_.drainEvents());
    std::filesystem::remove(model(0));

    viewer_.attachEngine(Engine::createHeadless());
    viewer_.renderFrame();
    const auto failures = only<LoadFailed>(viewer_.drainEvents());
    ASSERT_EQ(failures.size(), 1U);
    EXPECT_EQ(failures.front().error.kind, solid::LoadErrorKind::NotFound);
    EXPECT_TRUE(viewer_.sceneModel().options.contains("render.grid.enable"));
}

TEST_F(ViewerTest, NotifierIsCalledWithoutAnyLockHeld) {
    makeModels(2);
    int calls = 0;
    std::vector<ViewerEvent> received;
    viewer_.setNotifier([&] {
        ++calls;
        // Would deadlock if the viewer still held one of its locks.
        auto events = viewer_.drainEvents();
        static_cast<void>(viewer_.navigatorState());
        static_cast<void>(viewer_.sceneModel());
        viewer_.requestResize(10, 10);
        received.insert(received.end(), events.begin(), events.end());
    });
    viewer_.requestOpen(model(0));
    EXPECT_EQ(calls, 1);
    EXPECT_TRUE(viewer_.requestNext());
    EXPECT_EQ(calls, 2);
    viewer_.attachEngine(Engine::createHeadless());
    viewer_.renderFrame();
    EXPECT_EQ(calls, 3);
    EXPECT_EQ(only<ModelLoaded>(received).size(), 1U);

    viewer_.setNotifier([] { throw std::runtime_error("contained"); });
    EXPECT_NO_THROW(viewer_.requestOpen(model(0)));
    viewer_.setNotifier({});
    EXPECT_NO_THROW(viewer_.requestOpen(model(1)));
    EXPECT_EQ(calls, 3);
}

TEST_F(ViewerTest, RejectsMisuse) {
    EXPECT_THROW(viewer_.attachEngine(nullptr), solid::Error);
    EXPECT_THROW(viewer_.attachGraphics(), solid::ContextError);
    EXPECT_FALSE(viewer_.hasGraphics());
    viewer_.attachEngine(Engine::createHeadless());
    EXPECT_THROW(viewer_.attachEngine(Engine::createHeadless()), solid::Error);
    EXPECT_THROW(viewer_.attachGraphics(), solid::Error);
}

TEST_F(ViewerTest, GuiAndGraphicsThreadsRunConcurrently) {
    constexpr int modelCount = 5;
    constexpr int iterations = 300;
    makeModels(modelCount);

    std::atomic<int> notifications{0};
    viewer_.setNotifier([&notifications] { ++notifications; });
    viewer_.requestOpen(model(0));

    std::vector<ViewerEvent> events;
    std::atomic<bool> producerDone{false};

    std::jthread graphics{[this, &producerDone] {
        // The engine lives entirely on this thread, like a GL context.
        viewer_.attachEngine(Engine::createHeadless());
        while (!producerDone.load() || viewer_.needsRedraw()) {
            viewer_.renderFrame();
            std::this_thread::yield();
        }
        viewer_.releaseGraphics();
    }};

    std::jthread gui{[this, &events, &producerDone, &notifications] {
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
                viewer_.setNotifier([&notifications] { ++notifications; });
            }
            static_cast<void>(viewer_.sceneModel());
            static_cast<void>(viewer_.navigatorState());
            static_cast<void>(viewer_.hasGraphics());
            auto drained = viewer_.drainEvents();
            events.insert(events.end(), drained.begin(), drained.end());
            // Regularly wait for the graphics thread to take the queue, so that many frames
            // really overlap with the requests instead of everything being coalesced.
            while (step % 5 == 0 && viewer_.needsRedraw()) {
                std::this_thread::yield();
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
            std::this_thread::yield();
        }
        static_cast<void>(seen);
    }};

    gui.join();
    graphics.join();
    observer.join();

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
    EXPECT_GT(notifications.load(), 0);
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
                        viewer.renderFrame();
                        if (frame % 10 == 9) {
                            viewer.releaseGraphics();
                            viewer.attachEngine(Engine::createHeadless());
                        }
                    }
                    viewer.renderFrame();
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
