#pragma once

/// @file render_settings.hpp
/// @brief Typed and generic access to the rendering options and lights of an Engine.
///
/// Option names are those of f3d, e.g. "render.grid.enable". Typed accessors cover the options
/// the GUIs use; the generic bridge reaches the others.

#include "solid/export.hpp"
#include "solid/types.hpp"

#include <cstddef>
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace solid {

namespace internal {
/// @cond INTERNAL
/// Opaque here: defined in the private header internal/engine_core.hpp, never installed.
struct EngineCore;
/// @endcond
} // namespace internal

/// Rendering settings of an Engine, obtained through Engine::settings().
///
/// Changes take effect at the next rendered frame. Every value set through this class is
/// recorded in the SceneModel of the engine. All setters throw OptionError on an invalid
/// value.
///
/// Thread safety: not thread-safe. It is confined to the thread of its Engine. A
/// RenderSettings is neither copyable nor movable and is valid as long as its Engine.
class SOLID_EXPORT RenderSettings {
public:
    RenderSettings(const RenderSettings&) = delete;
    RenderSettings& operator=(const RenderSettings&) = delete;
    RenderSettings(RenderSettings&&) = delete;
    RenderSettings& operator=(RenderSettings&&) = delete;
    ~RenderSettings() = default;

    /// @name Typed settings
    /// @{

    /// Environment image (render.hdri.file). Empty when unset.
    [[nodiscard]] std::optional<std::filesystem::path> hdriFile() const;
    /// Sets the environment image or, with an empty optional, unsets it.
    void setHdriFile(const std::optional<std::filesystem::path>& file);

    /// Whether the HDRI lights the model (render.hdri.ambient).
    [[nodiscard]] bool hdriAmbient() const;
    /// @copydoc hdriAmbient
    void setHdriAmbient(bool enabled);

    /// How the HDRI is drawn as background (render.background.skybox).
    [[nodiscard]] Skybox skybox() const;
    /// @copydoc skybox
    void setSkybox(Skybox mode);

    /// Background color (render.background.color).
    [[nodiscard]] Color backgroundColor() const;
    /// @copydoc backgroundColor
    void setBackgroundColor(const Color& color);

    /// Global light intensity (render.light.intensity). It scales every light, including
    /// those added by libsolid; 0 switches all of them off.
    [[nodiscard]] double lightIntensity() const;
    /// @copydoc lightIntensity
    /// @throws OptionError if @p intensity is negative.
    void setLightIntensity(double intensity);

    /// Tone mapping (render.effect.tone_mapping). On by default in libsolid.
    [[nodiscard]] bool toneMapping() const;
    /// @copydoc toneMapping
    void setToneMapping(bool enabled);

    /// Anti-aliasing technique (render.effect.antialiasing.mode). FXAA by default in libsolid.
    [[nodiscard]] Antialiasing antialiasing() const;
    /// @copydoc antialiasing
    void setAntialiasing(Antialiasing mode);

    /// Ambient occlusion (render.effect.ambient_occlusion).
    [[nodiscard]] bool ambientOcclusion() const;
    /// @copydoc ambientOcclusion
    void setAmbientOcclusion(bool enabled);

    /// Ground grid (render.grid.enable).
    [[nodiscard]] bool grid() const;
    /// @copydoc grid
    void setGrid(bool enabled);

    /// Edge display (render.show_edges). Empty when unset, in which case the model decides.
    [[nodiscard]] std::optional<bool> edges() const;
    /// Sets the edge display or, with an empty optional, unsets it. Unsetting a value that was
    /// set renders one frame (f3d keeps the last state of a removed boolean option otherwise),
    /// so the OpenGL context must be current unless the engine is headless.
    void setEdges(std::optional<bool> enabled);

    /// World up direction (scene.up_direction), +Y by default.
    [[nodiscard]] Vec3 upDirection() const;
    /// Sets the world up direction. For a loaded model, the camera is reset to the front view
    /// (which renders one frame). @throws OptionError if @p direction is null.
    void setUpDirection(const Vec3& direction);
    /// @}

    /// @name Generic option bridge
    /// The names are those of f3d. An unknown name throws OptionError with a suggestion.
    /// @{

    /// Value of an option, or an empty optional if an optional option is unset.
    [[nodiscard]] std::optional<OptionValue> get(std::string_view name) const;

    /// Sets an option, or unsets an optional option when @p value is empty.
    /// Integers are accepted for floating point options. A value that f3d would accept but
    /// that is meaningless (non-finite number, null direction) is rejected.
    /// @throws OptionError on an unknown name, a mismatching type or a value outside the
    ///         enumeration of the option.
    void set(std::string_view name, const std::optional<OptionValue>& value);

    /// Value formatted as text (colors, directions...), independently of the process locale.
    /// Empty if an optional option is unset.
    [[nodiscard]] std::optional<std::string> getString(std::string_view name) const;

    /// Parses @p value, independently of the process locale, and sets the option like set().
    void setString(std::string_view name, std::string_view value);

    /// Type and domain of an option.
    [[nodiscard]] OptionDescription describe(std::string_view name) const;

    /// All option names.
    [[nodiscard]] static std::vector<std::string> names();
    /// @}

    /// @name Lights
    /// libsolid lights are added on top of the lights of the model, or of the default light
    /// kit when the model has none. Identifiers are stable across model changes.
    /// @{

    /// Adds a light.
    /// @param state Light parameters.
    /// @param id Forces the identifier, which must be non-zero and unused. By default, the
    ///        next free one is assigned.
    /// @return The identifier of the light.
    /// @throws OptionError if a value of @p state is not finite or the intensity is negative.
    /// @throws Error if @p id is zero or already used.
    LightId addLight(const LightState& state, std::optional<LightId> id = std::nullopt);

    /// Replaces the parameters of a light.
    /// @throws OptionError if a value of @p state is not finite or the intensity is negative.
    /// @throws Error if @p id is unknown.
    void updateLight(LightId id, const LightState& state);

    /// Removes a light.
    /// @throws Error if @p id is unknown.
    void removeLight(LightId id);

    /// Removes every libsolid light.
    void removeAllLights();

    /// Number of libsolid lights.
    [[nodiscard]] std::size_t lightCount() const noexcept;
    /// The libsolid lights, in insertion order.
    [[nodiscard]] std::vector<Light> lights() const;
    /// @}

private:
    friend class Engine;
    explicit RenderSettings(internal::EngineCore& core) noexcept : core_(core) {}

    internal::EngineCore& core_; ///< Owned by the Engine, which outlives this object.
};

} // namespace solid
