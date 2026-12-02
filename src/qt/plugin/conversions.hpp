#pragma once

/// @file conversions.hpp
/// @brief Pure conversions between Qt values and libsolid values (no Qt Quick, no threads).

#include "solid/types.hpp"

#include <QtCore/QString>
#include <QtCore/QVariant>
#include <expected>
#include <filesystem>
#include <optional>

namespace solid::qt {

/// @brief Result of toOptionValue(): the value, nothing to unset the option, or an error
///        message.
using OptionResult = std::expected<std::optional<solid::OptionValue>, QString>;

/// @brief Result of toLightState(): the light parameters, or an error message.
using LightResult = std::expected<solid::LightState, QString>;

/// @brief Converts a value coming from QML or from a binding to an engine option value.
///
/// The rules are those of the Python binding of libsolid:
/// - an invalid variant (JavaScript `undefined`) or a null one (`null`, `None`) unsets the option;
/// - a boolean is tested before any integer;
/// - an integer that fits an `int` is an `int`, a larger one becomes a `double`;
/// - a floating point number is a `double` and never becomes an integer;
/// - a string (or a `url`, as a local path when it is a local file) is a `std::string`;
/// - a list is a list of integers if it is not empty and every element is an integer that fits
///   an `int`, else a list of doubles when every element is a number. Booleans, strings and
///   nested containers are rejected.
/// A `QJSValue` is converted to a variant first.
/// @param[in] value The value to convert.
/// @return The option value, an empty optional to unset the option, or the reason why @p value
///         is not a valid option value.
[[nodiscard]] OptionResult toOptionValue(const QVariant& value);

/// @brief Converts a map to the parameters of a light.
///
/// Recognized keys, each optional (the default of solid::LightState applies): `type` (the
/// integer value of SolidView::LightType, or its name: "Headlight", "CameraLight",
/// "SceneLight"), `position`, `direction` and `color` (lists of 3 numbers), `positional`,
/// `enabled` (booleans) and `intensity` (a number). An unknown key is an error.
/// @param[in] map The parameters, as given by QML.
/// @return The light parameters, or the reason why @p map is invalid. Values are not range
///         checked here: libsolid does it when the light is added.
[[nodiscard]] LightResult toLightState(const QVariantMap& map);

/// @brief The properties of a loaded model as a map: `path` (string), `numberOfFiles`,
///        `numberOfActors`, `numberOfPoints` and `numberOfCells` (numbers).
/// @param[in] info The loaded model.
[[nodiscard]] QVariantMap toVariantMap(const solid::ModelInfo& info);

/// @brief A file system path as the string seen by users (the local 8 bit encoding is honored).
/// @param[in] path Any path; the bytes that the encoding cannot hold are replaced.
[[nodiscard]] QString toQString(const std::filesystem::path& path);

/// @brief A path given by QML: a plain local path, or a `file:` URL.
/// @param[in] text The path or URL.
/// @return The path, empty if @p text is empty.
[[nodiscard]] std::filesystem::path toPath(const QString& text);

} // namespace solid::qt
