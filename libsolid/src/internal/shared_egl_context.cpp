// EGL implementation of SharedGlContext. libEGL is resolved at run time (see dl_library.hpp).

#include "internal/dl_library.hpp"
#include "internal/shared_gl_context.hpp"

#include "solid/errors.hpp"

#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <format>
#include <string_view>
#include <vector>

namespace solid::internal {

/// The libEGL functions needed, resolved from the copy the toolkit has loaded.
struct SharedEglEntryPoints {
    // RTLD_NOLOAD: without a loaded libEGL there is no current context to share with.
    DlHandle library{dlopen("libEGL.so.1", RTLD_LAZY | RTLD_NOLOAD)};

    decltype(&::eglGetCurrentDisplay) getCurrentDisplay = nullptr;
    decltype(&::eglGetCurrentContext) getCurrentContext = nullptr;
    decltype(&::eglQueryContext) queryContext = nullptr;
    decltype(&::eglQueryString) queryString = nullptr;
    decltype(&::eglBindAPI) bindApi = nullptr;
    decltype(&::eglCreateContext) createContext = nullptr;
    decltype(&::eglDestroyContext) destroyContext = nullptr;
    decltype(&::eglMakeCurrent) makeCurrent = nullptr;
    decltype(&::eglReleaseThread) releaseThread = nullptr;
    decltype(&::eglGetError) getError = nullptr;
    decltype(&::eglGetProcAddress) getProcAddress = nullptr;

    SharedEglEntryPoints() {
        if (!library) {
            throw ContextError("libEGL is not loaded: no EGL context can be current");
        }
        resolve(getCurrentDisplay, "eglGetCurrentDisplay");
        resolve(getCurrentContext, "eglGetCurrentContext");
        resolve(queryContext, "eglQueryContext");
        resolve(queryString, "eglQueryString");
        resolve(bindApi, "eglBindAPI");
        resolve(createContext, "eglCreateContext");
        resolve(destroyContext, "eglDestroyContext");
        resolve(makeCurrent, "eglMakeCurrent");
        resolve(releaseThread, "eglReleaseThread");
        resolve(getError, "eglGetError");
        resolve(getProcAddress, "eglGetProcAddress");
    }

private:
    template <typename Function> void resolve(Function& target, const char* name) {
        target = requireSymbol<Function>(library.get(), name);
    }
};

/// Whether the space separated extension list of @p display contains @p name.
static bool hasEglExtension(const SharedEglEntryPoints& egl, EGLDisplay display,
                            std::string_view name) noexcept {
    const char* const all = egl.queryString(display, EGL_EXTENSIONS);
    std::string_view rest = all != nullptr ? all : "";
    while (!rest.empty()) {
        const auto end = rest.find(' ');
        if (rest.substr(0, end) == name) {
            return true;
        }
        rest.remove_prefix(end == std::string_view::npos ? rest.size() : end + 1);
    }
    return false;
}

class SharedEglContext final : public SharedGlContext {
public:
    SharedEglContext(std::unique_ptr<SharedEglEntryPoints> egl, GlContextProbe toolkit,
                     EGLDisplay display) noexcept
        : SharedGlContext(toolkit), egl_(std::move(egl)), display_(display) {}

    ~SharedEglContext() override {
        if (context_ != EGL_NO_CONTEXT) {
            SharedEglContext::doneCurrent();
            egl_->destroyContext(display_, context_);
        }
    }

    SharedEglContext(const SharedEglContext&) = delete;
    SharedEglContext& operator=(const SharedEglContext&) = delete;
    SharedEglContext(SharedEglContext&&) = delete;
    SharedEglContext& operator=(SharedEglContext&&) = delete;

