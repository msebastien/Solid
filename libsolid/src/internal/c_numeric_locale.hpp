#pragma once

/// @cond INTERNAL
/// @file c_numeric_locale.hpp
/// @brief Private: scoped thread-local "C" numeric locale for calls into f3d.
/// @internal
///
/// Maintenance contract: every call into f3d that parses or formats a number must hold a
/// CNumericLocale, otherwise a host locale with a decimal comma corrupts options, colors and
/// vectors. Grep for `CNumericLocale` to see the call sites, and add one next to any new f3d call
/// that handles numbers.

#include "solid/errors.hpp"

#include <clocale>

// NOLINTNEXTLINE(modernize-deprecated-headers): the POSIX locale_t API is not in <clocale>.
#include <locale.h>

namespace solid::internal {

/// @brief Forces LC_NUMERIC to "C" on the calling thread during its lifetime.
/// @internal
///
/// f3d formats and parses numbers with the current locale, while GTK and Qt install the
/// user's locale, which may use a decimal comma. setlocale() is process-wide and not
/// thread-safe, hence the thread-local uselocale().
///
/// Invariants: `locale_` is owned and freed by the destructor; `previous_` is the locale of the
/// calling thread to put back. Guards of one thread nest correctly (last in, first out), and
/// only that thread's locale is touched: other threads are unaffected.
/// @note The object must be destroyed on the thread that created it, which holds as long as it
///       is a local variable. It is neither copyable nor movable for that reason.
/// @throws Error (from the constructor) if the locale cannot be created.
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
    locale_t locale_{};   ///< The "C" numeric locale, owned.
    locale_t previous_{}; ///< The locale of the thread before, put back by the destructor.
};

} // namespace solid::internal

/// @endcond
