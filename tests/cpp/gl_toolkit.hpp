// OpenGL contexts playing the toolkit in the tests of libsolid's private GL code.
//
// No EGL, GLX or Xlib header here: Xlib's macros (None, Bool...) clash with GoogleTest, so the
// GLX side stays in gl_toolkit_glx.cpp.
#pragma once

#include "solid/types.hpp"

#include <memory>
#include <string>

namespace solid::test {

struct ToolkitOptions {
    bool debug = false;
    bool loseContextOnReset = false;
    bool es = false; ///< An OpenGL ES context (EGL only).
};

/// A context owned by the "toolkit", current on the creating thread once made.
class TestToolkit {
public:
    TestToolkit() = default;
    virtual ~TestToolkit() = default;
    TestToolkit(const TestToolkit&) = delete;
    TestToolkit& operator=(const TestToolkit&) = delete;
    TestToolkit(TestToolkit&&) = delete;
    TestToolkit& operator=(TestToolkit&&) = delete;

    [[nodiscard]] virtual bool makeCurrent() = 0;
    virtual void release() = 0;
    [[nodiscard]] virtual void* procAddress(const char* name) const = 0;
};

/// A core 3.3 (or later) surfaceless EGL context, on Mesa's surfaceless platform or else the
/// first EGL device.
/// @return The context, current; or null with @p reason set.
std::unique_ptr<TestToolkit> makeEglToolkit(const ToolkitOptions& options, std::string& reason);

/// A core 3.3 (or later) GLX context current on a 1x1 pbuffer of $DISPLAY.
/// @return The context, current; or null with @p reason set (no DISPLAY, for instance).
std::unique_ptr<TestToolkit> makeGlxToolkit(const ToolkitOptions& options, std::string& reason);

/// The rendering API bound on the calling thread (eglQueryAPI()).
unsigned int boundEglApi();
/// Binds the OpenGL ES API on the calling thread, which a new thread has by default.
void bindEglEsApi();

struct XErrorOutcome {
    int asynchronous = 0; ///< Trapped code after a request without reply (XFreePixmap).
    int withReply = 0;    ///< Trapped code after a request with a reply (XGetWindowAttributes).
};

/// Opens its own connection to $DISPLAY and sends two requests naming resources that do not
/// exist. Without the trap, Xlib's default handler exits the process.
/// @return false without a usable DISPLAY.
bool provokeXErrors(bool trapped, XErrorOutcome& outcome);

} // namespace solid::test
