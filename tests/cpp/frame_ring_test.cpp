// The frame ring between a writer on a second thread, in a shared context, and a reader in the
// "toolkit" context, with EGL and with GLX.
#include "gl_test_support.hpp"
#include "internal/frame_ring.hpp"
#include "internal/shared_gl_context.hpp"
#include "test_support.hpp"

#include "solid/errors.hpp"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <thread>
#include <vector>

namespace {

using solid::GlBackend;
using solid::internal::FrameRing;
using solid::internal::GlApi;
using solid::internal::SharedGlContext;
using solid::test::backendName;
using solid::test::Rgba;
using solid::test::TargetFramebuffer;
using solid::test::TestGl;
using solid::test::TestToolkit;
using solid::test::WorkerThread;

constexpr Rgba red{255, 0, 0, 255};
constexpr Rgba green{0, 255, 0, 255};
constexpr Rgba blue{0, 0, 255, 255};
constexpr Rgba magenta{255, 0, 255, 255};

// --- Observation of the GL calls of the ring ---------------------------------------------------

/// What the ring asked of GL, recorded by thunks around the real entry points.
struct Spy {
    GlApi real;
    std::atomic<int> liveFences{0};
    std::atomic<int> createdFences{0};
    std::atomic<int> deletedFramebuffers{0};
    std::atomic<GLuint> readerTexture{0};        ///< Last texture attached for reading.
    std::atomic<GLuint> writerTexture{0};        ///< Last texture attached for drawing.
    std::atomic<GLuint> generatedFramebuffer{0}; ///< Last framebuffer name generated.
    std::atomic<int> readerWaits{0};             ///< glWaitSync calls of the toolkit thread.
    std::atomic<int> writerWaits{0};             ///< glWaitSync calls of the other thread.
    std::thread::id readerThread;
};
Spy spy;
/// Whether the calling thread made a fence that it has not flushed.
thread_local bool unflushedFence = false;

GLsync APIENTRY spyFenceSync(GLenum condition, GLbitfield flags) {
    const GLsync fence = spy.real.fenceSync(condition, flags);
    if (fence != nullptr) {
        ++spy.liveFences;
        ++spy.createdFences;
        unflushedFence = true;
    }
    return fence;
}

void APIENTRY spyDeleteSync(GLsync fence) {
    if (fence != nullptr) {
        --spy.liveFences;
    }
    spy.real.deleteSync(fence);
}

void APIENTRY spyFlush() {
    unflushedFence = false;
    spy.real.flush();
}

void APIENTRY spyWaitSync(GLsync fence, GLbitfield flags, GLuint64 timeout) {
    ++(std::this_thread::get_id() == spy.readerThread ? spy.readerWaits : spy.writerWaits);
    spy.real.waitSync(fence, flags, timeout);
}

void APIENTRY spyFramebufferTexture2D(GLenum target, GLenum attachment, GLenum textarget,
                                      GLuint texture, GLint level) {
    if (texture != 0) {
        (target == GL_READ_FRAMEBUFFER ? spy.readerTexture : spy.writerTexture) = texture;
    }
    spy.real.framebufferTexture2D(target, attachment, textarget, texture, level);
}

void APIENTRY spyGenFramebuffers(GLsizei count, GLuint* names) {
    spy.real.genFramebuffers(count, names);
    spy.generatedFramebuffer = names[0];
}

void APIENTRY spyDeleteFramebuffers(GLsizei count, const GLuint* names) {
    if (names[0] != 0) {
        ++spy.deletedFramebuffers;
    }
    spy.real.deleteFramebuffers(count, names);
}

GlApi spied(const GlApi& real) {
    spy.real = real;
    spy.liveFences = 0;
    spy.createdFences = 0;
    spy.deletedFramebuffers = 0;
    spy.readerTexture = 0;
    spy.writerTexture = 0;
    spy.generatedFramebuffer = 0;
    spy.readerWaits = 0;
    spy.writerWaits = 0;
    spy.readerThread = std::this_thread::get_id();
    unflushedFence = false;
    GlApi gl = real;
    gl.fenceSync = &spyFenceSync;
    gl.deleteSync = &spyDeleteSync;
    gl.flush = &spyFlush;
    gl.waitSync = &spyWaitSync;
    gl.framebufferTexture2D = &spyFramebufferTexture2D;
    gl.genFramebuffers = &spyGenFramebuffers;
    gl.deleteFramebuffers = &spyDeleteFramebuffers;
    return gl;
}

// --- Fixture -----------------------------------------------------------------------------------

/// The test thread is the toolkit thread; `writer_` is the render thread.
class FrameRingTest : public testing::TestWithParam<GlBackend> {
protected:
    void SetUp() override {
        std::string reason;
        toolkit_ = solid::test::makeToolkit(GetParam(), {}, reason);
        if (!toolkit_) {
            GTEST_SKIP() << backendName(GetParam()) << " is unavailable: " << reason;
        }
        gl_ = std::make_unique<TestGl>(*toolkit_);
        gl_->printRenderer(GetParam());
        shared_ = solid::internal::createSharedGlContext(GetParam());
        writer_.run([this] { shared_->makeCurrent(); });
        ring_ = std::make_unique<FrameRing>(spied(gl_->api), shared_->toolkitContext());
        target_ = std::make_unique<TargetFramebuffer>(*gl_, 64, 64);
    }

