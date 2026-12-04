#pragma once

/// @cond INTERNAL
/// @file dl_library.hpp
/// @brief Private: RAII and typed lookup around dlopen()/dlsym().
/// @internal
///
/// libsolid links neither libEGL, libGLX nor libX11, so that it loads on a machine that lacks
/// one of them and follows whichever the toolkit uses. Every entry point is resolved at run
/// time; the matching headers only provide types and constants.

#include "solid/errors.hpp"

#include <format>
#include <memory>

#include <dlfcn.h>

namespace solid::internal {

/// @brief Deleter of a library handle returned by dlopen().
/// @internal
struct DlHandleCloser {
    void operator()(void* handle) const noexcept {
        dlclose(handle);
    }
};

/// @brief One reference to a loaded library, released on destruction.
/// @internal
using DlHandle = std::unique_ptr<void, DlHandleCloser>;

/// @brief Resolves @p name in @p library as a function pointer.
/// @internal
/// @tparam Function Function pointer type of the symbol; it is not checked against the library.
/// @return The function, or null if the library has no such symbol.
template <typename Function>
[[nodiscard]] Function lookupSymbol(void* library, const char* name) noexcept {
    // POSIX makes the dlsym() result convertible to a function pointer.
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast): see above.
    return reinterpret_cast<Function>(dlsym(library, name));
}

/// @brief Like lookupSymbol(), for a symbol that must exist.
/// @internal
/// @throws ContextError if the library has no such symbol.
template <typename Function> [[nodiscard]] Function requireSymbol(void* library, const char* name) {
    const auto function = lookupSymbol<Function>(library, name);
    if (function == nullptr) {
        throw ContextError(std::format("the OpenGL stack lacks the function {}", name));
    }
    return function;
}

} // namespace solid::internal

/// @endcond
