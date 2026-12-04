#include "internal/gl_api.hpp"

#include "solid/errors.hpp"

#include <format>

namespace solid::internal {

/// Stores in @p target the function called @p name.
template <typename Function>
static void loadGlFunction(const std::function<void*(const char*)>& resolve, Function& target,
                           const char* name) {
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast): resolved by name.
    target = reinterpret_cast<Function>(resolve(name));
    if (target == nullptr) {
        throw ContextError(std::format("the OpenGL stack lacks the function {}", name));
    }
}

GlApi loadGlApi(const std::function<void*(const char*)>& resolve) {
    GlApi gl;
    const auto load = [&resolve](auto& target, const char* name) {
        loadGlFunction(resolve, target, name);
    };
    load(gl.bindBuffer, "glBindBuffer");
    load(gl.bindFramebuffer, "glBindFramebuffer");
    load(gl.bindRenderbuffer, "glBindRenderbuffer");
    load(gl.bindTexture, "glBindTexture");
    load(gl.blitFramebuffer, "glBlitFramebuffer");
    load(gl.checkFramebufferStatus, "glCheckFramebufferStatus");
    load(gl.clear, "glClear");
    load(gl.clearColor, "glClearColor");
    load(gl.colorMask, "glColorMask");
    load(gl.deleteFramebuffers, "glDeleteFramebuffers");
    load(gl.deleteRenderbuffers, "glDeleteRenderbuffers");
    load(gl.deleteSync, "glDeleteSync");
    load(gl.deleteTextures, "glDeleteTextures");
    load(gl.disable, "glDisable");
    load(gl.enable, "glEnable");
    load(gl.fenceSync, "glFenceSync");
    load(gl.flush, "glFlush");
    load(gl.framebufferRenderbuffer, "glFramebufferRenderbuffer");
    load(gl.framebufferTexture2D, "glFramebufferTexture2D");
    load(gl.genFramebuffers, "glGenFramebuffers");
    load(gl.genRenderbuffers, "glGenRenderbuffers");
    load(gl.genTextures, "glGenTextures");
    load(gl.getBooleanv, "glGetBooleanv");
    load(gl.getError, "glGetError");
    load(gl.getFloatv, "glGetFloatv");
    load(gl.getIntegerv, "glGetIntegerv");
    load(gl.isEnabled, "glIsEnabled");
    load(gl.renderbufferStorage, "glRenderbufferStorage");
    load(gl.texImage2D, "glTexImage2D");
    load(gl.texParameteri, "glTexParameteri");
    load(gl.viewport, "glViewport");
    load(gl.waitSync, "glWaitSync");
    return gl;
}

} // namespace solid::internal
