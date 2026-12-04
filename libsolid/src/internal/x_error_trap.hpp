#pragma once

/// @cond INTERNAL
/// @file x_error_trap.hpp
/// @brief Private: keeps the X errors of one Xlib connection away from the process-wide handler.
/// @internal
///
/// Xlib's default error handler calls exit(). Replacing it with XSetErrorHandler() would change
/// it for the toolkit too, from another thread. Instead, the connection that libsolid owns gets
/// a per-Display XESetWireToError() hook for every error code, which Xlib consults before the
/// process-wide handler and which records the error and drops it.
///
/// XESetError(), the other per-Display hook, is not enough: Xlib only calls it for the errors
/// of requests that have a reply. The errors of asynchronous requests, and those that Mesa
/// reports itself when it fails to create a GLX context, would still reach the default handler.

// Xlib's Display, declared here so that this header does not pull in Xlib's macros.
// NOLINTNEXTLINE(bugprone-reserved-identifier,cert-dcl37-c,cert-dcl51-cpp): Xlib's name.
struct _XDisplay;

namespace solid::internal {

/// @brief Traps every X protocol error of @p display, until it is closed.
/// @internal
///
/// Call it right after XOpenDisplay(). Fatal I/O errors (a broken connection) are not covered.
/// @param[in] display A connection that libsolid owns, never the toolkit's.
/// @return false if libX11 is not loaded or lacks the hook.
[[nodiscard]] bool trapXErrors(_XDisplay* display) noexcept;

/// @brief Last X error trapped on the calling thread, and forgets it.
/// @internal
///
/// Errors are delivered by the thread that reads the reply stream: call XSync() before this, so
/// that the errors of earlier requests have arrived.
/// @return The X error code, or 0 if there was none.
[[nodiscard]] int takeTrappedXError() noexcept;

} // namespace solid::internal

/// @endcond