    void TearDown() override {
        if (!ring_) {
            return;
        }
        ASSERT_TRUE(toolkit_->makeCurrent());
        EXPECT_EQ(gl_->api.getError(), static_cast<GLenum>(GL_NO_ERROR)) << "toolkit context";
        ring_->releaseReader();
        writer_.run([this] {
            EXPECT_EQ(gl_->api.getError(), static_cast<GLenum>(GL_NO_ERROR)) << "writer context";
            ring_->releaseWriter();
            EXPECT_EQ(gl_->api.getError(), static_cast<GLenum>(GL_NO_ERROR)) << "release";
            shared_.reset();
        });
        EXPECT_EQ(spy.liveFences.load(), 0);
        target_.reset();
    }

    /// Draws one frame of a single color on the writer thread and publishes it.
    /// @return What publishFrame() returned.
    bool publish(const Rgba& color, int width = 64, int height = 64) {
        bool first = false;
        writer_.run([&] {
            ring_->beginFrame(width, height);
            gl_->clear(color[0], color[1], color[2], color[3]);
            first = ring_->publishFrame();
        });
        return first;
    }

    solid::internal::FramePresentResult present() {
        target_->bind();
        return ring_->present(target_->width(), target_->height());
    }

    std::unique_ptr<TestToolkit> toolkit_;
    std::unique_ptr<TestGl> gl_;
    std::unique_ptr<SharedGlContext> shared_;
    WorkerThread writer_;
    std::unique_ptr<FrameRing> ring_;
    std::unique_ptr<TargetFramebuffer> target_;
};

// --- Protocol ----------------------------------------------------------------------------------

TEST_P(FrameRingTest, ShowsNothingBeforeTheFirstPublication) {
    target_->fill(255, 0, 255);
    EXPECT_FALSE(present().presented);
    EXPECT_FALSE(ring_->hasUnconsumedFrame());
    writer_.run([this] {
        EXPECT_FALSE(ring_->publishFrame()) << "no frame was begun";
        ring_->beginFrame(64, 64);
        gl_->clear(0, 255, 0);
        gl_->finish();
    });
    EXPECT_FALSE(present().presented);
    EXPECT_FALSE(ring_->hasUnconsumedFrame());
    EXPECT_EQ(target_->pixel(32, 32), magenta);
}

TEST_P(FrameRingTest, PresentsWhatWasPublishedWithOpaqueAlpha) {
    EXPECT_TRUE(publish({12, 34, 56, 0}));
    EXPECT_TRUE(ring_->hasUnconsumedFrame());
    target_->fill(255, 0, 255);
    const auto result = present();
    EXPECT_TRUE(result.presented);
    EXPECT_TRUE(result.tookFrame);
    EXPECT_FALSE(ring_->hasUnconsumedFrame());
    const Rgba expected{12, 34, 56, 255};
    EXPECT_EQ(target_->pixel(0, 0), expected);
    EXPECT_EQ(target_->pixel(63, 63), expected);
}

TEST_P(FrameRingTest, PresentsTheNewestFrameAgainAndAgain) {
    EXPECT_TRUE(publish(red));
    EXPECT_FALSE(publish(green)) << "a frame was already waiting";
    EXPECT_TRUE(present().tookFrame);
    EXPECT_EQ(target_->pixel(5, 5), green);
    for (int i = 0; i < 3; ++i) {
        target_->fill(255, 0, 255);
        const auto again = present();
        EXPECT_TRUE(again.presented);
        EXPECT_FALSE(again.tookFrame);
        EXPECT_EQ(target_->pixel(5, 5), green);
    }
    EXPECT_TRUE(publish(blue)) << "the previous frame was taken";
    EXPECT_TRUE(present().tookFrame);
    EXPECT_EQ(target_->pixel(5, 5), blue);
}

TEST_P(FrameRingTest, TheWriterNeverTouchesTheSlotOfTheReaderNorThePublishedOne) {
    static_cast<void>(publish(red));
    ASSERT_TRUE(present().presented);
    const GLuint held = spy.readerTexture;
    ASSERT_NE(held, 0U);

    // Nothing presents: the writer cycles through the other slots, resizing on the way.
    for (int i = 0; i < 6; ++i) {
        static_cast<void>(publish(green, i % 2 == 0 ? 32 : 64, 64));
        EXPECT_NE(spy.writerTexture.load(), held) << "frame " << i;
    }
    // A frame begun but not published: neither the held nor the published one may change.
    writer_.run([this] {
        ring_->beginFrame(16, 16);
        gl_->clear(0, 0, 255);
        gl_->finish();
    });
    EXPECT_NE(spy.writerTexture.load(), held);

    GLuint framebuffer = 0;
    gl_->api.genFramebuffers(1, &framebuffer);
    gl_->api.bindFramebuffer(GL_FRAMEBUFFER, framebuffer);
    gl_->api.framebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, held, 0);
    Rgba content{};
    gl_->readPixels(5, 5, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, content.data());
    EXPECT_EQ(content, red) << "the held slot was written";
    gl_->api.deleteFramebuffers(1, &framebuffer);

