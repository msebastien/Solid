#pragma once

/// @cond INTERNAL
/// @file gl_context.hpp
/// @brief Private: detection of the OpenGL context that is current on the calling thread.
/// @internal
///
/// Both queries only use libraries that are already loaded (or loaded at run time with dlopen),
/// so libsolid links neither libEGL nor libGLX. They are implemented in gl_context.cpp, which
/// only needs the EGL headers to name the types involved.

#include "solid/types.hpp"

#include <optional>

namespace solid::internal {

/// @brief An OpenGL context, identified by its native handle.
/// @internal
///
/// A non-owning identity: the toolkit owns the context. Two values denote the same context when
/// their handles are equal, which is how Engine tells that its context is still current.
struct GlContext {
    GlBackend backend = GlBackend::EGL; ///< EGL or GLX, never Auto.
    void* handle = nullptr;             ///< Opaque native context, never null.
};

/// @brief The context current on the calling thread.
/// @internal
///
/// A library that is not loaded in the process is not queried, since it cannot own the current
/// context.
/// @param[in] requested EGL or GLX to query only that library; Auto probes EGL, then GLX.
/// @return The context, or an empty optional if no context is current.
[[nodiscard]] std::optional<GlContext> currentGlContext(GlBackend requested) noexcept;

/// @brief Whether an offscreen EGL context can be created on this machine.
/// @internal
///
/// Checked before asking f3d for one: with no usable EGL device, VTK crashes instead of
/// reporting an error. libEGL stays loaded afterwards, because VTK needs it next.
/// @return true if an EGL display can be initialized.
[[nodiscard]] bool offscreenEglAvailable() noexcept;

} // namespace solid::internal

/// @endcond
