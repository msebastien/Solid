// The path used by the frontends: an engine drawing into the framebuffer of an OpenGL
// context owned by somebody else. A surfaceless EGL context plays the toolkit.
#include "viewer_test_support.hpp"

#include "solid/viewer.hpp"

#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GL/glcorearb.h>
#include <array>
#include <cstdint>
#include <memory>

#if defined(__has_feature)
#if __has_feature(address_sanitizer)
#include <sanitizer/lsan_interface.h>
#define SOLID_HAS_LSAN 1
#endif
#endif

namespace {

constexpr int size = 64;

template <typename Function> Function glFunction(const char* name) {
    return reinterpret_cast<Function>(eglGetProcAddress(name));
}

class ToolkitContext {
public:
    ToolkitContext() {
        display_ =
            eglGetPlatformDisplay(EGL_PLATFORM_SURFACELESS_MESA, EGL_DEFAULT_DISPLAY, nullptr);
        if (display_ == EGL_NO_DISPLAY || eglInitialize(display_, nullptr, nullptr) != EGL_TRUE ||
            eglBindAPI(EGL_OPENGL_API) != EGL_TRUE) {
            return;
        }
        const std::array<EGLint, 7> attributes{EGL_CONTEXT_MAJOR_VERSION,
                                               3,
                                               EGL_CONTEXT_MINOR_VERSION,
                                               3,
                                               EGL_CONTEXT_OPENGL_PROFILE_MASK,
                                               EGL_CONTEXT_OPENGL_CORE_PROFILE_BIT,
                                               EGL_NONE};
        context_ = eglCreateContext(display_, EGL_NO_CONFIG_KHR, EGL_NO_CONTEXT, attributes.data());
        if (context_ == EGL_NO_CONTEXT || !makeCurrent()) {
            return;
        }
        createFramebuffer();
    }

    ~ToolkitContext() {
        if (context_ != EGL_NO_CONTEXT) {
            release();
            eglDestroyContext(display_, context_);
        }
    }

    ToolkitContext(const ToolkitContext&) = delete;
    ToolkitContext& operator=(const ToolkitContext&) = delete;
    ToolkitContext(ToolkitContext&&) = delete;
    ToolkitContext& operator=(ToolkitContext&&) = delete;

    [[nodiscard]] bool valid() const {
        return framebuffer_ != 0;
    }

    bool makeCurrent() {
        return eglMakeCurrent(display_, EGL_NO_SURFACE, EGL_NO_SURFACE, context_) == EGL_TRUE;
    }

    void release() {
        eglMakeCurrent(display_, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
    }

    void bindFramebuffer() const {
        glFunction<PFNGLBINDFRAMEBUFFERPROC>("glBindFramebuffer")(GL_FRAMEBUFFER, framebuffer_);
    }

    [[nodiscard]] std::array<int, 3> cornerPixel() const {
        bindFramebuffer();
        std::array<std::uint8_t, 4> rgba{};
        glFunction<PFNGLREADPIXELSPROC>("glReadPixels")(1, 1, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE,
                                                        rgba.data());
        return {rgba[0], rgba[1], rgba[2]};
    }

private:
    void createFramebuffer() {
        std::array<GLuint, 2> buffers{};
        glFunction<PFNGLGENRENDERBUFFERSPROC>("glGenRenderbuffers")(2, buffers.data());
        const auto bind = glFunction<PFNGLBINDRENDERBUFFERPROC>("glBindRenderbuffer");
        const auto storage = glFunction<PFNGLRENDERBUFFERSTORAGEPROC>("glRenderbufferStorage");
        bind(GL_RENDERBUFFER, buffers[0]);
        storage(GL_RENDERBUFFER, GL_RGBA8, size, size);
        bind(GL_RENDERBUFFER, buffers[1]);
        storage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, size, size);
        GLuint framebuffer = 0;
        glFunction<PFNGLGENFRAMEBUFFERSPROC>("glGenFramebuffers")(1, &framebuffer);
        framebuffer_ = framebuffer;
        bindFramebuffer();
        const auto attach =
            glFunction<PFNGLFRAMEBUFFERRENDERBUFFERPROC>("glFramebufferRenderbuffer");
        attach(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, buffers[0]);
        attach(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, buffers[1]);
        if (glFunction<PFNGLCHECKFRAMEBUFFERSTATUSPROC>("glCheckFramebufferStatus")(
                GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
            framebuffer_ = 0;
        }
    }

    EGLDisplay display_ = EGL_NO_DISPLAY;
    EGLContext context_ = EGL_NO_CONTEXT;
    GLuint framebuffer_ = 0;
};

TEST(GpuExternal, DrawsIntoTheToolkitFramebufferAcrossReattaching) {
    ToolkitContext toolkit;
    if (!toolkit.valid()) {
        GTEST_SKIP() << "a surfaceless EGL context is unavailable";
    }
    EXPECT_THROW(static_cast<void>(solid::Engine::createExternal(solid::GlBackend::GLX)),
                 solid::ContextError);

    // The render threads end before the toolkit context goes.
    const solid::test::RenderThreadsJoined joined;
    solid::Viewer viewer;
    viewer.requestResize(size, size);
    viewer.requestSetOption("render.background.color",
                            solid::OptionValue{std::vector<double>{0.0, 1.0, 0.0}});
    viewer.requestSetOption("render.effect.tone_mapping", solid::OptionValue{false});
    viewer.requestAddLight({});
    viewer.requestOpen(solid::test::dataFile("asym.obj"));

    for (int cycle = 0; cycle < 2; ++cycle) {
        viewer.attachGraphics(solid::GlBackend::Auto);
        toolkit.bindFramebuffer();
        ASSERT_TRUE(solid::test::pumpUntilSettled(viewer)) << "cycle " << cycle;
        EXPECT_TRUE(viewer.presentFrame()) << "cycle " << cycle;
        for (const auto& event : viewer.drainEvents()) {
            if (const auto* failure = std::get_if<solid::OperationFailed>(&event)) {
                ADD_FAILURE() << failure->message;
            }
        }
        const auto corner = toolkit.cornerPixel();
        EXPECT_LT(corner[0], 10);
        EXPECT_GT(corner[1], 245);
        EXPECT_LT(corner[2], 10);
        EXPECT_EQ(viewer.sceneModel().lights.size(), 1U);
        viewer.releaseGraphics();
        ASSERT_TRUE(solid::test::pumpUntilSettled(viewer)) << "cycle " << cycle;
    }
}

TEST(GpuExternal, EngineWithoutItsContextIsLeakedInsteadOfDestroyed) {
#ifdef SOLID_HAS_LSAN
    const __lsan::ScopedDisabler intentionalLeak;
#endif
    ToolkitContext toolkit;
    if (!toolkit.valid()) {
        GTEST_SKIP() << "a surfaceless EGL context is unavailable";
    }
    auto engine = solid::Engine::createExternal();
    toolkit.release();
    testing::internal::CaptureStderr();
    engine.reset();
    const std::string log = testing::internal::GetCapturedStderr();
    EXPECT_NE(log.find("leaking it"), std::string::npos) << log;
    ASSERT_TRUE(toolkit.makeCurrent());
}

} // namespace