    ASSERT_TRUE(present().tookFrame);
    EXPECT_EQ(target_->pixel(5, 5), green) << "the published slot was written";
}

TEST_P(FrameRingTest, FollowsResizesAndScalesToTheDestination) {
    const auto publishHalves = [this](int width, int height, bool sideBySide, const Rgba& first,
                                      const Rgba& second) {
        writer_.run([&] {
            ring_->beginFrame(width, height);
            gl_->clear(first[0], first[1], first[2]);
            gl_->api.enable(GL_SCISSOR_TEST);
            if (sideBySide) {
                gl_->scissor(width / 2, 0, width / 2, height);
            } else {
                gl_->scissor(0, height / 2, width, height / 2);
            }
            gl_->clear(second[0], second[1], second[2]);
            gl_->api.disable(GL_SCISSOR_TEST);
            static_cast<void>(ring_->publishFrame());
        });
    };
    // Smaller than the destination.
    publishHalves(32, 32, true, red, blue);
    ASSERT_TRUE(present().presented);
    EXPECT_EQ(target_->pixel(2, 60), red);
    EXPECT_EQ(target_->pixel(24, 2), red);
    EXPECT_EQ(target_->pixel(40, 60), blue);
    EXPECT_EQ(target_->pixel(62, 2), blue);
    // Larger, another aspect ratio; goes through the three slots and back.
    for (int i = 0; i < 4; ++i) {
        publishHalves(200 + i, 96, false, green, magenta);
        ASSERT_TRUE(present().presented);
        EXPECT_EQ(target_->pixel(2, 24), green);
        EXPECT_EQ(target_->pixel(62, 24), green);
        EXPECT_EQ(target_->pixel(2, 40), magenta);
        EXPECT_EQ(target_->pixel(62, 62), magenta);
    }
    EXPECT_FALSE(ring_->present(0, 64).presented);
    EXPECT_FALSE(ring_->present(64, -1).presented);
}