    /// Creates the context; called once, before any other function.
    /// @param[in] share The toolkit context.
    /// @param[in] wanted Attributes of the new context.
    /// @throws ContextError on failure.
    void create(EGLContext share, const GlContextAttributes& wanted) {
        std::vector<EGLint> list{EGL_CONTEXT_MAJOR_VERSION,
                                 wanted.major,
                                 EGL_CONTEXT_MINOR_VERSION,
                                 wanted.minor,
                                 EGL_CONTEXT_OPENGL_PROFILE_MASK,
                                 wanted.coreProfile ? EGL_CONTEXT_OPENGL_CORE_PROFILE_BIT
                                                    : EGL_CONTEXT_OPENGL_COMPATIBILITY_PROFILE_BIT};
        // The following exist since EGL 1.5: they are only listed when the toolkit uses them.
        if (wanted.debug) {
            list.insert(list.end(), {EGL_CONTEXT_OPENGL_DEBUG, EGL_TRUE});
        }
        if (wanted.robustAccess) {
            list.insert(list.end(), {EGL_CONTEXT_OPENGL_ROBUST_ACCESS, EGL_TRUE});
        }
        if (wanted.loseContextOnReset) {
            list.insert(list.end(), {EGL_CONTEXT_OPENGL_RESET_NOTIFICATION_STRATEGY,
                                     EGL_LOSE_CONTEXT_ON_RESET});
        }
        list.push_back(EGL_NONE);

        // eglCreateContext() follows the bound API, which is OpenGL: eglGetCurrentContext()
        // returned a desktop OpenGL context for it.
        context_ = egl_->createContext(display_, EGL_NO_CONFIG_KHR, share, list.data());
        if (context_ == EGL_NO_CONTEXT) {
            throw ContextError(
                std::format("cannot create a shared EGL context (0x{:x})", egl_->getError()));
        }
    }

    [[nodiscard]] GlBackend backend() const noexcept override {
        return GlBackend::EGL;
    }

    void makeCurrent() override {
        // The bound API is per thread and a new thread starts with OpenGL ES.
        if (egl_->bindApi(EGL_OPENGL_API) != EGL_TRUE ||
            egl_->makeCurrent(display_, EGL_NO_SURFACE, EGL_NO_SURFACE, context_) != EGL_TRUE) {
            throw ContextError(std::format("cannot make the shared EGL context current (0x{:x})",
                                           egl_->getError()));
        }
    }

    void doneCurrent() noexcept override {
        if (egl_->getCurrentContext() != context_) {
            return;
        }
        egl_->makeCurrent(display_, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
        egl_->releaseThread(); // frees the per-thread state of the EGL driver
    }

    [[nodiscard]] void* procAddress(const char* name) const noexcept override {
        // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast): an opaque code address.
        return reinterpret_cast<void*>(egl_->getProcAddress(name));
    }

private:
    std::unique_ptr<SharedEglEntryPoints> egl_;
    EGLDisplay display_;
    EGLContext context_ = EGL_NO_CONTEXT;
};

std::unique_ptr<SharedGlContext>
createSharedEglContext(const std::optional<GlContextAttributes>& attributes) {
    auto egl = std::make_unique<SharedEglEntryPoints>();
    const EGLDisplay display = egl->getCurrentDisplay();
    const EGLContext share = egl->getCurrentContext();
    if (display == EGL_NO_DISPLAY || share == EGL_NO_CONTEXT) {
        throw ContextError("no current EGL context on this thread");
    }
    EGLint clientType = 0;
    if (egl->queryContext(display, share, EGL_CONTEXT_CLIENT_TYPE, &clientType) != EGL_TRUE ||
        clientType != EGL_OPENGL_API) {
        throw ContextError("the current EGL context is not a desktop OpenGL one (OpenGL ES is "
                           "not supported)");
    }
    if (!hasEglExtension(*egl, display, "EGL_KHR_surfaceless_context") ||
        (!hasEglExtension(*egl, display, "EGL_KHR_no_config_context") &&
         !hasEglExtension(*egl, display, "EGL_MESA_configless_context"))) {
        throw ContextError("the EGL display lacks surfaceless or configless contexts");
    }

    GlContextAttributes wanted;
    if (attributes) {
        wanted = *attributes;
    } else {
        wanted = queryGlContextAttributes([&egl](const char* name) {
            // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast): a code address.
            return reinterpret_cast<void*>(egl->getProcAddress(name));
        });
    }

    const GlContextProbe toolkit{egl->getCurrentContext, share};
    auto context = std::make_unique<SharedEglContext>(std::move(egl), toolkit, display);
    context->create(share, wanted);
    return context;
}

} // namespace solid::internal
