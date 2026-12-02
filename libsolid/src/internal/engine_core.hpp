#pragma once

/// @cond INTERNAL
/// @file engine_core.hpp
/// @brief Private: the state shared by Engine, RenderSettings and CameraController.
/// @internal
///
/// Architecture: EngineCore is the only place that owns f3d objects. The public headers only
/// forward-declare it, so no f3d type leaks into the installed API. An Engine owns one core
/// and hands a reference to its RenderSettings and CameraController, which therefore must not
/// outlive it. The core is confined to the thread of its Engine and has no lock of its own: the
/// work of every engine of the process is serialized by the f3d lock (f3d_lock.hpp), which
/// callF3d() takes, and the destructor of the core for the destruction of the f3d engine.
///
/// Maintenance: the member functions are defined in the .cpp file named by each section below,
/// grouped by what they act on rather than by class. Whoever changes `pose`, `overrides` or
/// `lights` must keep Engine::sceneModel() and Engine::restore() consistent with it.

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

/// @brief Option that scales every light, libsolid's included (see EngineCore::syncLights()).
inline constexpr std::string_view lightIntensityOption = "render.light.intensity";
/// @brief Option that defines the turntable axis (see EngineCore::onOptionChanged()).
inline constexpr std::string_view upDirectionOption = "scene.up_direction";
/// @brief Option that selects the projection (see EngineCore::onOptionChanged()).
inline constexpr std::string_view orthographicOption = "scene.camera.orthographic";

// --- Shared state ---

/// @brief State of one engine: the f3d engine, the libsolid view of its options and lights, and
///        the camera pose.
/// @internal
///
/// Invariants:
/// - `engine` is never null once an Engine owns the core;
/// - `headless` is set exactly when the engine was created without a window: the members that
///   reach the window, the camera or a frame then throw Error;
/// - `lights` is the source of truth for the libsolid lights, and the f3d light list holds the
///   last `appliedLights` entries of them. They differ only while `lightsDirty` is set;
/// - `hasPose` is false until a model is framed or a pose is set, and `pose` is then the
///   latest pose pushed to, or read from, the f3d camera.
struct EngineCore {
    EngineCore() = default;
    /// @brief Destroys the f3d engine under the f3d lock, whichever path drops the core
    ///        (Engine destructor, failed creation).
    ~EngineCore();
    EngineCore(const EngineCore&) = delete;
    EngineCore& operator=(const EngineCore&) = delete;
    EngineCore(EngineCore&&) = delete;
    EngineCore& operator=(EngineCore&&) = delete;

    std::unique_ptr<f3d::engine>
        engine; ///< Owned f3d engine; leaked on purpose, see Engine::~Engine().
    std::optional<GlContext> externalContext; ///< Set for external engines only.
    bool headless = false;                    ///< Created without a window: no camera, no render.

    /// Options set through libsolid, with the value f3d reports for them. It is what
    /// SceneModel::options is made of.
    std::map<std::string, OptionValue> overrides;

    /// libsolid lights, in insertion order. They are added to the f3d scene by syncLights().
    std::vector<Light> lights;
    LightId nextLightId = 1; ///< Next identifier handed out; always above every used one.
    /// Number of libsolid lights currently at the end of the f3d light list.
    int appliedLights = 0;
    /// Whether the f3d light list may differ from `lights`.
    bool lightsDirty = false;

    std::optional<ModelInfo> model; ///< The loaded model, if any.
    CameraPose pose;                ///< Last pose applied to, or read from, the f3d camera.
    bool hasPose = false;           ///< Whether `pose` is meaningful (a model was framed).

    /// @brief The f3d options of the engine.
    [[nodiscard]] f3d::options& options() const {
        return engine->getOptions();
    }
    /// @brief The f3d scene of the engine.
    [[nodiscard]] f3d::scene& scene() const {
        return engine->getScene();
    }
    /// @brief The f3d window.
    /// @throws Error if the engine is headless.
    [[nodiscard]] f3d::window& window() const;
    /// @brief The f3d camera.
    /// @throws Error if the engine is headless.
    [[nodiscard]] f3d::camera& camera() const {
        return window().getCamera();
    }

    // --- Rendering and scene (engine.cpp) ---

    /// @brief Renders one frame.
    /// @return false if f3d reports a rendering failure.
    /// @throws Error if the engine is headless.
    [[nodiscard]] bool renderWindow() const;
    /// @brief Applies the libsolid defaults that differ from f3d: tone mapping and FXAA.
    ///
    /// They are not recorded in `overrides`: a new engine has them already.
    void applyPresets() const;
    /// @brief Empties the scene and forgets `model`.
    ///
    /// f3d drops the lights together with the scene content, so they are marked to be added
    /// again.
    void clearScene();
    /// @brief Replaces the scene content with @p path and records it in `model`.
    /// @param[in] path An absolute, existing and supported file.
    /// @throws Error on a reader failure, leaving the scene cleared.
    void loadFile(const std::filesystem::path& path);

    // --- Options and lights (render_settings.cpp) ---

    /// @brief Value of an option, or an empty optional if an optional option is unset.
    /// @throws OptionError if the name is unknown.
    [[nodiscard]] std::optional<OptionValue> getOption(std::string_view name) const;
    /// @brief Sets an option, or unsets an optional one when @p value is empty, and records it
    ///        in `overrides`.
    ///
    /// The value is validated and coerced before it reaches f3d, then read back, so that
    /// `overrides` holds what f3d reports.
    /// @throws OptionError on an unknown name or an invalid value.
    void setOption(std::string_view name, const std::optional<OptionValue>& value);
    /// @brief Applies the side effects of a changed option (lights, camera framing,
    ///        projection).
    /// @note May render a frame, so the OpenGL context must be current unless headless.
    void onOptionChanged(std::string_view name);
    /// @brief Brings the f3d lights in line with `lights`, if `lightsDirty`.
    /// @note May render a frame: f3d only creates its default light kit when it renders, and
    ///       the libsolid lights are added after it.
    void syncLights();

    // --- Camera (camera_controller.cpp); never called on a headless engine ---

    /// @brief World up direction, +Y when the option is unset or invalid.
    [[nodiscard]] Vec3 worldUp() const;
    /// @brief Whether the projection is orthographic.
    [[nodiscard]] bool isOrthographic() const;
    /// @brief Half of the visible world height at the focal point, measured on the current
    ///        frame, in world units.
    [[nodiscard]] double orthographicHalfHeight() const;
    /// @brief World position under a pointer, at the depth of the focal point.
    /// @param[in] x Horizontal position in device pixels.
    /// @param[in] yFromTop Vertical position in device pixels, from the top of the window.
    [[nodiscard]] Vec3 worldAtDisplay(double x, double yFromTop) const;
    /// @brief Pushes `pose` to the f3d camera.
    void applyPose();
    /// @brief Reads the f3d camera back into `pose`.
    void readPose();
    /// @brief Shows the model from @p orientation, framed on its bounds, then reads the pose
    ///        back and sets `hasPose`.
    /// @param[in] orientation Azimuth and elevation, in degrees.
    void frameModel(const ViewOrientation& orientation);
};

} // namespace solid::internal

/// @endcond
