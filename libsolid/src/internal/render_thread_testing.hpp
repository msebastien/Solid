#pragma once

/// @cond INTERNAL
/// @file render_thread_testing.hpp
/// @brief Private: what the tests need to reach the render threads of libsolid.
/// @internal
///
/// Kept apart from render_thread.hpp so that a test includes no OpenGL header for it.

#include "solid/export.hpp"

namespace solid::internal {

/// @brief Lets new render threads start again after Runtime::joinRenderThreads(). For tests
///        only: it is exported so that they can reach the registry of libsolid.
SOLID_EXPORT void resetRenderThreadShutdownForTests() noexcept;

/// @brief Makes the next attach fail as if its render thread could not be started. For tests.
SOLID_EXPORT void failNextRenderThreadStartForTests() noexcept;

} // namespace solid::internal

/// @endcond
