#include "gl_toolkit.hpp"

#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <array>
#include <format>
#include <vector>

namespace solid::test {
namespace {

/// An initialized display that never needs a window system. Never terminated: it is shared by
/// every toolkit of the process.
EGLDisplay headlessDisplay() {
    EGLDisplay display =
        eglGetPlatformDisplay(EGL_PLATFORM_SURFACELESS_MESA, EGL_DEFAULT_DISPLAY, nullptr);
    if (display != EGL_NO_DISPLAY && eglInitialize(display, nullptr, nullptr) == EGL_TRUE) {
        return display;
    }
    const auto queryDevices =
        reinterpret_cast<PFNEGLQUERYDEVICESEXTPROC>(eglGetProcAddress("eglQueryDevicesEXT"));
    if (queryDevices == nullptr) {
        return EGL_NO_DISPLAY;
    }
    std::array<EGLDeviceEXT, 8> devices{};
    EGLint count = 0;
    queryDevices(static_cast<EGLint>(devices.size()), devices.data(), &count);
    for (EGLint i = 0; i < count; ++i) {
        display = eglGetPlatformDisplay(EGL_PLATFORM_DEVICE_EXT,
                                        devices.at(static_cast<std::size_t>(i)), nullptr);
        if (display != EGL_NO_DISPLAY && eglInitialize(display, nullptr, nullptr) == EGL_TRUE) {
            return display;
        }
    }
    return EGL_NO_DISPLAY;
}

class EglToolkit final : public TestToolkit {
public:
    EglToolkit(EGLDisplay display, EGLContext context, EGLenum api)
        : display_(display), context_(context), api_(api) {}

    ~EglToolkit() override {
        eglBindAPI(api_);
        if (eglGetCurrentContext() == context_) {
            release();
        }
        eglDestroyContext(display_, context_);
    }

    EglToolkit(const EglToolkit&) = delete;
    EglToolkit& operator=(const EglToolkit&) = delete;
    EglToolkit(EglToolkit&&) = delete;
    EglToolkit& operator=(EglToolkit&&) = delete;

    bool makeCurrent() override {
        return eglBindAPI(api_) == EGL_TRUE &&
               eglMakeCurrent(display_, EGL_NO_SURFACE, EGL_NO_SURFACE, context_) == EGL_TRUE;
    }

    void release() override {
        eglBindAPI(api_);
        eglMakeCurrent(display_, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
    }

    void* procAddress(const char* name) const override {
        return reinterpret_cast<void*>(eglGetProcAddress(name));
    }

private:
    EGLDisplay display_;
    EGLContext context_;
    EGLenum api_;
};

} // namespace

std::unique_ptr<TestToolkit> makeEglToolkit(const ToolkitOptions& options, std::string& reason) {
    const EGLDisplay display = headlessDisplay();
    if (display == EGL_NO_DISPLAY) {
        reason = "no headless EGL display";
        return nullptr;
    }
    const EGLenum api = options.es ? EGL_OPENGL_ES_API : EGL_OPENGL_API;
    if (eglBindAPI(api) != EGL_TRUE) {
        reason = "eglBindAPI failed";
        return nullptr;
    }
    std::vector<EGLint> attributes{EGL_CONTEXT_MAJOR_VERSION, 3, EGL_CONTEXT_MINOR_VERSION,
                                   options.es ? 0 : 3};
    if (!options.es) {
        attributes.insert(attributes.end(),
                          {EGL_CONTEXT_OPENGL_PROFILE_MASK, EGL_CONTEXT_OPENGL_CORE_PROFILE_BIT});
    }
    if (options.debug) {
        attributes.insert(attributes.end(), {EGL_CONTEXT_OPENGL_DEBUG, EGL_TRUE});
    }
    if (options.loseContextOnReset) {
        attributes.insert(attributes.end(), {EGL_CONTEXT_OPENGL_RESET_NOTIFICATION_STRATEGY,
                                             EGL_LOSE_CONTEXT_ON_RESET});
    }
    attributes.push_back(EGL_NONE);
    const EGLContext context =
        eglCreateContext(display, EGL_NO_CONFIG_KHR, EGL_NO_CONTEXT, attributes.data());
    if (context == EGL_NO_CONTEXT) {
        reason = std::format("eglCreateContext failed (0x{:x})", eglGetError());
        return nullptr;
    }
    auto toolkit = std::make_unique<EglToolkit>(display, context, api);
    if (!toolkit->makeCurrent()) {
        reason = std::format("eglMakeCurrent failed (0x{:x})", eglGetError());
        return nullptr;
    }
    return toolkit;
}

unsigned int boundEglApi() {
    return eglQueryAPI();
}

void bindEglEsApi() {
    eglBindAPI(EGL_OPENGL_ES_API);
}

} // namespace solid::test
