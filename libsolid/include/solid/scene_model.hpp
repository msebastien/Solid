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

/// @brief Everything needed to rebuild an engine: model, option overrides, camera and lights.
///
/// Only what was set through libsolid is recorded: an option left at its f3d default, or
/// changed behind libsolid's back, is not part of the scene.
struct SceneModel {
    std::optional<std::filesystem::path> modelPath; ///< Loaded model, if any.
    std::map<std::string, OptionValue> options;     ///< Options explicitly set through libsolid.
    std::optional<CameraPose> camera;               ///< Camera pose, if one has been established.
    std::vector<Light> lights;                      ///< libsolid lights, in insertion order.

    /// @brief Member-wise comparison.
    bool operator==(const SceneModel&) const = default;
};

} // namespace solid
