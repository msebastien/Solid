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

/// Result of toOptionValue(): the value, nothing to unset the option, or an error message.
using OptionResult = std::expected<std::optional<solid::OptionValue>, QString>;

/// Result of toLightState().
using LightResult = std::expected<solid::LightState, QString>;

/// Converts a value coming from QML or from a binding to an engine option value.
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
[[nodiscard]] OptionResult toOptionValue(const QVariant& value);

/// Converts a map to the parameters of a light.
///
/// Recognized keys, each optional (the default of solid::LightState applies): `type` (the
/// integer value of SolidView::LightType, or its name: "Headlight", "CameraLight",
/// "SceneLight"), `position`, `direction` and `color` (lists of 3 numbers), `positional`,
/// `enabled` (booleans) and `intensity` (a number). An unknown key is an error.
[[nodiscard]] LightResult toLightState(const QVariantMap& map);

/// The properties of a loaded model as a map: `path` (string), `numberOfFiles`,
/// `numberOfActors`, `numberOfPoints` and `numberOfCells` (numbers).
[[nodiscard]] QVariantMap toVariantMap(const solid::ModelInfo& info);

/// A file system path as the string seen by users (the local 8 bit encoding is honored).
[[nodiscard]] QString toQString(const std::filesystem::path& path);

/// A path given by QML: a plain local path, or a `file:` URL. Empty if @p text is empty.
[[nodiscard]] std::filesystem::path toPath(const QString& text);

} // namespace solid::qt