TEST_P(FrameRingTest, PresentLeavesTheToolkitStateAsItWas) {
    static_cast<void>(publish({128, 64, 32, 255}));
    // An sRGB destination: with GL_FRAMEBUFFER_SRGB left on, the blit would encode again.
    const TargetFramebuffer srgb(*gl_, 64, 64, GL_SRGB8_ALPHA8);
    const TargetFramebuffer other(*gl_, 4, 4);
    for (const bool enabled : {true, false}) {
        srgb.fill(0, 0, 0);
        gl_->api.bindFramebuffer(GL_READ_FRAMEBUFFER, other.name());
        gl_->api.bindFramebuffer(GL_DRAW_FRAMEBUFFER, srgb.name());
        gl_->scissor(1, 2, 3, 4);
        if (enabled) {
            gl_->api.enable(GL_SCISSOR_TEST);
            gl_->api.enable(GL_FRAMEBUFFER_SRGB);
        } else {
            gl_->api.disable(GL_SCISSOR_TEST);
            gl_->api.disable(GL_FRAMEBUFFER_SRGB);
        }
        ASSERT_TRUE(ring_->present(64, 64).presented);

        EXPECT_EQ(gl_->api.isEnabled(GL_SCISSOR_TEST) == GL_TRUE, enabled);
        EXPECT_EQ(gl_->api.isEnabled(GL_FRAMEBUFFER_SRGB) == GL_TRUE, enabled);
        std::array<GLint, 4> box{};
        gl_->api.getIntegerv(GL_SCISSOR_BOX, box.data());
        EXPECT_EQ(box, (std::array<GLint, 4>{1, 2, 3, 4}));
        GLint read = 0;
        GLint draw = 0;
        gl_->api.getIntegerv(GL_READ_FRAMEBUFFER_BINDING, &read);
        gl_->api.getIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &draw);
        EXPECT_EQ(static_cast<GLuint>(read), other.name());
        EXPECT_EQ(static_cast<GLuint>(draw), srgb.name());

        gl_->api.disable(GL_SCISSOR_TEST);
        gl_->api.disable(GL_FRAMEBUFFER_SRGB);
        // Outside the scissor box, and not encoded.
        EXPECT_EQ(srgb.pixel(40, 40), (Rgba{128, 64, 32, 255}));
    }
}

TEST_P(FrameRingTest, TheWriterLeavesTheRendererStateAsItWas) {
    writer_.run([this] {
        GLuint texture = 0;
        GLuint renderbuffer = 0;
        GLuint buffer = 0;
        gl_->api.genTextures(1, &texture);
        gl_->api.bindTexture(GL_TEXTURE_2D, texture);
        gl_->api.genRenderbuffers(1, &renderbuffer);
        gl_->api.bindRenderbuffer(GL_RENDERBUFFER, renderbuffer);
        // Too small to be read as a frame: it must not be bound while the ring allocates.
        gl_->genBuffers(1, &buffer);
        gl_->api.bindBuffer(GL_PIXEL_UNPACK_BUFFER, buffer);
        gl_->bufferData(GL_PIXEL_UNPACK_BUFFER, 4, nullptr, GL_STATIC_DRAW);

        ring_->bindScratchFramebuffer(48, 48);
        ring_->beginFrame(64, 64);
        gl_->api.enable(GL_SCISSOR_TEST);
        gl_->scissor(0, 0, 1, 1);
        gl_->api.colorMask(GL_TRUE, GL_FALSE, GL_TRUE, GL_FALSE);
        gl_->api.clearColor(0.25F, 0.5F, 0.75F, 0.0F);
        static_cast<void>(ring_->publishFrame());

        EXPECT_EQ(gl_->api.isEnabled(GL_SCISSOR_TEST), GL_TRUE);
        std::array<GLboolean, 4> mask{};
        gl_->api.getBooleanv(GL_COLOR_WRITEMASK, mask.data());
        EXPECT_EQ(mask, (std::array<GLboolean, 4>{GL_TRUE, GL_FALSE, GL_TRUE, GL_FALSE}));
        std::array<GLfloat, 4> color{};
        gl_->api.getFloatv(GL_COLOR_CLEAR_VALUE, color.data());
        EXPECT_EQ(color, (std::array<GLfloat, 4>{0.25F, 0.5F, 0.75F, 0.0F}));
        const auto bound = [this](GLenum binding) {
            GLint name = 0;
            gl_->api.getIntegerv(binding, &name);
            return static_cast<GLuint>(name);
        };
        EXPECT_EQ(bound(GL_TEXTURE_BINDING_2D), texture);
        EXPECT_EQ(bound(GL_RENDERBUFFER_BINDING), renderbuffer);
        EXPECT_EQ(bound(GL_PIXEL_UNPACK_BUFFER_BINDING), buffer);
        // Nothing can draw into the published frame by accident.
        EXPECT_EQ(bound(GL_DRAW_FRAMEBUFFER_BINDING), 0U);

        gl_->api.disable(GL_SCISSOR_TEST);
        gl_->api.colorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
        gl_->api.bindBuffer(GL_PIXEL_UNPACK_BUFFER, 0);
        gl_->deleteBuffers(1, &buffer);
        gl_->api.deleteRenderbuffers(1, &renderbuffer);
        gl_->api.deleteTextures(1, &texture);
    });
}

