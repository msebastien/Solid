// Per-Display X error trap, see x_error_trap.hpp. libX11 is resolved at run time.

#include "internal/x_error_trap.hpp"

#include "internal/dl_library.hpp"

// Xlibint.h is Xlib's header for extension libraries: it declares XESetWireToError(). It also
// defines min and max as macros.
#include <X11/Xlibint.h>
#undef min
#undef max

namespace solid::internal {

/// Written by the hook, which runs inside Xlib on the thread using the connection.
// NOLINTNEXTLINE(cppcoreguidelines-avoid-non-const-global-variables): the hook has no argument.
static thread_local int solidTrappedXError = 0;

/// XESetWireToError() hook. Returning False tells Xlib that the error needs no further
/// handling: the process-wide handler is not called.
static Bool recordSolidXError(Display* /*display*/, XErrorEvent* event, xError* /*wire*/) {
    solidTrappedXError = event->error_code;
    return False;
}

bool trapXErrors(_XDisplay* display) noexcept {
    // RTLD_NOLOAD: a caller holding a Display has loaded libX11.
    const DlHandle library{dlopen("libX11.so.6", RTLD_LAZY | RTLD_NOLOAD)};
    if (!library || display == nullptr) {
        return false;
    }
    const auto setWireToError =
        lookupSymbol<decltype(&::XESetWireToError)>(library.get(), "XESetWireToError");
    if (setWireToError == nullptr) {
        return false;
    }
    constexpr int errorCodes = 256; // the error code of the X protocol is one byte
    for (int code = 0; code < errorCodes; ++code) {
        setWireToError(display, code, &recordSolidXError);
    }
    return true;
}

int takeTrappedXError() noexcept {
    const int error = solidTrappedXError;
    solidTrappedXError = 0;
    return error;
}

} // namespace solid::internal
