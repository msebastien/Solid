#pragma once

/// @file types.hpp
/// @brief Plain value types shared by the libsolid public API.
///
/// Every type is a regular value type: copyable, free of hidden state and safe to share between
/// threads once constructed (concurrent reads only). None of them exposes an f3d type.

#include <array>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <variant>
#include <vector>

namespace solid {

// --- Geometry and color ---

/// @brief A 3D point or vector (x, y, z) in world coordinates, in model units.
using Vec3 = std::array<double, 3>;

/// @brief A linear (not gamma-encoded) RGB color with components in [0, 1].
using Color = std::array<double, 3>;

// --- Engine configuration ---

/// @brief OpenGL context flavor of an externally owned context.
enum class GlBackend : std::uint8_t {
    Auto, ///< Probe EGL first, then GLX.
    EGL,  ///< EGL only.
    GLX   ///< GLX only.
};

/// @brief Verbosity of the underlying f3d log.
enum class LogLevel : std::uint8_t {
    Debug,   ///< Everything, including debug traces.
    Info,    ///< Informational messages and above.
    Warning, ///< Warnings and errors.
    Error,   ///< Errors only.
    Quiet    ///< No output.
};

/// @brief How the HDRI environment is drawn behind the model.
enum class Skybox : std::uint8_t {
    Disabled, ///< The background color is shown instead of the HDRI.
    Enabled,  ///< The HDRI is drawn as is.
    Blurred   ///< The HDRI is drawn blurred.
};

/// @brief Anti-aliasing technique.
enum class Antialiasing : std::uint8_t {
    None, ///< No anti-aliasing.
    Fxaa, ///< Fast approximate anti-aliasing (post-processing).
    Ssaa, ///< Super-sampling anti-aliasing.
    Taa   ///< Temporal anti-aliasing.
};

// --- Model and format information ---

/// @brief Information about the loaded model.
struct ModelInfo {
    std::filesystem::path path;      ///< Absolute path of the model file.
    int numberOfFiles = 0;           ///< Number of files in the scene.
    int numberOfActors = 0;          ///< Number of actors in the scene.
    std::int64_t numberOfPoints = 0; ///< Total number of points.
    std::int64_t numberOfCells = 0;  ///< Total number of cells.

    /// @brief Member-wise comparison.
    bool operator==(const ModelInfo&) const = default;
};

/// @brief An 8-bit RGBA image whose first row is the top of the picture.
///
/// @note Pixels are not premultiplied by alpha.
struct Image {
    static constexpr std::size_t channels = 4; ///< Bytes per pixel.

    int width = 0;                    ///< Width in pixels.
    int height = 0;                   ///< Height in pixels.
    std::vector<std::uint8_t> pixels; ///< Tightly packed, width * height * channels bytes.

    /// @brief Member-wise comparison.
    bool operator==(const Image&) const = default;
};

/// @brief One file format that can be loaded.
struct FormatInfo {
    std::string name;                    ///< Short reader name.
    std::string description;             ///< Human readable description.
    std::vector<std::string> extensions; ///< Extensions without the leading dot.
    std::vector<std::string> mimeTypes;  ///< Associated MIME types.
};

/// @brief Versions and plugins of the running libraries.
struct LibraryInfo {
    std::string solidVersion;         ///< libsolid version.
    std::string f3dVersion;           ///< libf3d version.
    std::string vtkVersion;           ///< VTK version.
    std::vector<std::string> plugins; ///< Names of the plugins providing readers.
};

// --- Generic options ---

/// @brief Value of a generic engine option.
///
/// The alternative held must match the OptionType of the option, except that an `int` is
/// accepted wherever a `double` is expected.
using OptionValue =
    std::variant<bool, int, double, std::string, std::vector<double>, std::vector<int>>;

/// @brief Declared type of a generic engine option, as reported by f3d.
enum class OptionType : std::uint8_t {
    Bool,         ///< bool.
    Int,          ///< int.
    Double,       ///< double.
    Ratio,        ///< double expressed as a ratio.
    String,       ///< std::string.
    Path,         ///< std::string holding a file path.
    Color,        ///< std::vector<double> of 3 components.
    Direction,    ///< std::vector<double> of 3 components, not all zero.
    Colormap,     ///< std::vector<double>, flat (value, red, green, blue) tuples.
    Transform2D,  ///< std::vector<double>, the 9 components of a 3x3 matrix.
    DoubleVector, ///< std::vector<double>.
    IntVector     ///< std::vector<int>.
};

/// @brief Suggested numeric range of an option.
///
/// @note A hint for user interfaces: it is not enforced when the option is set.
struct RangeDomain {
    OptionValue minimum;   ///< Lower bound.
    OptionValue maximum;   ///< Upper bound.
    OptionValue increment; ///< Suggested step.
};

/// @brief Domain of an option holding an index.
struct IndexDomain {
    std::optional<unsigned int> maximum; ///< Largest valid index, if known.
};

/// @brief Metadata of a generic option.
///
/// At most one of #range, #enumeration and #index is set.
struct OptionDescription {
    std::string name;                                    ///< Option name, as known to f3d.
    OptionType type = OptionType::Bool;                  ///< Declared type.
    bool optional = false;                               ///< Whether the option may be unset.
    std::optional<RangeDomain> range;                    ///< Numeric range (a hint).
    std::optional<std::vector<OptionValue>> enumeration; ///< Allowed values (enforced).
    std::optional<IndexDomain> index;                    ///< Index domain.
};

// --- Lights ---

/// @brief Reference frame of a light.
enum class LightType : std::uint8_t {
    Headlight,   ///< Follows the camera and shines along its view direction.
    CameraLight, ///< Position and direction are expressed in the camera frame.
    SceneLight   ///< Position and direction are expressed in world coordinates.
};

/// @brief Parameters of a light added on top of the model (or default) lighting.
struct LightState {
    LightType type = LightType::SceneLight; ///< Reference frame of the light.
    Vec3 position{0.0, 0.0, 0.0};           ///< Position, used by positional lights.
    Color color{1.0, 1.0, 1.0};             ///< RGB color.
    Vec3 direction{1.0, 0.0, 0.0};          ///< Direction, used by directional lights.
    bool positional = false;                ///< Positional rather than directional.
    double intensity = 1.0;                 ///< Non-negative, scaled by the global intensity.
    bool enabled = true;                    ///< Whether the light is switched on.

    /// @brief Member-wise comparison.
    bool operator==(const LightState&) const = default;
};

/// @brief Stable identifier of a libsolid light. It never denotes a position in the scene.
using LightId = std::uint32_t;

/// @brief A light together with its identifier.
struct Light {
    LightId id = 0;   ///< Stable identifier, never 0 for an added light.
    LightState state; ///< Light parameters.

    /// @brief Member-wise comparison.
    bool operator==(const Light&) const = default;
};

} // namespace solid