// f3d draws its progress bar into whatever is bound while it loads a file.
TEST_P(FrameRingTest, DrawingIntoTheScratchFramebufferChangesNoFrame) {
    static_cast<void>(publish(red));
    ASSERT_TRUE(present().presented);
    static_cast<void>(publish(green));
    writer_.run([this] {
        for (const int size : {32, 96, 64}) {
            ring_->bindScratchFramebuffer(size, size);
            std::array<GLint, 4> viewport{};
            gl_->api.getIntegerv(GL_VIEWPORT, viewport.data());
            EXPECT_EQ(viewport, (std::array<GLint, 4>{0, 0, size, size}));
            EXPECT_EQ(gl_->api.checkFramebufferStatus(GL_FRAMEBUFFER),
                      static_cast<GLenum>(GL_FRAMEBUFFER_COMPLETE));
            gl_->clear(0, 0, 255);
        }
        gl_->finish();
    });
    ASSERT_TRUE(present().tookFrame);
    EXPECT_EQ(target_->pixel(32, 32), green);
}

TEST_P(FrameRingTest, RefusesImpossibleSizesAndStaysUsable) {
    writer_.run([this] {
        EXPECT_THROW(ring_->beginFrame(0, 4), solid::Error);
        EXPECT_THROW(ring_->bindScratchFramebuffer(4, -1), solid::Error);
        EXPECT_THROW(ring_->beginFrame(1 << 20, 1 << 20), solid::ContextError);
        EXPECT_THROW(ring_->bindScratchFramebuffer(1 << 20, 1 << 20), solid::ContextError);
        EXPECT_FALSE(ring_->publishFrame()) << "no frame was begun";
        EXPECT_EQ(gl_->api.getError(), static_cast<GLenum>(GL_NO_ERROR));
    });
    static_cast<void>(publish(red));
    ASSERT_TRUE(present().presented);
    EXPECT_EQ(target_->pixel(32, 32), red);
}

TEST_P(FrameRingTest, DeletesEveryFenceItMakes) {
    int highest = 0;
    for (int i = 0; i < 60; ++i) {
        static_cast<void>(publish(red));
        if (i % 3 == 0) {
            static_cast<void>(publish(green)); // replaces a frame never presented
        }
        if (i % 4 != 0) {
            ASSERT_TRUE(present().presented);
            static_cast<void>(present());
        }
        highest = std::max(highest, spy.liveFences.load());
    }
    EXPECT_GT(spy.createdFences.load(), 60);
    // At most the ready fence of the published frame and the consumed fences of two slots.
    EXPECT_LE(highest, 3);
    // TearDown() checks that none is left.
}

// The drivers tested here run the two contexts in order anyway, so pixels cannot show a missing
// wait or flush: this checks the calls themselves.
TEST_P(FrameRingTest, EveryHandoffIsOrderedByAFlushedFence) {
    constexpr int frames = 12;
    for (int i = 0; i < frames; ++i) {
        static_cast<void>(publish(red));
        writer_.run([] { EXPECT_FALSE(unflushedFence) << "ready fence"; });
        ASSERT_TRUE(present().tookFrame);
        EXPECT_FALSE(unflushedFence) << "consumed fence";
        static_cast<void>(present());
        // One wait for each frame taken, none when it is presented again.
        EXPECT_EQ(spy.readerWaits.load(), i + 1);
    }
    // From the third frame on, the writer reuses a slot that the reader gave back.
    EXPECT_EQ(spy.writerWaits.load(), frames - 2);
}

