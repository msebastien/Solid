// The GLX "toolkit" of the tests, and the Xlib parts of the X error trap tests. This file
// includes no GoogleTest header, which Xlib's macros would break.

#include "gl_toolkit.hpp"
#include "internal/x_error_trap.hpp"

#include <X11/Xlib.h>
// glx.h needs Xlib first.
#include <GL/glx.h>
#include <GL/glxext.h>
#include <array>
#include <cstdlib>
#include <vector>

namespace solid::test {
namespace {

class GlxToolkit final : public TestToolkit {
public:
    explicit GlxToolkit(Display* display) : display_(display) {}

    ~GlxToolkit() override {
        if (context_ != nullptr) {
            if (glXGetCurrentContext() == context_) {
                release();
            }
            glXDestroyContext(display_, context_);
        }
        if (pbuffer_ != 0) {
            glXDestroyPbuffer(display_, pbuffer_);
        }
        XCloseDisplay(display_);
    }

    GlxToolkit(const GlxToolkit&) = delete;
    GlxToolkit& operator=(const GlxToolkit&) = delete;
    GlxToolkit(GlxToolkit&&) = delete;
    GlxToolkit& operator=(GlxToolkit&&) = delete;

    bool create(const ToolkitOptions& options, std::string& reason) {
        const std::array<int, 11> wanted{GLX_DRAWABLE_TYPE,
                                         GLX_PBUFFER_BIT,
                                         GLX_RENDER_TYPE,
                                         GLX_RGBA_BIT,
                                         GLX_RED_SIZE,
                                         8,
                                         GLX_GREEN_SIZE,
                                         8,
                                         GLX_BLUE_SIZE,
                                         8,
                                         None};
        int count = 0;
        GLXFBConfig* const configs =
            glXChooseFBConfig(display_, DefaultScreen(display_), wanted.data(), &count);
        if (configs == nullptr || count < 1) {
            reason = "no GLX framebuffer configuration";
            return false;
        }
        const GLXFBConfig config = configs[0];
        XFree(static_cast<void*>(configs));
        const auto createAttribs = reinterpret_cast<PFNGLXCREATECONTEXTATTRIBSARBPROC>(
            glXGetProcAddressARB(reinterpret_cast<const GLubyte*>("glXCreateContextAttribsARB")));
        if (createAttribs == nullptr) {
            reason = "no glXCreateContextAttribsARB";
            return false;
        }
        std::vector<int> attributes{
            GLX_CONTEXT_MAJOR_VERSION_ARB, 3,
            GLX_CONTEXT_MINOR_VERSION_ARB, 3,
            GLX_CONTEXT_PROFILE_MASK_ARB,  GLX_CONTEXT_CORE_PROFILE_BIT_ARB,
            GLX_CONTEXT_FLAGS_ARB,         options.debug ? GLX_CONTEXT_DEBUG_BIT_ARB : 0};
        if (options.loseContextOnReset) {
            // NVIDIA only accepts the strategy together with robust access.
            attributes.back() |= GLX_CONTEXT_ROBUST_ACCESS_BIT_ARB;
            attributes.insert(attributes.end(), {GLX_CONTEXT_RESET_NOTIFICATION_STRATEGY_ARB,
                                                 GLX_LOSE_CONTEXT_ON_RESET_ARB});
        }
        attributes.push_back(None);
        context_ = createAttribs(display_, config, nullptr, True, attributes.data());
        const std::array<int, 5> size{GLX_PBUFFER_WIDTH, 1, GLX_PBUFFER_HEIGHT, 1, None};
        pbuffer_ = glXCreatePbuffer(display_, config, size.data());
        if (context_ == nullptr || !makeCurrent()) {
            reason = "cannot create a GLX context";
            return false;
        }
        return true;
    }

    bool makeCurrent() override {
        return glXMakeContextCurrent(display_, pbuffer_, pbuffer_, context_) == True;
    }

    void release() override {
        glXMakeContextCurrent(display_, None, None, nullptr);
    }

    void* procAddress(const char* name) const override {
        return reinterpret_cast<void*>(
            glXGetProcAddressARB(reinterpret_cast<const GLubyte*>(name)));
    }

private:
    Display* display_;
    GLXContext context_ = nullptr;
    GLXPbuffer pbuffer_ = 0;
};

} // namespace

std::unique_ptr<TestToolkit> makeGlxToolkit(const ToolkitOptions& options, std::string& reason) {
    if (options.es) {
        reason = "OpenGL ES is only tested with EGL";
        return nullptr;
    }
    if (std::getenv("DISPLAY") == nullptr) {
        reason = "DISPLAY is not set";
        return nullptr;
    }
    Display* const display = XOpenDisplay(nullptr);
    if (display == nullptr) {
        reason = "cannot open DISPLAY";
        return nullptr;
    }
    auto toolkit = std::make_unique<GlxToolkit>(display);
    if (!toolkit->create(options, reason)) {
        return nullptr;
    }
    return toolkit;
}

bool provokeXErrors(bool trapped, XErrorOutcome& outcome) {
    Display* const display = XOpenDisplay(nullptr);
    if (display == nullptr) {
        return false;
    }
    if (trapped && !internal::trapXErrors(display)) {
        XCloseDisplay(display);
        return false;
    }
    constexpr XID bogus = 0x12345;
    static_cast<void>(internal::takeTrappedXError());
    XFreePixmap(display, bogus);
    XSync(display, False);
    outcome.asynchronous = internal::takeTrappedXError();
    XWindowAttributes attributes{};
    XGetWindowAttributes(display, bogus, &attributes);
    XSync(display, False);
    outcome.withReply = internal::takeTrappedXError();
    XCloseDisplay(display);
    return true;
}

} // namespace solid::test
