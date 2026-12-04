// The context a render thread draws in, shared with the one of the toolkit: with EGL on a
// headless display, and with GLX when there is an X server.
#include "gl_test_support.hpp"
#include "internal/gl_context.hpp"
#include "internal/shared_gl_context.hpp"

#include "solid/errors.hpp"

#include <EGL/egl.h>

#include <unistd.h>

namespace {

using solid::GlBackend;
using solid::internal::createSharedEglContext;
using solid::internal::createSharedGlContext;
using solid::internal::createSharedGlxContext;
using solid::internal::GlContextAttributes;
using solid::internal::queryGlContextAttributes;
using solid::internal::SharedGlContext;
using solid::test::backendName;
using solid::test::TestGl;
using solid::test::TestToolkit;
using solid::test::ToolkitOptions;
using solid::test::WorkerThread;

class SharedContext : public testing::TestWithParam<GlBackend> {
protected:
    void SetUp() override {
        std::string reason;
        toolkit_ = solid::test::makeToolkit(GetParam(), {}, reason);
        if (!toolkit_) {
            GTEST_SKIP() << backendName(GetParam()) << " is unavailable: " << reason;
        }
        TestGl(*toolkit_).printRenderer(GetParam());
    }

    std::unique_ptr<SharedGlContext> create(const std::optional<GlContextAttributes>& attributes) {
        return GetParam() == GlBackend::EGL ? createSharedEglContext(attributes)
                                            : createSharedGlxContext(attributes);
    }

    /// The attributes of @p shared, read on another thread with it current.
    static GlContextAttributes attributesOf(SharedGlContext& shared) {
        GlContextAttributes attributes;
        WorkerThread thread;
        thread.run([&] {
            shared.makeCurrent();
            attributes = queryGlContextAttributes(
                [&shared](const char* name) { return shared.procAddress(name); });
            shared.doneCurrent();
        });
        return attributes;
    }

    [[nodiscard]] GlContextAttributes toolkitAttributes() const {
        return queryGlContextAttributes(
            [this](const char* name) { return toolkit_->procAddress(name); });
    }

    std::unique_ptr<TestToolkit> toolkit_;
};

TEST_P(SharedContext, SharesTexturesWithTheToolkitContext) {
    const TestGl gl(*toolkit_);
    const auto shared = createSharedGlContext(GlBackend::Auto);
    ASSERT_EQ(shared->backend(), GetParam());
    GLuint texture = 0;
    WorkerThread thread;
    thread.run([&] {
        shared->makeCurrent();
        gl.api.genTextures(1, &texture);
        gl.api.bindTexture(GL_TEXTURE_2D, texture);
        const solid::test::Rgba color{10, 20, 30, 255};
        gl.api.texImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE,
                          color.data());
        gl.finish();
        shared->doneCurrent();
    });
    GLuint framebuffer = 0;
    gl.api.genFramebuffers(1, &framebuffer);
    gl.api.bindFramebuffer(GL_FRAMEBUFFER, framebuffer);
    gl.api.framebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture, 0);
    solid::test::Rgba read{};
    gl.readPixels(0, 0, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, read.data());
    EXPECT_EQ(read, (solid::test::Rgba{10, 20, 30, 255}));
    EXPECT_EQ(gl.api.getError(), static_cast<GLenum>(GL_NO_ERROR));
    gl.api.deleteFramebuffers(1, &framebuffer);
    gl.api.deleteTextures(1, &texture);
}

TEST_P(SharedContext, MirrorsTheToolkitAttributes) {
    const auto shared = createSharedGlContext(GlBackend::Auto);
    const GlContextAttributes theirs = toolkitAttributes();
    EXPECT_EQ(attributesOf(*shared), theirs);
}

TEST_P(SharedContext, MirrorsDebugAndResetNotification) {
    toolkit_.reset();
    std::string reason;
    toolkit_ =
        solid::test::makeToolkit(GetParam(), {.debug = true, .loseContextOnReset = true}, reason);
    if (!toolkit_) {
        GTEST_SKIP() << "no debug context with reset notification: " << reason;
    }
    const TestGl gl(*toolkit_);
    const GlContextAttributes theirs = toolkitAttributes();
    EXPECT_EQ(gl.api.getError(), static_cast<GLenum>(GL_NO_ERROR)) << "the query left an error";
    ASSERT_TRUE(theirs.debug);
    ASSERT_TRUE(theirs.loseContextOnReset);
    // A strategy that differs from the toolkit's would make the creation itself fail.
    const auto shared = createSharedGlContext(GlBackend::Auto);
    EXPECT_EQ(attributesOf(*shared), theirs);
}

TEST_P(SharedContext, LeavesTheToolkitThreadAsItWas) {
    const TestGl gl(*toolkit_);
    const unsigned int api = solid::test::boundEglApi();
    {
        const auto shared = createSharedGlContext(GlBackend::Auto);
        EXPECT_TRUE(shared->toolkitContext().isCurrent());
        EXPECT_EQ(solid::test::boundEglApi(), api);
        WorkerThread thread;
        thread.run([&] {
            shared->makeCurrent();
            EXPECT_FALSE(shared->toolkitContext().isCurrent());
            shared->doneCurrent();
            shared->doneCurrent(); // not current: nothing to do
        });
    } // destroyed on this thread, where it was never current
    EXPECT_EQ(solid::test::boundEglApi(), api);
    EXPECT_EQ(gl.api.getError(), static_cast<GLenum>(GL_NO_ERROR));
}

