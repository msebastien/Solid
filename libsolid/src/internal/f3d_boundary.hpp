#pragma once

/// @cond INTERNAL
/// @file f3d_boundary.hpp
/// @brief Private: the only place where f3d exceptions are translated into libsolid ones.
/// @internal
///
/// Maintenance contract: every call into f3d that can throw must go through callF3d(), so that
/// callers never see an f3d exception and the public API throws Error, OptionError or
/// ContextError only. A new f3d exception type is mapped here, and nowhere else.

#include "solid/errors.hpp"

#include <f3d/context.h>
#include <f3d/engine.h>
#include <f3d/exception.h>
#include <f3d/options.h>
#include <f3d/types.h>

#include <format>
#include <string_view>
#include <utility>

namespace solid::internal {

/// @brief Runs @p function and translates every f3d exception into a libsolid one.
/// @internal
///
/// The mapping is: option errors to OptionError, graphics library and window errors to
/// ContextError, any other f3d::exception to Error. An exception that is not an
/// f3d::exception, for example std::bad_alloc, passes through unchanged. Nothing is caught
/// when @p function returns normally, so the cost on the success path is nil.
/// @tparam Function Callable taking no argument. Its return type is forwarded as is.
/// @param[in] operation Short description of the step, which prefixes the message ("render").
///            It is only read during the call.
/// @param[in] function The code calling into f3d.
/// @return The result of @p function.
/// @throws OptionError, ContextError, Error as described above.
template <typename Function>
decltype(auto) callF3d(std::string_view operation, Function&& function) {
    const auto describe = [operation](const f3d::exception& error) {
        return std::format("{}: {}", operation, error.what());
    };
    try {
        return std::forward<Function>(function)();
    } catch (const f3d::options::inexistent_exception& error) {
        throw OptionError(describe(error));
    } catch (const f3d::options::incompatible_exception& error) {
        throw OptionError(describe(error));
    } catch (const f3d::options::parsing_exception& error) {
        throw OptionError(describe(error));
    } catch (const f3d::options::no_value_exception& error) {
        throw OptionError(describe(error));
    } catch (const f3d::type_construction_exception& error) {
        throw OptionError(describe(error));
    } catch (const f3d::context::loading_exception& error) {
        throw ContextError(describe(error));
    } catch (const f3d::context::symbol_exception& error) {
        throw ContextError(describe(error));
    } catch (const f3d::engine::no_window_exception& error) {
        throw ContextError(describe(error));
    } catch (const f3d::exception& error) {
        throw Error(describe(error));
    }
}

} // namespace solid::internal

/// @endcond