// --- Release -----------------------------------------------------------------------------------

TEST_P(FrameRingTest, ReleaseWithTheToolkitContextDeletesItsFramebuffer) {
    static_cast<void>(publish(red));
    ASSERT_TRUE(present().presented);
    const GLuint readFramebuffer = spy.generatedFramebuffer;
    ASSERT_EQ(gl_->isFramebuffer(readFramebuffer), GL_TRUE);
    const int deleted = spy.deletedFramebuffers;
    ring_->releaseReader();
    EXPECT_EQ(spy.deletedFramebuffers.load(), deleted + 1);
    EXPECT_EQ(gl_->isFramebuffer(readFramebuffer), GL_FALSE);
    ring_->releaseReader(); // twice, as GTK does
    EXPECT_EQ(spy.deletedFramebuffers.load(), deleted + 1);
    EXPECT_FALSE(present().presented);
}

TEST_P(FrameRingTest, ReleaseWithoutAContextLeaksInsteadOfDeleting) {
    static_cast<void>(publish(red));
    ASSERT_TRUE(present().presented);
    const GLuint readFramebuffer = spy.generatedFramebuffer;
    const int deleted = spy.deletedFramebuffers;
    toolkit_->release();
    testing::internal::CaptureStderr();
    ring_->releaseReader();
    const std::string log = testing::internal::GetCapturedStderr();
    EXPECT_NE(log.find("leaking"), std::string::npos) << log;
    ASSERT_TRUE(toolkit_->makeCurrent());
    EXPECT_EQ(spy.deletedFramebuffers.load(), deleted);
    EXPECT_EQ(gl_->isFramebuffer(readFramebuffer), GL_TRUE);
}

TEST_P(FrameRingTest, AnotherContextNeitherPresentsNorDeletes) {
    static_cast<void>(publish(red));
    ASSERT_TRUE(present().presented);
    const GLuint readFramebuffer = spy.generatedFramebuffer;
    static_cast<void>(publish(green));
    const int deleted = spy.deletedFramebuffers;
    {
        std::string reason;
        const auto other = solid::test::makeToolkit(GetParam(), {}, reason); // current
        ASSERT_NE(other, nullptr) << reason;
        EXPECT_FALSE(ring_->present(64, 64).presented);
        EXPECT_TRUE(ring_->hasUnconsumedFrame()) << "the frame was taken";
    }
    ASSERT_TRUE(toolkit_->makeCurrent());
    ASSERT_TRUE(present().tookFrame);
    {
        std::string reason;
        const auto other = solid::test::makeToolkit(GetParam(), {}, reason);
        ASSERT_NE(other, nullptr) << reason;
        testing::internal::CaptureStderr();
        ring_->releaseReader();
        EXPECT_NE(testing::internal::GetCapturedStderr().find("leaking"), std::string::npos);
    }
    ASSERT_TRUE(toolkit_->makeCurrent());
    EXPECT_EQ(spy.deletedFramebuffers.load(), deleted);
    EXPECT_EQ(gl_->isFramebuffer(readFramebuffer), GL_TRUE);
}

TEST_P(FrameRingTest, ShowsNothingOnceTheWriterReleased) {
    static_cast<void>(publish(red));
    ASSERT_TRUE(present().presented);
    static_cast<void>(publish(green));
    writer_.run([this] {
        ring_->releaseWriter();
        ring_->releaseWriter();
        EXPECT_THROW(ring_->beginFrame(64, 64), solid::Error);
    });
    target_->fill(255, 0, 255);
    EXPECT_FALSE(present().presented);
    EXPECT_FALSE(ring_->hasUnconsumedFrame());
    EXPECT_EQ(target_->pixel(32, 32), magenta);
}

