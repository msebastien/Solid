#pragma once

/// @file scene_model.hpp
/// @brief Toolkit independent description of a scene.
///
/// A SceneModel is a plain value. It lets a scene survive the loss of its OpenGL context: the
/// engine state is saved into one and replayed on a new engine.

#include "solid/camera_math.hpp"
#include "solid/types.hpp"

#include <filesystem>
#include <map>
#include <optional>
#include <string>
#include <vector>

namespace solid {

/// Everything needed to rebuild an engine: model, option overrides, camera and lights.
struct SceneModel {
    std::optional<std::filesystem::path> modelPath; ///< Loaded model, if any.
    std::map<std::string, OptionValue> options;     ///< Options explicitly set through libsolid.
    std::optional<CameraPose> camera;               ///< Camera pose, if one has been established.
    std::vector<Light> lights;                      ///< libsolid lights, in insertion order.

    /// Member-wise comparison.
    bool operator==(const SceneModel&) const = default;
};

} // namespace solid
