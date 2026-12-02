// OpenGL context detection through dlopen()/dlsym(), without linking libEGL or libGLX.
// The EGL headers are only used for types and constants: the library is resolved at run time.
//
// Why: libsolid must work with whichever toolkit loaded GL (GTK on EGL or GLX, Qt on either),
// and must load on a machine that has neither. Every function here is noexcept and reports a
// failure as "no context" rather than throwing, since the callers are destructors and probes.
// Thread-safety: the queries are stateless and may run on any thread, but the answer is about
// the calling thread only (a GL context is current per thread).

#include "internal/gl_context.hpp"

#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <array>
#include <initializer_list>
#include <memory>

#include <dlfcn.h>

namespace solid::internal {

// --- dlopen helpers ---

/// Deleter of a library handle returned by dlopen().
struct DlHandleCloser {
    void operator()(void* handle) const noexcept {
        dlclose(handle);
    }
};
using DlHandle = std::unique_ptr<void, DlHandleCloser>;

/// Calls the zero-argument function @p symbol of @p libraryName if that library is already
/// loaded.
/// @param[in] libraryName Soname, such as "libEGL.so.1". It is never loaded by this call.
/// @param[in] symbol Name of a `void* (*)()` function, such as eglGetCurrentContext.
/// @return Its result, or null if the library, the symbol or a context is missing.
static void* queryCurrentContext(const char* libraryName, const char* symbol) noexcept {
    // RTLD_NOLOAD: a library that is not loaded cannot own the current context.
    const DlHandle library{dlopen(libraryName, RTLD_LAZY | RTLD_NOLOAD)};
    if (!library) {
        return nullptr;
    }
    using Query = void* (*)();
    // POSIX makes the dlsym() result convertible to a function pointer.
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast): see above.
    const auto query = reinterpret_cast<Query>(dlsym(library.get(), symbol));
    return query != nullptr ? query() : nullptr;
}

/// Resolves @p name in @p library as a function pointer of type @p Function (or null).
/// @tparam Function Function pointer type of the symbol; it is not checked against the library.
template <typename Function>
static Function lookupSymbol(void* library, const char* name) noexcept {
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast): see queryCurrentContext.
    return reinterpret_cast<Function>(dlsym(library, name));
}

/// Whether @p display is, or can be made, an initialized EGL display.
/// @param[in] library Handle of libEGL, which provides eglInitialize.
/// @param[in] display A display, possibly EGL_NO_DISPLAY (never usable).
static bool canInitializeDisplay(void* library, EGLDisplay display) noexcept {
    using Initialize = EGLBoolean (*)(EGLDisplay, EGLint*, EGLint*);
    const auto initialize = lookupSymbol<Initialize>(library, "eglInitialize");
    // Initializing an already initialized display is a no-op, so one used by VTK is left alone.
    return display != EGL_NO_DISPLAY && initialize != nullptr &&
           initialize(display, nullptr, nullptr) == EGL_TRUE;
}

// --- Public queries (gl_context.hpp) ---

std::optional<GlContext> currentGlContext(GlBackend requested) noexcept {
    if (requested != GlBackend::GLX) {
        if (void* handle = queryCurrentContext("libEGL.so.1", "eglGetCurrentContext")) {
            return GlContext{GlBackend::EGL, handle};
        }
    }
    if (requested != GlBackend::EGL) {
        for (const char* name : {"libGLX.so.0", "libGL.so.1"}) {
            if (void* handle = queryCurrentContext(name, "glXGetCurrentContext")) {
                return GlContext{GlBackend::GLX, handle};
            }
        }
    }
    return std::nullopt;
}

bool offscreenEglAvailable() noexcept {
    // Deliberately never dlclose()d: VTK loads the same library next.
    void* const library = dlopen("libEGL.so.1", RTLD_LAZY);
    if (library == nullptr) {
        return false;
    }
    using GetProcAddress = __eglMustCastToProperFunctionPointerType (*)(const char*);
    const auto getProcAddress = lookupSymbol<GetProcAddress>(library, "eglGetProcAddress");
    if (getProcAddress != nullptr) {
        // Mirrors VTK's device selection: enumerate the devices, then use the platform display.
        // The extension entry points come from eglGetProcAddress() as a generic function type.
        // NOLINTBEGIN(cppcoreguidelines-pro-type-reinterpret-cast): see above.
        const auto queryDevices =
            reinterpret_cast<PFNEGLQUERYDEVICESEXTPROC>(getProcAddress("eglQueryDevicesEXT"));
        const auto platformDisplay = reinterpret_cast<PFNEGLGETPLATFORMDISPLAYEXTPROC>(
            getProcAddress("eglGetPlatformDisplayEXT"));
        // NOLINTEND(cppcoreguidelines-pro-type-reinterpret-cast)
        if (queryDevices != nullptr && platformDisplay != nullptr) {
            std::array<EGLDeviceEXT, 16> devices{};
            EGLint count = 0;
            if (queryDevices(static_cast<EGLint>(devices.size()), devices.data(), &count) ==
                EGL_TRUE) {
                for (EGLint index = 0; index < count; ++index) {
                    if (canInitializeDisplay(
                            library, platformDisplay(EGL_PLATFORM_DEVICE_EXT,
                                                     devices.at(static_cast<std::size_t>(index)),
                                                     nullptr))) {
                        return true;
                    }
                }
            }
        }
    }
    using GetDisplay = EGLDisplay (*)(EGLNativeDisplayType);
    const auto getDisplay = lookupSymbol<GetDisplay>(library, "eglGetDisplay");
    return getDisplay != nullptr && canInitializeDisplay(library, getDisplay(EGL_DEFAULT_DISPLAY));
}

} // namespace solid::internal
