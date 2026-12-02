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

/// @brief Rendering settings of an Engine, obtained through Engine::settings().
///
/// Changes take effect at the next rendered frame. Every value set through this class is
/// recorded in the SceneModel of the engine, so that it survives a loss of the OpenGL context.
/// Values that f3d would accept but that are meaningless (non-finite numbers, a null
/// direction) are rejected before they reach it.
///
/// @note Thread safety: not thread-safe. It is confined to the thread of its Engine.
/// @note Ownership: a RenderSettings is neither copyable nor movable. It is created by its
///       Engine and valid as long as it.
/// @throws OptionError Every setter throws it on an invalid value.
class SOLID_EXPORT RenderSettings {
public:
    RenderSettings(const RenderSettings&) = delete;
    RenderSettings& operator=(const RenderSettings&) = delete;
    RenderSettings(RenderSettings&&) = delete;
    RenderSettings& operator=(RenderSettings&&) = delete;
    ~RenderSettings() = default;

    /// @name Typed settings
    /// Each one maps to the f3d option named in its description.
    /// @{

    /// @brief Environment image (render.hdri.file).
    /// @return The image, or an empty optional when unset.
    [[nodiscard]] std::optional<std::filesystem::path> hdriFile() const;
    /// @brief Sets the environment image or, with an empty optional, unsets it.
    /// @param[in] file Path of the image, or empty to unset it.
    void setHdriFile(const std::optional<std::filesystem::path>& file);

    /// @brief Whether the HDRI lights the model (render.hdri.ambient).
    [[nodiscard]] bool hdriAmbient() const;
    /// @brief Sets whether the HDRI lights the model.
    /// @param[in] enabled true to light the model with the HDRI.
    void setHdriAmbient(bool enabled);

    /// @brief How the HDRI is drawn as background (render.background.skybox).
    [[nodiscard]] Skybox skybox() const;
    /// @brief Sets how the HDRI is drawn as background.
    /// @param[in] mode The skybox mode.
    void setSkybox(Skybox mode);

    /// @brief Background color (render.background.color).
    [[nodiscard]] Color backgroundColor() const;
    /// @brief Sets the background color, shown where no skybox is drawn.
    /// @param[in] color Linear RGB, components expected in [0, 1].
    void setBackgroundColor(const Color& color);

    /// @brief Global light intensity (render.light.intensity).
    ///
    /// It scales every light, including those added by libsolid; 0 switches all of them off.
    [[nodiscard]] double lightIntensity() const;
    /// @brief Sets the global light intensity.
    /// @param[in] intensity Non-negative scale factor.
    /// @throws OptionError if @p intensity is negative or not finite.
    void setLightIntensity(double intensity);

    /// @brief Tone mapping (render.effect.tone_mapping). On by default in libsolid.
    [[nodiscard]] bool toneMapping() const;
    /// @brief Switches tone mapping on or off.
    /// @param[in] enabled true to enable it.
    void setToneMapping(bool enabled);

    /// @brief Anti-aliasing technique (render.effect.antialiasing.mode). FXAA by default in
    ///        libsolid.
    [[nodiscard]] Antialiasing antialiasing() const;
    /// @brief Selects the anti-aliasing technique.
    /// @param[in] mode The technique.
    void setAntialiasing(Antialiasing mode);

    /// @brief Ambient occlusion (render.effect.ambient_occlusion).
    [[nodiscard]] bool ambientOcclusion() const;
    /// @brief Switches ambient occlusion on or off.
    /// @param[in] enabled true to enable it.
    void setAmbientOcclusion(bool enabled);

    /// @brief Ground grid (render.grid.enable).
    [[nodiscard]] bool grid() const;
    /// @brief Shows or hides the ground grid.
    /// @param[in] enabled true to show it.
    void setGrid(bool enabled);

    /// @brief Edge display (render.show_edges).
    /// @return The setting, or an empty optional when unset, in which case the model decides.
    [[nodiscard]] std::optional<bool> edges() const;
    /// @brief Sets the edge display or, with an empty optional, unsets it.
    /// @param[in] enabled true to show the edges, false to hide them, empty to unset.
    /// @note Unsetting a value that was set renders one frame (f3d keeps the last state of a
    ///       removed boolean option otherwise), so the OpenGL context must be current unless
    ///       the engine is headless.
    void setEdges(std::optional<bool> enabled);

