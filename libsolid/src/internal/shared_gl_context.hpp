#pragma once

/// @cond INTERNAL
/// @file shared_gl_context.hpp
/// @brief Private: an OpenGL context sharing objects with the one of the toolkit.
/// @internal
///
/// The render thread of a viewer draws in such a context; textures and sync objects are visible
/// to the toolkit's context, framebuffer objects are not.
///
/// Threading contract of a SharedGlContext:
/// - It is created on the toolkit thread, with the toolkit context current. Creation changes
///   neither the current context nor, with EGL, the bound API of that thread.
/// - makeCurrent() and doneCurrent() are called on the render thread.
/// - It is destroyed on the render thread, or on any thread if it was never made current.
/// - At any time one thread uses the object. Starting and joining the render thread provide the
///   ordering between the two users; the GLX implementation relies on it, since its private
///   Xlib connection has no locking of its own.
/// - It must be destroyed before the toolkit closes its display.
///
/// This header includes no EGL, GLX or Xlib header: the latter two define macros such as
/// `None` and `Bool`.

#include "solid/types.hpp"

#include <functional>
#include <memory>
#include <optional>

namespace solid::internal {

/// @brief What the shared context mirrors from the toolkit context.
/// @internal
///
/// Sharing fails (EGL_BAD_MATCH, GLXBadContextTag...) unless the reset notification strategy
/// matches; the other attributes keep both contexts equivalent.
struct GlContextAttributes {
    int major = 3;                   ///< OpenGL major version.
    int minor = 3;                   ///< OpenGL minor version.
    bool coreProfile = true;         ///< Core rather than compatibility profile.
    bool debug = false;              ///< Debug context.
    bool robustAccess = false;       ///< Robust buffer access.
    bool loseContextOnReset = false; ///< Reset notification strategy "lose context on reset".

    bool operator==(const GlContextAttributes&) const = default;
};

/// @brief Reads the attributes of the context current on the calling thread.
/// @internal
/// @param[in] resolve Returns the address of an OpenGL function by name.
/// @throws ContextError if the context is older than OpenGL 3.2 (no sync objects), or lacks
///         the functions to query it.
[[nodiscard]] GlContextAttributes
queryGlContextAttributes(const std::function<void*(const char*)>& resolve);

/// @brief Identity of one OpenGL context, and the way to tell whether it is current.
/// @internal
///
/// The query function is resolved once, when the probe is made: asking is a plain call, which
/// never takes the lock of the dynamic loader (a load in progress on the render thread may hold
/// it for long, while the toolkit thread asks on every frame).
struct GlContextProbe {
    using Query = void* (*)();

    Query query = nullptr;  ///< eglGetCurrentContext or glXGetCurrentContext.
    void* handle = nullptr; ///< The context, non-owning.

    /// @brief Whether the context is current on the calling thread.
    [[nodiscard]] bool isCurrent() const noexcept {
        return query != nullptr && handle != nullptr && query() == handle;
    }
};

/// @brief Owner of an OpenGL context in the share group of a toolkit context.
/// @internal
///
/// See the file comment for the threading contract. The destructor releases the context first if
/// it is current on the calling thread.
class SharedGlContext {
public:
    virtual ~SharedGlContext() = default;

    SharedGlContext(const SharedGlContext&) = delete;
    SharedGlContext& operator=(const SharedGlContext&) = delete;
    SharedGlContext(SharedGlContext&&) = delete;
    SharedGlContext& operator=(SharedGlContext&&) = delete;

    /// @brief EGL or GLX.
    [[nodiscard]] virtual GlBackend backend() const noexcept = 0;

    /// @brief Makes the context current on the calling thread, without any drawable.
    ///
    /// Framebuffer 0 is therefore undefined: bind a framebuffer object before drawing.
    /// @throws ContextError if the driver refuses.
    virtual void makeCurrent() = 0;

    /// @brief Releases the context if it is current on the calling thread; otherwise nothing.
    virtual void doneCurrent() noexcept = 0;

    /// @brief Address of an OpenGL function, valid for both contexts of the share group.
    /// @return The address, or null. Stubs may be returned for functions the driver lacks.
    [[nodiscard]] virtual void* procAddress(const char* name) const noexcept = 0;

    /// @brief The toolkit context this one shares with, as recorded at creation.
    [[nodiscard]] GlContextProbe toolkitContext() const noexcept {
        return toolkit_;
    }

protected:
    explicit SharedGlContext(GlContextProbe toolkit) noexcept : toolkit_(toolkit) {}

private:
    GlContextProbe toolkit_;
};

/// @brief Creates a context sharing with the one current on the calling thread.
/// @internal
/// @param[in] requested EGL or GLX to consider only that library; Auto probes EGL, then GLX.
/// @return The context, never null.
/// @throws ContextError if no such context is current or sharing with it fails.
[[nodiscard]] std::unique_ptr<SharedGlContext> createSharedGlContext(GlBackend requested);

/// @brief EGL flavor of createSharedGlContext() (shared_egl_context.cpp).
/// @internal
///
/// Shares on the EGLDisplay of the current context: no other display is ever opened.
/// @param[in] attributes Used instead of those of the toolkit context (tests).
/// @throws ContextError if no desktop OpenGL context is current (an OpenGL ES one cannot be
///         shared with), the display lacks surfaceless or configless contexts, or the creation
///         fails.
[[nodiscard]] std::unique_ptr<SharedGlContext>
createSharedEglContext(const std::optional<GlContextAttributes>& attributes = std::nullopt);

/// @brief GLX flavor of createSharedGlContext() (shared_glx_context.cpp).
/// @internal
///
/// Uses a second connection to the X server of the current context, so that the render thread
/// never touches the toolkit's Display. X errors of that connection are trapped. It is never
/// closed, but reused by later contexts (see shared_glx_context.cpp).
/// @param[in] attributes Used instead of those of the toolkit context (tests).
/// @throws ContextError if no GLX context is current, or the connection or creation fails.
[[nodiscard]] std::unique_ptr<SharedGlContext>
createSharedGlxContext(const std::optional<GlContextAttributes>& attributes = std::nullopt);

} // namespace solid::internal

/// @endcond
