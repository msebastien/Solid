#pragma once

/// @cond INTERNAL
/// @file gl_api.hpp
/// @brief Private: the OpenGL functions libsolid calls itself.
/// @internal
///
/// libsolid links no OpenGL library, and f3d keeps its function loader to itself. The table is
/// resolved once per share group; the toolkit context and the shared one use the same one,
/// since the entry points do not depend on the context within one driver.

#include <GL/glcorearb.h>
#include <functional>

namespace solid::internal {

/// @brief Table of OpenGL entry points, a plain copyable aggregate.
/// @internal
///
/// Every member is non-null in a table returned by loadGlApi(). It is passed by value or
/// reference, never stored globally.
struct GlApi {
    PFNGLBINDBUFFERPROC bindBuffer = nullptr;
    PFNGLBINDFRAMEBUFFERPROC bindFramebuffer = nullptr;
    PFNGLBINDRENDERBUFFERPROC bindRenderbuffer = nullptr;
    PFNGLBINDTEXTUREPROC bindTexture = nullptr;
    PFNGLBLITFRAMEBUFFERPROC blitFramebuffer = nullptr;
    PFNGLCHECKFRAMEBUFFERSTATUSPROC checkFramebufferStatus = nullptr;
    PFNGLCLEARPROC clear = nullptr;
    PFNGLCLEARCOLORPROC clearColor = nullptr;
    PFNGLCOLORMASKPROC colorMask = nullptr;
    PFNGLDELETEFRAMEBUFFERSPROC deleteFramebuffers = nullptr;
    PFNGLDELETERENDERBUFFERSPROC deleteRenderbuffers = nullptr;
    PFNGLDELETESYNCPROC deleteSync = nullptr;
    PFNGLDELETETEXTURESPROC deleteTextures = nullptr;
    PFNGLDISABLEPROC disable = nullptr;
    PFNGLENABLEPROC enable = nullptr;
    PFNGLFENCESYNCPROC fenceSync = nullptr;
    PFNGLFLUSHPROC flush = nullptr;
    PFNGLFRAMEBUFFERRENDERBUFFERPROC framebufferRenderbuffer = nullptr;
    PFNGLFRAMEBUFFERTEXTURE2DPROC framebufferTexture2D = nullptr;
    PFNGLGENFRAMEBUFFERSPROC genFramebuffers = nullptr;
    PFNGLGENRENDERBUFFERSPROC genRenderbuffers = nullptr;
    PFNGLGENTEXTURESPROC genTextures = nullptr;
    PFNGLGETBOOLEANVPROC getBooleanv = nullptr;
    PFNGLGETERRORPROC getError = nullptr;
    PFNGLGETFLOATVPROC getFloatv = nullptr;
    PFNGLGETINTEGERVPROC getIntegerv = nullptr;
    PFNGLISENABLEDPROC isEnabled = nullptr;
    PFNGLRENDERBUFFERSTORAGEPROC renderbufferStorage = nullptr;
    PFNGLTEXIMAGE2DPROC texImage2D = nullptr;
    PFNGLTEXPARAMETERIPROC texParameteri = nullptr;
    PFNGLVIEWPORTPROC viewport = nullptr;
    PFNGLWAITSYNCPROC waitSync = nullptr;
};

/// @brief Resolves every member of a GlApi.
/// @internal
/// @param[in] resolve Returns the address of a function by name, such as
///                    SharedGlContext::procAddress().
/// @throws ContextError if a function cannot be resolved.
[[nodiscard]] GlApi loadGlApi(const std::function<void*(const char*)>& resolve);

} // namespace solid::internal

/// @endcond
