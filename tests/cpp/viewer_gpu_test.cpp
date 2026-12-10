// A Viewer drawing for a toolkit context: its render thread, the frames it hands over and the
// teardown, with a surfaceless EGL context or a GLX pbuffer playing the toolkit. The toolkit
// thread is the test thread. Skipped when the backend is unavailable.
#include "gl_test_support.hpp"
#include "viewer_test_support.hpp"

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <memory>
#include <print>
#include <string>
#include <string_view>
#include <vector>

namespace {

using solid::GlBackend;
using solid::GraphicsFailed;
using solid::ModelLoaded;
using solid::Viewer;
using solid::test::backendName;
using solid::test::dataFile;
using solid::test::eventually;
using solid::test::NotifierProbe;
using solid::test::only;
using solid::test::pumpUntilSettled;
using solid::test::RenderThreadsJoined;
using solid::test::Rgba;
using solid::test::settleTimeout;
using solid::test::TargetFramebuffer;
using solid::test::TempDir;
using solid::test::TestGl;
using solid::test::TestToolkit;
using solid::test::timed;
using solid::test::unexpectedFailures;
using std::chrono::milliseconds;

constexpr int size = 128;

const Rgba red{255, 0, 0, 255};
const Rgba green{0, 255, 0, 255};
const Rgba blue{0, 0, 255, 255};

void setBackground(Viewer& viewer, const Rgba& color) {
    viewer.requestSetOption("render.background.color",
                            solid::OptionValue{std::vector<double>{
                                color[0] / 255.0, color[1] / 255.0, color[2] / 255.0}});
}

class ViewerGpuTest : public testing::TestWithParam<GlBackend> {
protected:
    void SetUp() override {
        std::string reason;
        toolkit_ = solid::test::makeToolkit(GetParam(), {}, reason);
        if (!toolkit_) {
            GTEST_SKIP() << backendName(GetParam()) << " is unavailable: " << reason;
        }
        gl_ = std::make_unique<TestGl>(*toolkit_);
        gl_->printRenderer(GetParam());
        renderer_ = reinterpret_cast<const char*>(gl_->getString(GL_RENDERER));
        joined_ = std::make_unique<RenderThreadsJoined>();
        target_ = std::make_unique<TargetFramebuffer>(*gl_, size, size);
        viewer_ = std::make_unique<Viewer>();
        probe_.install(*viewer_);
    }

    void TearDown() override {
        probe_.open();
        viewer_.reset();
        target_.reset();
        joined_.reset(); // the render threads end before their toolkit context goes
        gl_.reset();
        toolkit_.reset();
    }

    /// Attaches to the toolkit with a red background and waits for the first frame to be shown.
    void attach() {
        viewer_->requestResize(size, size);
        viewer_->requestSetOption("render.effect.tone_mapping", solid::OptionValue{false});
        setBackground(*viewer_, red);
        viewer_->attachGraphics(GetParam());
        settle();
    }

    void settle() {
        target_->bind();
        ASSERT_TRUE(pumpUntilSettled(*viewer_))
            << viewer_->graphicsError().value_or("timeout or no graphics");
    }

    /// presentFrame() into the target.
    bool present() {
        target_->bind();
        return viewer_->presentFrame();
    }

    [[nodiscard]] std::vector<Rgba> pixels() const {
        target_->bind();
        std::vector<Rgba> result(static_cast<std::size_t>(size) * size);
        gl_->readPixels(0, 0, size, size, GL_RGBA, GL_UNSIGNED_BYTE, result.data());
        return result;
    }

    [[nodiscard]] Rgba corner() const {
        return target_->pixel(1, 1);
    }

    /// Whether the picture is more than its background.
    [[nodiscard]] bool showsAModel() const {
        return !target_->uniform();
    }

    /// The largest delay that a call of the toolkit thread may take during a load. The NVIDIA
    /// driver holds a lock while VTK uploads a large model, once per load.
    [[nodiscard]] int toleratedSlowCalls() const {
        return renderer_.find("NVIDIA") != std::string::npos ? 1 : 0;
    }

