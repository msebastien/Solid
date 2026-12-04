// GLX implementation of SharedGlContext. libGLX and libX11 are resolved at run time (see
// dl_library.hpp).
//
// The context lives on a second connection to the X server. libsolid is loaded after the toolkit
// opened its Display, so it cannot call XInitThreads() for it; a private connection is used by
// one context, hence one thread, at a time instead (see the contract in shared_gl_context.hpp).
// X shares GL objects across connections of one server for direct contexts, which the drivers
// here provide.
//
// A private connection is never closed: it is reused by the next shared context. Closing it
// makes Mesa destroy the screen of that connection, while the toolkit context may still hold
// references to objects created through it; radeonsi then crashes in the toolkit's context
// later on (seen when it is unbound).

#include "internal/dl_library.hpp"
#include "internal/shared_gl_context.hpp"
#include "internal/x_error_trap.hpp"

#include "solid/errors.hpp"

#include <X11/Xlib.h>
// glx.h needs Xlib first.
#include <GL/glx.h>
#include <GL/glxext.h>
#include <algorithm>
#include <array>
#include <format>
#include <mutex>
#include <string_view>
#include <vector>

namespace solid::internal {

/// The libX11 and libGLX functions needed, from the copies the toolkit has loaded.
struct SharedGlxEntryPoints {
    // RTLD_NOLOAD: without them there is no current context to share with.
    DlHandle x11{dlopen("libX11.so.6", RTLD_LAZY | RTLD_NOLOAD)};
    DlHandle glx{dlopen("libGLX.so.0", RTLD_LAZY | RTLD_NOLOAD)};

    decltype(&::XOpenDisplay) openDisplay = nullptr;
    decltype(&::XCloseDisplay) closeDisplay = nullptr;
    decltype(&::XSync) sync = nullptr;
    decltype(&::XFree) free = nullptr;

    decltype(&::glXGetCurrentDisplay) getCurrentDisplay = nullptr;
    GlContextProbe::Query getCurrentContext = nullptr; ///< glXGetCurrentContext, type erased.
    decltype(&::glXQueryContext) queryContext = nullptr;
    decltype(&::glXChooseFBConfig) chooseFbConfig = nullptr;
    decltype(&::glXMakeContextCurrent) makeContextCurrent = nullptr;
    decltype(&::glXDestroyContext) destroyContext = nullptr;
    decltype(&::glXGetProcAddressARB) getProcAddress = nullptr;

    SharedGlxEntryPoints() {
        if (!glx) {
            glx.reset(dlopen("libGL.so.1", RTLD_LAZY | RTLD_NOLOAD));
        }
        if (!x11 || !glx) {
            throw ContextError("libX11 or libGLX is not loaded: no GLX context can be current");
        }
        resolve(x11, openDisplay, "XOpenDisplay");
        resolve(x11, closeDisplay, "XCloseDisplay");
        resolve(x11, sync, "XSync");
        resolve(x11, free, "XFree");
        resolve(glx, getCurrentDisplay, "glXGetCurrentDisplay");
        resolve(glx, getCurrentContext, "glXGetCurrentContext");
        resolve(glx, queryContext, "glXQueryContext");
        resolve(glx, chooseFbConfig, "glXChooseFBConfig");
        resolve(glx, makeContextCurrent, "glXMakeContextCurrent");
        resolve(glx, destroyContext, "glXDestroyContext");
        resolve(glx, getProcAddress, "glXGetProcAddressARB");
    }

