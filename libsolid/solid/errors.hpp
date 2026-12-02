#pragma once

/// @file errors.hpp
/// @brief Exception types and the error value returned when a model cannot be loaded.
///
/// Programming and environment errors are reported by exceptions derived from Error. A model
/// that cannot be loaded is an expected outcome and is returned by value as a Result.

#include "solid/export.hpp"

#include <cstdint>
#include <expected>
#include <stdexcept>
#include <string>
#include <string_view>

namespace solid {

/// Base class of every exception thrown by libsolid.
class SOLID_EXPORT Error : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

/// No usable OpenGL context exists, or the rendering context could not be created.
class SOLID_EXPORT ContextError : public Error {
public:
    using Error::Error;
};

/// An option is unknown, or its value has the wrong type or lies outside its domain.
class SOLID_EXPORT OptionError : public Error {
public:
    using Error::Error;
};

/// Reason why a model could not be loaded.
enum class LoadErrorKind : std::uint8_t {
    NotFound,           ///< The path is not a readable regular file. The scene is untouched.
    UnsupportedFormat,  ///< Unknown extension. The scene is untouched.
    UnsupportedContent, ///< The content does not match the extension. The scene is untouched.
    ReaderFailed,       ///< The reader failed. The previous model, if any, was reloaded.
    ModelCleared        ///< The reader failed and the previous model could not be reloaded.
};

/// Name of an enumerator, for logs and messages ("Unknown" for an out-of-range value).
[[nodiscard]] constexpr std::string_view toString(LoadErrorKind kind) noexcept {
    switch (kind) {
    case LoadErrorKind::NotFound:
        return "NotFound";
    case LoadErrorKind::UnsupportedFormat:
        return "UnsupportedFormat";
    case LoadErrorKind::UnsupportedContent:
        return "UnsupportedContent";
    case LoadErrorKind::ReaderFailed:
        return "ReaderFailed";
    case LoadErrorKind::ModelCleared:
        return "ModelCleared";
    }
    return "Unknown";
}

/// A model loading failure, returned by value inside a Result.
struct LoadError {
    LoadErrorKind kind = LoadErrorKind::ReaderFailed; ///< Failure category.
    std::string message;                              ///< Details for the user or the log.

    /// Member-wise comparison.
    bool operator==(const LoadError&) const = default;
};

/// Either a value of type @p T or a LoadError.
template <typename T> using Result = std::expected<T, LoadError>;

} // namespace solid