    // NOLINTBEGIN(cppcoreguidelines-non-private-member-variables-in-classes): GoogleTest fixture
    std::unique_ptr<TestToolkit> toolkit_;
    std::unique_ptr<TestGl> gl_;
    std::string renderer_;
    std::unique_ptr<RenderThreadsJoined> joined_;
    std::unique_ptr<TargetFramebuffer> target_;
    NotifierProbe probe_;
    std::unique_ptr<Viewer> viewer_;
    TempDir directory_;
    // NOLINTEND(cppcoreguidelines-non-private-member-variables-in-classes)
};

TEST_P(ViewerGpuTest, PresentsTheNewestFrameAgainAndAgain) {
    EXPECT_FALSE(present()) << "no graphics";
    attach();
    EXPECT_TRUE(viewer_->hasGraphics());
    EXPECT_FALSE(viewer_->needsRedraw()) << "settling presented the frame";
    EXPECT_EQ(unexpectedFailures(viewer_->drainEvents()), "");

    target_->fill(0, 0, 255);
    EXPECT_TRUE(present());
    EXPECT_EQ(corner(), red);
    target_->fill(0, 0, 255);
    EXPECT_TRUE(present());
    EXPECT_EQ(corner(), red);

    viewer_->requestOpen(dataFile("asym.obj"));
    settle();
    EXPECT_EQ(only<ModelLoaded>(viewer_->drainEvents()).size(), 1U);
    EXPECT_TRUE(present());
    EXPECT_TRUE(showsAModel());

    toolkit_->release();
    EXPECT_FALSE(viewer_->presentFrame()) << "the toolkit context is not current";
    ASSERT_TRUE(toolkit_->makeCurrent());
    EXPECT_TRUE(present());
}

TEST_P(ViewerGpuTest, NothingIsPresentedBeforeTheFirstFrame) {
    // No size yet: there is nothing to draw.
    viewer_->attachGraphics(GetParam());
    settle();
    target_->fill(0, 0, 255);
    EXPECT_FALSE(present());
    EXPECT_FALSE(viewer_->needsRedraw());
    EXPECT_EQ(corner(), blue) << "the framebuffer is untouched";

    setBackground(*viewer_, green);
    viewer_->requestResize(size, size);
    settle();
    EXPECT_TRUE(present());
    EXPECT_EQ(corner(), green);
}

TEST_P(ViewerGpuTest, TheNotifierWakesAnIdleToolkit) {
    attach();
    static_cast<void>(viewer_->drainEvents());
    const int calls = probe_.foreignCalls();
    // An option makes no event: only the new frame can wake the toolkit, which does nothing
    // here but wait for the notifier.
    setBackground(*viewer_, green);
    ASSERT_TRUE(probe_.waitForForeignCall(calls, std::chrono::seconds{20}));
    EXPECT_TRUE(viewer_->needsRedraw());
    EXPECT_TRUE(viewer_->drainEvents().empty());
    EXPECT_TRUE(present());
    EXPECT_EQ(corner(), green);
    EXPECT_FALSE(viewer_->needsRedraw());
}

TEST_P(ViewerGpuTest, OneFrameAtMostWaitsWhenNothingPresents) {
    attach();
    static_cast<void>(viewer_->drainEvents());
    setBackground(*viewer_, green);
    ASSERT_TRUE(viewer_->waitUntilIdle(settleTimeout));
    EXPECT_TRUE(viewer_->needsRedraw());
    const int calls = probe_.foreignCalls();

    // Requests are applied although no frame can be drawn for them.
    setBackground(*viewer_, blue);
    ASSERT_TRUE(viewer_->waitUntilIdle(settleTimeout));
    const auto stored = viewer_->sceneModel().options.at("render.background.color");
    EXPECT_EQ(std::get<std::vector<double>>(stored), (std::vector<double>{0.0, 0.0, 1.0}));
    EXPECT_EQ(probe_.foreignCalls(), calls) << "no further frame to announce";

    EXPECT_TRUE(present());
    EXPECT_EQ(corner(), green) << "the waiting frame was not replaced";
    // Taking it lets the owed frame be drawn.
    ASSERT_TRUE(viewer_->waitUntilIdle(settleTimeout));
    EXPECT_TRUE(viewer_->needsRedraw());
    EXPECT_TRUE(present());
    EXPECT_EQ(corner(), blue);

    // The frame after a load replaces a waiting one, so that its events need no present.
    setBackground(*viewer_, red);
    ASSERT_TRUE(viewer_->waitUntilIdle(settleTimeout));
    viewer_->requestOpen(dataFile("asym.obj"));
    ASSERT_TRUE(viewer_->waitUntilIdle(settleTimeout));
    EXPECT_EQ(only<ModelLoaded>(viewer_->drainEvents()).size(), 1U);
    EXPECT_TRUE(present());
    EXPECT_TRUE(showsAModel());
}

TEST_P(ViewerGpuTest, AFrameOfAnotherSizeIsScaled) {
    attach();
    probe_.close(1); // past LoadStarted
    viewer_->requestOpen(dataFile("cube.obj"));
    ASSERT_TRUE(probe_.waitUntilHeld()); // the thread draws nothing from here on
    EXPECT_TRUE(present());
    const Rgba background = corner();
    const Rgba center = target_->pixel(size / 2, size / 2);
    ASSERT_NE(center, background);

    viewer_->requestResize(size / 2, size / 2);
    target_->fill(0, 0, 255);
    EXPECT_TRUE(present());
    EXPECT_EQ(target_->pixel(size / 4, size / 4), center) << "the whole frame, scaled down";
    EXPECT_EQ(target_->pixel(size - 2, size - 2), blue);
    probe_.open();
    settle();
}

TEST_P(ViewerGpuTest, SnapshotsAreRenderedOnTheRenderThread) {
    attach();
    setBackground(*viewer_, green);
    auto opaque = viewer_->requestSnapshot();
    auto transparent = viewer_->requestSnapshot(true);
    settle();
    ASSERT_EQ(opaque.wait_for(settleTimeout), std::future_status::ready);
    ASSERT_EQ(transparent.wait_for(settleTimeout), std::future_status::ready);
    const solid::Image image = opaque.get();
    ASSERT_EQ(image.width, size);
    ASSERT_EQ(image.height, size);
    EXPECT_EQ(image.pixels[0], 0);
    EXPECT_EQ(image.pixels[1], 255) << "made after the requests that preceded it";
    EXPECT_EQ(image.pixels[3], 255);
    EXPECT_EQ(transparent.get().pixels[3], 0);
    EXPECT_TRUE(present());
    EXPECT_EQ(corner(), green);
}

TEST_P(ViewerGpuTest, TheOldFrameStaysAndTheToolkitStaysResponsiveDuringALoad) {
    const auto large = directory_.path() / "large.obj";
    solid::test::writeLargeModel(large, 600);
    attach();
    viewer_->requestOpen(dataFile("asym.obj"));
    settle();
    static_cast<void>(viewer_->drainEvents());
    ASSERT_TRUE(present());
    ASSERT_TRUE(showsAModel());
    const std::vector<Rgba> before = pixels();

    viewer_->requestOpen(large);
    std::vector<std::vector<Rgba>> others; // pictures seen that are not the old one
    int unchanged = 0;
    int slow = 0;
    milliseconds slowest{0};
    const auto note = [&](milliseconds duration) {
        slowest = std::max(slowest, duration);
        slow += duration >= milliseconds{50} ? 1 : 0;
    };
    int step = 0;
    while (!viewer_->waitUntilIdle(milliseconds{4})) {
        note(timed([&] { EXPECT_TRUE(present()); }));
        note(timed([&] { viewer_->requestResize(size, size); }));
        note(timed([&] { viewer_->scroll(0.0); }));
        note(timed([&] { static_cast<void>(viewer_->drainEvents().size()); }));
        note(timed([&] { static_cast<void>(viewer_->needsRedraw()); }));
        const std::vector<Rgba> now = pixels();
        if (now == before) {
            ++unchanged;
        } else if (others.empty() || others.back() != now) {
            others.push_back(now);
        }
        ASSERT_LT(++step, 100000);
        // Each scroll is a render command of its own: on a slow (sanitized, software rendered)
        // build, queuing them after the load keeps the viewer from ever being seen idle. Not
        // waiting for ModelLoaded, so that a failed load ends the loop too.
        if (!viewer_->isLoading()) {
            break;
        }
    }
    settle();
    ASSERT_TRUE(present());
    const std::vector<Rgba> after = pixels();
    EXPECT_NE(after, before);
    for (const std::vector<Rgba>& other : others) {
        EXPECT_TRUE(other == after) << "neither the old model nor the new one was shown";
    }
    std::println("[ TIMING ] {}: {} unchanged pictures during the load, slowest call {} ms, {} "
                 "of 50 ms or more",
                 backendName(GetParam()), unchanged, slowest.count(), slow);
    EXPECT_GT(unchanged, 20) << "the load was too short to tell";
    if (!solid::test::sanitized) {
        EXPECT_LE(slow, toleratedSlowCalls()) << slowest.count() << " ms";
        EXPECT_LT(slowest, milliseconds{500});
    }
}

TEST_P(ViewerGpuTest, AScratchFramebufferThatCannotBeMadeIsAnOperationFailure) {
    attach();
    viewer_->requestOpen(dataFile("asym.obj"));
    settle();
    target_->bind();
    viewer_->releaseGraphics();
    settle();
    static_cast<void>(viewer_->drainEvents());

    GLint limit = 0;
    gl_->api.getIntegerv(GL_MAX_RENDERBUFFER_SIZE, &limit);
    ASSERT_GT(limit, 0);
    viewer_->requestResize(limit + 1, 1); // known to the thread when it starts
    target_->bind();
    viewer_->attachGraphics(GetParam());
    settle();
    const auto events = viewer_->drainEvents();
    EXPECT_FALSE(only<solid::OperationFailed>(events).empty());
    EXPECT_TRUE(only<GraphicsFailed>(events).empty());
    EXPECT_FALSE(viewer_->graphicsError());
    EXPECT_TRUE(viewer_->hasGraphics());
    EXPECT_EQ(only<ModelLoaded>(events).size(), 1U) << "the model is restored all the same";
    EXPECT_EQ(viewer_->sceneModel().modelPath, dataFile("asym.obj"));

    viewer_->requestResize(size, size);
    settle();
    EXPECT_TRUE(present());
    EXPECT_TRUE(showsAModel());
}

TEST_P(ViewerGpuTest, AReleaseDuringALoadDoesNotWait) {
    const auto large = directory_.path() / "large.obj";
    solid::test::writeLargeModel(large, 600);
    attach();
    static_cast<void>(viewer_->drainEvents());
    viewer_->requestOpen(large);
    std::this_thread::sleep_for(milliseconds{100});
    ASSERT_FALSE(viewer_->waitUntilIdle(milliseconds{0}));

    target_->bind();
    const milliseconds release = timed([&] { viewer_->releaseGraphics(); });
    viewer_->releaseGraphics(); // GTK releases twice
    EXPECT_LT(release, milliseconds{50});
    EXPECT_TRUE(viewer_->releaseRequested());
    EXPECT_TRUE(viewer_->hasGraphics());
    EXPECT_FALSE(viewer_->needsRedraw());
    EXPECT_FALSE(present());
    settle();
    EXPECT_FALSE(viewer_->hasGraphics());
    EXPECT_EQ(viewer_->sceneModel().modelPath, large);
    const auto events = viewer_->drainEvents();
    EXPECT_EQ(only<ModelLoaded>(events).size(), 1U);
    EXPECT_EQ(unexpectedFailures(events), "");
    EXPECT_EQ(gl_->api.getError(), static_cast<GLenum>(GL_NO_ERROR));
}

TEST_P(ViewerGpuTest, AReAttachDuringADetachRestoresTheScene) {
    attach();
    probe_.close(1); // past LoadStarted
    viewer_->requestOpen(dataFile("asym.obj"));
    ASSERT_TRUE(probe_.waitUntilHeld()); // the old thread cannot finish
    viewer_->releaseGraphics();
    viewer_->attachGraphics(GetParam());
    EXPECT_TRUE(viewer_->hasGraphics());
    EXPECT_FALSE(viewer_->releaseRequested());
    std::this_thread::sleep_for(milliseconds{100});
    EXPECT_FALSE(present()) << "the new thread waits for the old one";
    static_cast<void>(viewer_->drainEvents());
    probe_.open();
    settle();
    const auto events = viewer_->drainEvents();
    EXPECT_EQ(only<ModelLoaded>(events).size(), 1U);
    EXPECT_EQ(unexpectedFailures(events), "");
    EXPECT_TRUE(present());
    EXPECT_TRUE(showsAModel());
}

TEST_P(ViewerGpuTest, ARestoredModelHasItsFrameBeforeTheNextLoadIsAnnounced) {
    attach();
    viewer_->requestOpen(dataFile("asym.obj"));
    settle();
    target_->bind();
    ASSERT_TRUE(solid::test::releaseAndWait(*viewer_, probe_));
    static_cast<void>(viewer_->drainEvents());
    viewer_->requestOpen(dataFile("cube.obj"));

    // The restore and the queued open are one batch.
    probe_.close(1); // held in LoadStarted of the queued open
    target_->bind();
    viewer_->attachGraphics(GetParam());
    ASSERT_TRUE(probe_.waitUntilHeld());
    EXPECT_EQ(only<ModelLoaded>(viewer_->drainEvents()).size(), 1U) << "the restored model";
    EXPECT_TRUE(viewer_->needsRedraw());
    EXPECT_TRUE(present());
    EXPECT_TRUE(showsAModel());
    probe_.open();
    settle();
    EXPECT_EQ(only<ModelLoaded>(viewer_->drainEvents()).size(), 1U);
}

TEST_P(ViewerGpuTest, DestroyingTheViewerDuringALoadDoesNotWait) {
    const auto large = directory_.path() / "large.obj";
    solid::test::writeLargeModel(large, 600);
    attach();
    viewer_->requestOpen(large);
    std::this_thread::sleep_for(milliseconds{100});
    ASSERT_FALSE(viewer_->waitUntilIdle(milliseconds{0}));
    target_->bind();
    const milliseconds destruction = timed([&] { viewer_.reset(); });
    const milliseconds join = timed([] { solid::Runtime::joinRenderThreads(); });
    std::println("[ TIMING ] {}: ~Viewer {} ms, join {} ms", backendName(GetParam()),
                 destruction.count(), join.count());
    EXPECT_LT(destruction, milliseconds{50});
    EXPECT_GT(join, milliseconds{100}) << "the load was still running";
    EXPECT_EQ(gl_->api.getError(), static_cast<GLenum>(GL_NO_ERROR));
}

TEST_P(ViewerGpuTest, JoiningTheRenderThreadsEndsAttachedViewers) {
    attach();
    viewer_->requestOpen(dataFile("asym.obj"));
    settle();
    ASSERT_TRUE(present());
    static_cast<void>(viewer_->drainEvents());

    solid::Runtime::joinRenderThreads();
    EXPECT_FALSE(viewer_->hasGraphics());
    EXPECT_FALSE(viewer_->needsRedraw());
    EXPECT_FALSE(present());
    EXPECT_EQ(viewer_->sceneModel().modelPath, dataFile("asym.obj"));
    target_->bind();
    viewer_->releaseGraphics();

    viewer_->attachGraphics(GetParam());
    EXPECT_FALSE(viewer_->hasGraphics());
    EXPECT_EQ(only<GraphicsFailed>(viewer_->drainEvents()).size(), 1U);
    EXPECT_EQ(gl_->api.getError(), static_cast<GLenum>(GL_NO_ERROR));
}

TEST_P(ViewerGpuTest, AViewerDestroyedWhileAttachedLetsItsThreadCleanUp) {
    attach();
    ASSERT_TRUE(present());
    target_->bind();
    viewer_.reset(); // without releaseGraphics(), with the context current
    solid::Runtime::joinRenderThreads();
    EXPECT_EQ(gl_->api.getError(), static_cast<GLenum>(GL_NO_ERROR));
}

TEST_P(ViewerGpuTest, SeveralViewersShareTheToolkit) {
    attach();
    Viewer second;
    second.requestResize(size, size);
    second.requestSetOption("render.effect.tone_mapping", solid::OptionValue{false});
    setBackground(second, blue);
    second.attachGraphics(GetParam());
    target_->bind();
    ASSERT_TRUE(pumpUntilSettled(second));
    for (int round = 0; round < 20; ++round) {
        setBackground(*viewer_, round % 2 == 0 ? green : red);
        second.scroll(0.1);
        settle();
        target_->bind();
        ASSERT_TRUE(pumpUntilSettled(second));
        EXPECT_TRUE(present());
        EXPECT_EQ(corner(), round % 2 == 0 ? green : red);
        target_->bind();
        EXPECT_TRUE(second.presentFrame());
        EXPECT_EQ(corner(), blue);
    }
    target_->bind();
    second.releaseGraphics();
}

INSTANTIATE_TEST_SUITE_P(Backends, ViewerGpuTest, testing::Values(GlBackend::EGL, GlBackend::GLX),
                         [](const auto& info) { return backendName(info.param); });

} // namespace