TEST_P(SharedContext, CanBeDestroyedWhileCurrentOnTheRenderThread) {
    auto shared = createSharedGlContext(GlBackend::Auto);
    WorkerThread thread;
    thread.run([&] {
        shared->makeCurrent();
        shared.reset();
        EXPECT_FALSE(solid::internal::currentGlContext(GlBackend::Auto).has_value());
    });
    EXPECT_TRUE(toolkit_->makeCurrent());
}

// A GLX context uses a private connection to the X server, kept for the next one.
TEST_P(SharedContext, CreatingAgainDoesNotAccumulateDescriptors) {
    const auto lowestFreeDescriptor = [] {
        const int descriptor = dup(0);
        close(descriptor);
        return descriptor;
    };
    const auto cycle = [] {
        auto shared = createSharedGlContext(GlBackend::Auto);
        WorkerThread thread;
        thread.run([&shared] {
            shared->makeCurrent();
            shared.reset();
        });
    };
    cycle(); // the driver opens what it keeps
    const int before = lowestFreeDescriptor();
    for (int i = 0; i < 10; ++i) {
        cycle();
    }
    EXPECT_LT(lowestFreeDescriptor(), before + 5);
}

TEST_P(SharedContext, ThrowsWithoutACurrentContext) {
    toolkit_->release();
    EXPECT_THROW(static_cast<void>(createSharedGlContext(GlBackend::Auto)), solid::ContextError);
    EXPECT_THROW(static_cast<void>(create(std::nullopt)), solid::ContextError);
}

TEST_P(SharedContext, ThrowsWhenTheOtherBackendIsRequested) {
    const GlBackend other = GetParam() == GlBackend::EGL ? GlBackend::GLX : GlBackend::EGL;
    EXPECT_THROW(static_cast<void>(createSharedGlContext(other)), solid::ContextError);
}

// With GLX, the driver reports this with an X error: untrapped, it would end the process.
TEST_P(SharedContext, ReportsARefusedContextAsAnException) {
    std::string message;
    try {
        static_cast<void>(create(GlContextAttributes{.major = 9, .minor = 9}));
        FAIL() << "an OpenGL 9.9 context was created";
    } catch (const solid::ContextError& error) {
        message = error.what();
    }
    if (GetParam() == GlBackend::GLX) {
        EXPECT_NE(message.find("X error"), std::string::npos) << message;
        EXPECT_EQ(message.find("X error 0)"), std::string::npos) << message;
    }
    EXPECT_NE(create(std::nullopt), nullptr);
}

INSTANTIATE_TEST_SUITE_P(Backends, SharedContext, testing::Values(GlBackend::EGL, GlBackend::GLX),
                         [](const auto& info) { return backendName(info.param); });

TEST(SharedEglContext, RefusesAnOpenGlEsToolkit) {
    std::string reason;
    const auto toolkit = solid::test::makeEglToolkit({.es = true}, reason);
    if (!toolkit) {
        GTEST_SKIP() << "OpenGL ES is unavailable: " << reason;
    }
    try {
        static_cast<void>(createSharedGlContext(GlBackend::Auto));
        FAIL() << "shared with an OpenGL ES context";
    } catch (const solid::ContextError& error) {
        EXPECT_NE(std::string(error.what()).find("OpenGL ES"), std::string::npos) << error.what();
    }
}

// A new thread has the OpenGL ES API bound: the render thread must bind OpenGL itself.
TEST(SharedEglContext, BindsTheOpenGlApiOnTheRenderThread) {
    std::string reason;
    const auto toolkit = solid::test::makeEglToolkit({}, reason);
    if (!toolkit) {
        GTEST_SKIP() << "EGL is unavailable: " << reason;
    }
    const auto shared = createSharedGlContext(GlBackend::EGL);
    WorkerThread thread;
    thread.run([&] {
        solid::test::bindEglEsApi();
        shared->makeCurrent();
        EXPECT_EQ(solid::test::boundEglApi(), static_cast<unsigned int>(EGL_OPENGL_API));
        EXPECT_TRUE(solid::internal::currentGlContext(GlBackend::EGL).has_value());
        shared->doneCurrent();
    });
}

TEST(XErrorTrap, RecordsTheErrorsOfItsDisplay) {
    solid::test::XErrorOutcome outcome;
    if (!solid::test::provokeXErrors(true, outcome)) {
        GTEST_SKIP() << "no X server";
    }
    EXPECT_NE(outcome.asynchronous, 0);
    EXPECT_NE(outcome.withReply, 0);
}

// The control of the test above: the same requests end an unprotected process.
TEST(XErrorTrapDeathTest, UntrappedErrorsEndTheProcess) {
    solid::test::XErrorOutcome outcome;
    if (!solid::test::provokeXErrors(true, outcome)) {
        GTEST_SKIP() << "no X server";
    }
    GTEST_FLAG_SET(death_test_style, "threadsafe");
    EXPECT_EXIT(static_cast<void>(solid::test::provokeXErrors(false, outcome)),
                testing::ExitedWithCode(1), "X Error");
}

} // namespace
