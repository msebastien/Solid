// Private: the only place where f3d exceptions are translated into libsolid ones.
//
// Every call into f3d that can throw must go through callF3d(), so that callers never see an
// f3d exception and the public API throws Error, OptionError or ContextError only.

#pragma once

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

/// Runs @p function and translates every f3d exception into a libsolid one.
///
/// The message is prefixed with @p operation. The mapping is: option errors to OptionError,
/// graphics library and window errors to ContextError, any other f3d::exception to Error.
/// @return The result of @p function.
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