    /// An OpenGL or GLX function by name, or null.
    template <typename Function> [[nodiscard]] Function glFunction(const char* name) const {
        // NOLINTBEGIN(cppcoreguidelines-pro-type-reinterpret-cast): resolved by name.
        return reinterpret_cast<Function>(getProcAddress(reinterpret_cast<const GLubyte*>(name)));
        // NOLINTEND(cppcoreguidelines-pro-type-reinterpret-cast)
    }

private:
    template <typename Function>
    static void resolve(const DlHandle& library, Function& target, const char* name) {
        target = requireSymbol<Function>(library.get(), name);
    }
};

/// The private connections that no context uses at the moment.
struct SolidXDisplayPool {
    std::mutex mutex; ///< Guards the members, and orders the successive users of a connection.
    std::vector<Display*> idle;
    std::size_t opened = 0; ///< Connections in existence, idle or not.
};

/// Never destroyed, like the connections it holds: a context may be released while the process
/// exits.
static SolidXDisplayPool& solidXDisplayPool() {
    static auto* const pool = new SolidXDisplayPool; // NOLINT(cppcoreguidelines-owning-memory)
    return *pool;
}

/// Puts a private connection back into the pool.
struct SolidXDisplayReturner {
    void operator()(Display* display) const noexcept {
        SolidXDisplayPool& pool = solidXDisplayPool();
        const std::scoped_lock lock(pool.mutex);
        pool.idle.push_back(display); // cannot allocate: reserved when it was opened
    }
};
using SolidXDisplay = std::unique_ptr<Display, SolidXDisplayReturner>;

/// An idle connection to the server named @p server, or a new one with its X errors trapped.
/// @throws ContextError if the connection cannot be opened or trapped.
static SolidXDisplay acquireXDisplay(const SharedGlxEntryPoints& glx, const char* server) {
    SolidXDisplayPool& pool = solidXDisplayPool();
    const std::scoped_lock lock(pool.mutex);
    const auto found = std::ranges::find_if(pool.idle, [server](Display* display) {
        // NOLINTNEXTLINE(cppcoreguidelines-pro-type-cstyle-cast): an Xlib macro.
        return std::string_view{DisplayString(display)} == server;
    });
    if (found != pool.idle.end()) {
        Display* const display = *found;
        pool.idle.erase(found);
        return SolidXDisplay{display};
    }
    pool.idle.reserve(pool.opened + 1);
    Display* const display = glx.openDisplay(server);
    if (display == nullptr) {
        throw ContextError("cannot open a second connection to the X server");
    }
    // Before any request on the connection: an untrapped error would end the process.
    if (!trapXErrors(display)) {
        glx.closeDisplay(display); // no GLX object was ever created through it
        throw ContextError("cannot trap the X errors of the second connection");
    }
    ++pool.opened;
    return SolidXDisplay{display};
}

class SharedGlxContext final : public SharedGlContext {
public:
    SharedGlxContext(std::unique_ptr<SharedGlxEntryPoints> glx, GlContextProbe toolkit,
                     SolidXDisplay display) noexcept
        : SharedGlContext(toolkit), glx_(std::move(glx)), display_(std::move(display)) {}

    ~SharedGlxContext() override {
        if (context_ != nullptr) {
            SharedGlxContext::doneCurrent();
            glx_->destroyContext(display_.get(), context_);
            // Delivers any error to the trap before the connection is reused.
            glx_->sync(display_.get(), False);
        }
    }

    SharedGlxContext(const SharedGlxContext&) = delete;
    SharedGlxContext& operator=(const SharedGlxContext&) = delete;
    SharedGlxContext(SharedGlxContext&&) = delete;
    SharedGlxContext& operator=(SharedGlxContext&&) = delete;