// A driver may run the commands of a context later than they are made (Mesa's glthread): the
// writer must not delete a texture that a present() of the reader has yet to attach.
TEST_P(FrameRingTest, TheWriterCanReleaseRightAfterAPresent) {
    static_cast<void>(publish(red));
    ASSERT_TRUE(present().presented);
    // Finished by the writer, so that its deletions have happened. Nothing here may do the same
    // for the reader between its present() and this.
    writer_.run([this] {
        ring_->releaseWriter();
        gl_->finish();
    });
    EXPECT_EQ(gl_->api.getError(), static_cast<GLenum>(GL_NO_ERROR));
    EXPECT_EQ(target_->pixel(32, 32), red);
    // The texture that was shown is left to the reader, which deletes it.
    const GLuint shown = spy.readerTexture;
    EXPECT_EQ(gl_->isTexture(shown), GL_TRUE);
    ring_->releaseReader();
    EXPECT_EQ(gl_->isTexture(shown), GL_FALSE);
}

TEST_P(FrameRingTest, AReaderReleasedFirstLeavesEveryTextureToTheWriter) {
    static_cast<void>(publish(red));
    ASSERT_TRUE(present().presented);
    const GLuint shown = spy.readerTexture;
    ring_->releaseReader();
    writer_.run([this] {
        ring_->releaseWriter();
        gl_->finish();
    });
    EXPECT_EQ(gl_->api.getError(), static_cast<GLenum>(GL_NO_ERROR));
    EXPECT_EQ(gl_->isTexture(shown), GL_FALSE);
}

// --- Two threads at once -----------------------------------------------------------------------

/// The color that identifies frame @p id.
Rgba colorOf(int id) {
    return {static_cast<std::uint8_t>(id % 256), static_cast<std::uint8_t>(id / 256), 100, 255};
}

/// The writer's pause between two frames. An instrumented reader is so much slower that it needs
/// a longer one to get enough turns before the writer is done.
constexpr std::chrono::microseconds writerPause{solid::test::sanitized ? 5000 : 200};

// Mainly for ThreadSanitizer; the pixels catch a frame shown while it is drawn, or out of order.
TEST_P(FrameRingTest, StaysCoherentWhileBothThreadsRun) {
    constexpr int frames = 400;
    std::atomic<bool> finished{false};
    auto writing = writer_.post([this, &finished] {
        for (int id = 1; id <= frames; ++id) {
            const int size = 16 + 16 * ((id / 25) % 4);
            ring_->beginFrame(size, size);
            const Rgba color = colorOf(id);
            gl_->clear(color[0], color[1], color[2]);
            static_cast<void>(ring_->publishFrame());
            std::this_thread::sleep_for(writerPause);
        }
        finished = true;
    });
    int newest = 0;
    int taken = 0;
    const auto check = [this, &newest, &taken] {
        const auto result = present();
        if (!result.presented) {
            return;
        }
        taken += result.tookFrame ? 1 : 0;
        ASSERT_TRUE(target_->uniform()) << "after frame " << newest;
        const Rgba pixel = target_->pixel(0, 0);
        const int id = pixel[0] + 256 * pixel[1];
        ASSERT_EQ(pixel, colorOf(id));
        ASSERT_GE(id, newest) << "an older frame came back";
        newest = id;
    };
    while (!finished && !HasFatalFailure()) {
        check();
    }
    writing.get();
    check();
    EXPECT_EQ(newest, frames);
    EXPECT_GE(taken, 5) << "the two threads did not interleave";
}

TEST_P(FrameRingTest, TheWriterCanReleaseWhileTheReaderPresents) {
    static_cast<void>(publish(red));
    ASSERT_TRUE(present().presented);
    std::atomic<bool> released{false};
    auto releasing = writer_.post([this, &released] {
        for (int i = 0; i < 50; ++i) {
            ring_->beginFrame(64, 64);
            gl_->clear(255, 0, 0);
            static_cast<void>(ring_->publishFrame());
        }
        ring_->releaseWriter();
        released = true;
    });
    while (!released) {
        if (present().presented) {
            ASSERT_EQ(target_->pixel(32, 32), red);
        }
    }
    releasing.get();
    EXPECT_FALSE(present().presented);
}

INSTANTIATE_TEST_SUITE_P(Backends, FrameRingTest, testing::Values(GlBackend::EGL, GlBackend::GLX),
                         [](const auto& info) { return backendName(info.param); });

} // namespace
