// Private: the state shared by Engine, RenderSettings and CameraController.
//
// EngineCore is the only place that owns f3d objects. The public headers only forward-declare
// it, so no f3d type leaks into the installed API. It is confined to the thread of its Engine.
// Member functions are defined in the .cpp file named by each section.

#pragma once

#include "internal/gl_context.hpp"

#include "solid/camera_math.hpp"
#include "solid/types.hpp"

#include <f3d/camera.h>
#include <f3d/engine.h>
#include <f3d/options.h>
#include <f3d/scene.h>
#include <f3d/window.h>

#include <cstddef>
#include <filesystem>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace solid::internal {

// --- f3d option names used internally ---

inline constexpr std::string_view lightIntensityOption = "render.light.intensity";
inline constexpr std::string_view upDirectionOption = "scene.up_direction";
inline constexpr std::string_view orthographicOption = "scene.camera.orthographic";

// --- Shared state ---

/// State of one engine: the f3d engine, the libsolid view of its options and lights, and the
/// camera pose.
struct EngineCore {
    std::unique_ptr<f3d::engine> engine;
    std::optional<GlContext> externalContext; ///< Set for external engines only.
    bool headless = false;                    ///< Created without a window: no camera, no render.

    /// Options set through libsolid, with the value f3d reports for them.
    std::map<std::string, OptionValue> overrides;

    /// libsolid lights, in insertion order. They are added to the f3d scene by syncLights().
    std::vector<Light> lights;
    LightId nextLightId = 1;
    /// Number of libsolid lights currently at the end of the f3d light list.
    int appliedLights = 0;
    /// Whether the f3d light list may differ from `lights`.
    bool lightsDirty = false;

    std::optional<ModelInfo> model; ///< The loaded model, if any.
    CameraPose pose;                ///< Last pose applied to, or read from, the f3d camera.
    bool hasPose = false;           ///< Whether `pose` is meaningful (a model was framed).

    [[nodiscard]] f3d::options& options() const {
        return engine->getOptions();
    }
    [[nodiscard]] f3d::scene& scene() const {
        return engine->getScene();
    }
    /// @throws Error if the engine is headless.
    [[nodiscard]] f3d::window& window() const;
    /// @throws Error if the engine is headless.
    [[nodiscard]] f3d::camera& camera() const {
        return window().getCamera();
    }

    // --- Rendering and scene (engine.cpp) ---

    /// Renders one frame. @return false if f3d reports a rendering failure.
    [[nodiscard]] bool renderWindow() const;
    /// Applies the libsolid defaults that differ from f3d: tone mapping and FXAA.
    void applyPresets() const;
    /// Empties the scene. f3d drops the lights together with the scene content.
    void clearScene();
    /// Replaces the scene content with @p path. Throws on reader failure, leaving the scene
    /// cleared.
    void loadFile(const std::filesystem::path& path);

    // --- Options and lights (render_settings.cpp) ---

    /// Value of an option, or an empty optional if an optional option is unset.
    /// @throws OptionError if the name is unknown.
    [[nodiscard]] std::optional<OptionValue> getOption(std::string_view name) const;
    /// Sets an option, or unsets an optional one when @p value is empty, and records it in
    /// `overrides`. @throws OptionError on an unknown name or an invalid value.
    void setOption(std::string_view name, const std::optional<OptionValue>& value);
    /// Applies the side effects of a changed option (lights, camera framing, projection).
    void onOptionChanged(std::string_view name);
    /// Brings the f3d lights in line with `lights`. May render a frame.
    void syncLights();

    // --- Camera (camera_controller.cpp); never called on a headless engine ---

    /// World up direction, +Y when the option is unset or invalid.
    [[nodiscard]] Vec3 worldUp() const;
    [[nodiscard]] bool isOrthographic() const;
    /// Half of the visible world height at the focal point, measured on the current frame.
    [[nodiscard]] double orthographicHalfHeight() const;
    /// World position under a pointer at (@p x, @p yFromTop) in device pixels, at the depth
    /// of the focal point.
    [[nodiscard]] Vec3 worldAtDisplay(double x, double yFromTop) const;
    /// Pushes `pose` to the f3d camera.
    void applyPose();
    /// Reads the f3d camera back into `pose`.
    void readPose();
    /// Shows the model from @p orientation, framed on its bounds, then reads the pose back.
    void frameModel(const ViewOrientation& orientation);
};

} // namespace solid::internal