    /// Creates the context on the private connection; called once, before any other function.
    /// @param[in] share The toolkit context.
    /// @param[in] screen Its screen.
    /// @param[in] fbConfigId Identifier of its framebuffer configuration.
    /// @param[in] wanted Attributes of the new context.
    /// @throws ContextError on failure.
    void create(GLXContext share, int screen, int fbConfigId, const GlContextAttributes& wanted) {
        // Mesa still applies the default drawable type (window) when selecting by identifier,
        // which would hide the configuration of a context bound to another kind of drawable.
        const std::array<int, 5> choose{GLX_FBCONFIG_ID, fbConfigId, GLX_DRAWABLE_TYPE,
                                        static_cast<int>(GLX_DONT_CARE), None};
        int count = 0;
        GLXFBConfig* const configs =
            glx_->chooseFbConfig(display_.get(), screen, choose.data(), &count);
        GLXFBConfig config = nullptr;
        if (configs != nullptr) {
            if (count > 0) {
                // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-pointer-arithmetic): count > 0.
                config = configs[0];
            }
            glx_->free(static_cast<void*>(configs));
        }
        if (config == nullptr) {
            throw ContextError(std::format("no GLX framebuffer configuration 0x{:x}", fbConfigId));
        }
        const auto createAttribs =
            glx_->glFunction<PFNGLXCREATECONTEXTATTRIBSARBPROC>("glXCreateContextAttribsARB");
        if (createAttribs == nullptr) {
            throw ContextError("glXCreateContextAttribsARB is not available");
        }
        unsigned int flags = 0;
        if (wanted.debug) {
            flags |= static_cast<unsigned int>(GLX_CONTEXT_DEBUG_BIT_ARB);
        }
        if (wanted.robustAccess) {
            flags |= static_cast<unsigned int>(GLX_CONTEXT_ROBUST_ACCESS_BIT_ARB);
        }
        std::vector<int> list{GLX_CONTEXT_MAJOR_VERSION_ARB,
                              wanted.major,
                              GLX_CONTEXT_MINOR_VERSION_ARB,
                              wanted.minor,
                              GLX_CONTEXT_PROFILE_MASK_ARB,
                              wanted.coreProfile ? GLX_CONTEXT_CORE_PROFILE_BIT_ARB
                                                 : GLX_CONTEXT_COMPATIBILITY_PROFILE_BIT_ARB,
                              GLX_CONTEXT_FLAGS_ARB,
                              static_cast<int>(flags)};
        if (wanted.loseContextOnReset) {
            list.insert(list.end(), {GLX_CONTEXT_RESET_NOTIFICATION_STRATEGY_ARB,
                                     GLX_LOSE_CONTEXT_ON_RESET_ARB});
        }
        list.push_back(None);

        static_cast<void>(takeTrappedXError());
        context_ = createAttribs(display_.get(), config, share, True, list.data());
        glx_->sync(display_.get(), False);
        const int error = takeTrappedXError();
        if (context_ == nullptr || error != 0) {
            throw ContextError(
                std::format("cannot create a shared GLX context (X error {})", error));
        }
    }

    [[nodiscard]] GlBackend backend() const noexcept override {
        return GlBackend::GLX;
    }

    void makeCurrent() override {
        // No drawable: allowed for OpenGL 3.0 and later contexts.
        static_cast<void>(takeTrappedXError());
        const Bool done = glx_->makeContextCurrent(display_.get(), None, None, context_);
        glx_->sync(display_.get(), False);
        const int error = takeTrappedXError();
        if (done != True || error != 0) {
            throw ContextError(
                std::format("cannot make the shared GLX context current (X error {})", error));
        }
    }

    void doneCurrent() noexcept override {
        if (glx_->getCurrentContext() == context_) {
            glx_->makeContextCurrent(display_.get(), None, None, nullptr);
        }
    }

    [[nodiscard]] void* procAddress(const char* name) const noexcept override {
        return glx_->glFunction<void*>(name);
    }

private:
    // Declaration order: the connection is returned before the libraries are released.
    std::unique_ptr<SharedGlxEntryPoints> glx_;
    SolidXDisplay display_;
    GLXContext context_ = nullptr;
};

std::unique_ptr<SharedGlContext>
createSharedGlxContext(const std::optional<GlContextAttributes>& attributes) {
    auto glx = std::make_unique<SharedGlxEntryPoints>();
    Display* const theirs = glx->getCurrentDisplay();
    auto* const share = static_cast<GLXContext>(glx->getCurrentContext());
    if (theirs == nullptr || share == nullptr) {
        throw ContextError("no current GLX context on this thread");
    }
    // Both are answered from the client side: no request is sent on the toolkit's connection.
    int fbConfigId = 0;
    int screen = 0;
    if (glx->queryContext(theirs, share, GLX_FBCONFIG_ID, &fbConfigId) != Success ||
        glx->queryContext(theirs, share, GLX_SCREEN, &screen) != Success) {
        throw ContextError("cannot query the current GLX context");
    }

    GlContextAttributes wanted;
    if (attributes) {
        wanted = *attributes;
    } else {
        wanted = queryGlContextAttributes(
            [&glx](const char* name) { return glx->glFunction<void*>(name); });
    }

    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-cstyle-cast): DisplayString() is an Xlib macro.
    SolidXDisplay display = acquireXDisplay(*glx, DisplayString(theirs));

    const GlContextProbe toolkit{glx->getCurrentContext, share};
    auto context = std::make_unique<SharedGlxContext>(std::move(glx), toolkit, std::move(display));
    context->create(share, screen, fbConfigId, wanted);
    return context;
}

} // namespace solid::internal
