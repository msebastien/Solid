// The parts of context sharing that do not depend on EGL or GLX.

#include "internal/shared_gl_context.hpp"

#include "internal/gl_context.hpp"

#include "solid/errors.hpp"

#include <GL/glcorearb.h>
#include <format>
#include <string_view>

namespace solid::internal {

/// Whether the current context has one of the extensions defining the reset strategy query.
static bool hasRobustnessExtension(PFNGLGETSTRINGIPROC getStringi, GLint count) noexcept {
    for (GLint i = 0; i < count; ++i) {
        // NOLINTBEGIN(cppcoreguidelines-pro-type-reinterpret-cast): GL strings are ASCII.
        const auto* const name =
            reinterpret_cast<const char*>(getStringi(GL_EXTENSIONS, static_cast<GLuint>(i)));
        // NOLINTEND(cppcoreguidelines-pro-type-reinterpret-cast)
        if (name != nullptr && (std::string_view{name} == "GL_ARB_robustness" ||
                                std::string_view{name} == "GL_KHR_robustness")) {
            return true;
        }
    }
    return false;
}

GlContextAttributes queryGlContextAttributes(const std::function<void*(const char*)>& resolve) {
    // NOLINTBEGIN(cppcoreguidelines-pro-type-reinterpret-cast): resolved by name.
    const auto getIntegerv = reinterpret_cast<PFNGLGETINTEGERVPROC>(resolve("glGetIntegerv"));
    const auto getStringi = reinterpret_cast<PFNGLGETSTRINGIPROC>(resolve("glGetStringi"));
    // NOLINTEND(cppcoreguidelines-pro-type-reinterpret-cast)
    if (getIntegerv == nullptr || getStringi == nullptr) {
        throw ContextError("the OpenGL stack lacks glGetIntegerv or glGetStringi");
    }
    // A context too old for a query leaves the value untouched.
    const auto integer = [getIntegerv](GLenum name) {
        GLint value = 0;
        getIntegerv(name, &value);
        return value;
    };
    GlContextAttributes attributes;
    attributes.major = integer(GL_MAJOR_VERSION);
    attributes.minor = integer(GL_MINOR_VERSION);
    const int version = attributes.major * 10 + attributes.minor;
    if (version < 32) {
        throw ContextError(std::format("OpenGL 3.2 or later is required, the context has {}.{}",
                                       attributes.major, attributes.minor));
    }
    const auto profile = static_cast<GLbitfield>(integer(GL_CONTEXT_PROFILE_MASK));
    attributes.coreProfile = (profile & GL_CONTEXT_CORE_PROFILE_BIT) != 0;
    const auto flags = static_cast<GLbitfield>(integer(GL_CONTEXT_FLAGS));
    attributes.debug = (flags & GL_CONTEXT_FLAG_DEBUG_BIT) != 0;
    attributes.robustAccess = (flags & GL_CONTEXT_FLAG_ROBUST_ACCESS_BIT) != 0;
    // The query exists since 4.5 or with a robustness extension: asking another context would
    // leave a GL error behind in the toolkit's context. The version alone is not enough: a
    // driver may give exactly the requested 3.3, with the reset strategy in force.
    if (version >= 45 || hasRobustnessExtension(getStringi, integer(GL_NUM_EXTENSIONS))) {
        attributes.loseContextOnReset =
            integer(GL_RESET_NOTIFICATION_STRATEGY) == GL_LOSE_CONTEXT_ON_RESET;
    }
    return attributes;
}

std::unique_ptr<SharedGlContext> createSharedGlContext(GlBackend requested) {
    const auto current = currentGlContext(requested);
    if (!current) {
        throw ContextError("no current OpenGL context of the requested kind on this thread");
    }
    return current->backend == GlBackend::EGL ? createSharedEglContext() : createSharedGlxContext();
}

} // namespace solid::internal
