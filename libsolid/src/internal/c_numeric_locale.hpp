// Private: scoped thread-local "C" numeric locale for calls into f3d.
//
// Every call into f3d that parses or formats a number must hold a CNumericLocale, otherwise
// a host locale with a decimal comma corrupts options, colors and vectors.

#pragma once

#include "solid/errors.hpp"

#include <clocale>

// NOLINTNEXTLINE(modernize-deprecated-headers): the POSIX locale_t API is not in <clocale>.
#include <locale.h>

namespace solid::internal {

/// Forces LC_NUMERIC to "C" on the calling thread during its lifetime.
///
/// f3d formats and parses numbers with the current locale, while GTK and Qt install the
/// user's locale, which may use a decimal comma. setlocale() is process-wide and not
/// thread-safe, hence the thread-local uselocale(). The object must be destroyed on the
/// thread that created it.
/// @throws Error if the locale cannot be created.
class CNumericLocale {
public:
    CNumericLocale() {
        const locale_t base = duplocale(uselocale(locale_t{}));
        if (base == locale_t{}) {
            throw Error("unable to duplicate the thread locale");
        }
        // newlocale() consumes `base` on success only: free it on failure.
        locale_ = newlocale(LC_NUMERIC_MASK, "C", base);
        if (locale_ == locale_t{}) {
            freelocale(base);
            throw Error("unable to create a C numeric locale");
        }
        previous_ = uselocale(locale_);
    }

    ~CNumericLocale() {
        uselocale(previous_);
        freelocale(locale_);
    }

    CNumericLocale(const CNumericLocale&) = delete;
    CNumericLocale& operator=(const CNumericLocale&) = delete;
    CNumericLocale(CNumericLocale&&) = delete;
    CNumericLocale& operator=(CNumericLocale&&) = delete;

private:
    locale_t locale_{};
    locale_t previous_{};
};

} // namespace solid::internal
