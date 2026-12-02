// Private: detection of the OpenGL context that is current on the calling thread.
//
// Both queries only use libraries that are already loaded (or loaded at run time), so libsolid
// links neither libEGL nor libGLX.

#pragma once

#include "solid/types.hpp"

#include <optional>

namespace solid::internal {

/// An OpenGL context, identified by its native handle.
struct GlContext {
    GlBackend backend = GlBackend::EGL; ///< EGL or GLX, never Auto.
    void* handle = nullptr;             ///< Opaque native context, never null.
};

/// The context current on the calling thread, probing EGL then GLX (or only @p requested).
///
/// A library that is not loaded in the process is not queried, since it cannot own the
/// current context. @return An empty optional if no context is current.
[[nodiscard]] std::optional<GlContext> currentGlContext(GlBackend requested) noexcept;

/// Whether an offscreen EGL context can be created on this machine.
///
/// Checked before asking f3d for one: with no usable EGL device, VTK crashes instead of
/// reporting an error. libEGL stays loaded afterwards, because VTK needs it next.
[[nodiscard]] bool offscreenEglAvailable() noexcept;

} // namespace solid::internal