    /// @brief World up direction (scene.up_direction), +Y by default.
    [[nodiscard]] Vec3 upDirection() const;
    /// @brief Sets the world up direction.
    ///
    /// For a loaded model, the camera is reset to the front view, which renders one frame.
    /// @param[in] direction Direction in world coordinates; it need not be normalized.
    /// @throws OptionError if @p direction is null or not finite.
    void setUpDirection(const Vec3& direction);
    /// @}

    /// @name Generic option bridge
    /// The names are those of f3d. An unknown name throws OptionError with a suggestion.
    /// @{

    /// @brief Value of an option.
    /// @param[in] name f3d option name, such as "render.grid.enable".
    /// @return The value, or an empty optional if an optional option is unset.
    /// @throws OptionError if @p name is unknown.
    [[nodiscard]] std::optional<OptionValue> get(std::string_view name) const;

    /// @brief Sets an option, or unsets an optional option when @p value is empty.
    ///
    /// Integers are accepted for floating point options. A value that f3d would accept but
    /// that is meaningless (non-finite number, null direction) is rejected.
    /// @param[in] name f3d option name.
    /// @param[in] value The new value, or empty to unset an optional option.
    /// @throws OptionError on an unknown name, a mismatching type or a value outside the
    ///         enumeration of the option.
    void set(std::string_view name, const std::optional<OptionValue>& value);

    /// @brief Value formatted as text (colors, directions...), independently of the process
    ///        locale.
    /// @param[in] name f3d option name.
    /// @return The text, or an empty optional if an optional option is unset.
    /// @throws OptionError if @p name is unknown.
    [[nodiscard]] std::optional<std::string> getString(std::string_view name) const;

    /// @brief Parses @p value, independently of the process locale, and sets the option like
    ///        set().
    /// @param[in] name f3d option name.
    /// @param[in] value Text in the f3d syntax of the option, with a decimal point.
    /// @throws OptionError if @p name is unknown or @p value cannot be parsed.
    void setString(std::string_view name, std::string_view value);

    /// @brief Type and domain of an option.
    /// @param[in] name f3d option name.
    /// @throws OptionError if @p name is unknown.
    [[nodiscard]] OptionDescription describe(std::string_view name) const;

    /// @brief All option names.
    [[nodiscard]] static std::vector<std::string> names();
    /// @}

    /// @name Lights
    /// libsolid lights are added on top of the lights of the model, or of the default light
    /// kit when the model has none. Identifiers are stable across model changes. Changes reach
    /// the scene at the next rendered frame or snapshot, or at once for a headless engine.
    /// @{

    /// @brief Adds a light.
    /// @param[in] state Light parameters.
    /// @param[in] id Forces the identifier, which must be non-zero and unused. By default, the
    ///            next free one is assigned.
    /// @return The identifier of the light.
    /// @throws OptionError if a value of @p state is not finite or the intensity is negative.
    /// @throws Error if @p id is zero or already used.
    LightId addLight(const LightState& state, std::optional<LightId> id = std::nullopt);

    /// @brief Replaces the parameters of a light.
    /// @param[in] id Identifier returned by addLight().
    /// @param[in] state New parameters.
    /// @throws OptionError if a value of @p state is not finite or the intensity is negative.
    /// @throws Error if @p id is unknown.
    void updateLight(LightId id, const LightState& state);

    /// @brief Removes a light.
    /// @param[in] id Identifier returned by addLight().
    /// @throws Error if @p id is unknown.
    void removeLight(LightId id);

    /// @brief Removes every libsolid light.
    void removeAllLights();

    /// @brief Number of libsolid lights.
    [[nodiscard]] std::size_t lightCount() const noexcept;
    /// @brief The libsolid lights, in insertion order.
    [[nodiscard]] std::vector<Light> lights() const;
    /// @}

private:
    /// @cond INTERNAL
    friend class Engine;
    /// Creates the settings of an Engine; only the Engine does it.
    /// @param[in] core The engine state, which must outlive the settings.
    explicit RenderSettings(internal::EngineCore& core) noexcept : core_(core) {}

    internal::EngineCore& core_; ///< Owned by the Engine, which outlives this object.
    /// @endcond
};

} // namespace solid
