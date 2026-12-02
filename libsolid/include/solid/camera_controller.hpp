#pragma once

/// @file camera_controller.hpp
/// @brief Turntable camera interaction: drag gestures, wheel, pinch and standard views.
///
/// The camera is owned by an Engine and is only reachable through Engine::camera().

#include "solid/camera_math.hpp"
#include "solid/export.hpp"

#include <cstdint>
#include <optional>

namespace solid {

namespace internal {
/// @cond INTERNAL
/// Opaque here: defined in the private header internal/engine_core.hpp, never installed.
struct EngineCore;
/// @endcond
} // namespace internal

/// @brief What a pointer drag does to the camera.
enum class GestureKind : std::uint8_t {
    Orbit, ///< Rotates around the focal point.
    Pan,   ///< Translates the focal point in the view plane.
    Dolly  ///< Moves toward or away from the focal point.
};

/// @brief Turntable camera of an Engine.
///
/// The camera orbits a focal point around the world up direction and never rolls. Pointer
/// coordinates are in device pixels, with the origin at the top left as in GUI toolkits. A
/// common mapping is: left drag orbits, middle or Shift+left drag pans, wheel and pinch dolly.
/// Gestures, scroll, pinch, rotate and view changes are ignored while no model is loaded, and
/// a non-finite argument is ignored rather than reported.
///
/// @note Thread safety: not thread-safe. It is confined to the thread that owns the Engine,
///       with the OpenGL context current.
/// @note Ownership: a CameraController is neither copyable nor movable. It is created by its
///       Engine and valid as long as it.
/// @see Engine::camera(), camera_math.hpp for the geometry behind the pose.
class SOLID_EXPORT CameraController {
public:
    CameraController(const CameraController&) = delete;
    CameraController& operator=(const CameraController&) = delete;
    CameraController(CameraController&&) = delete;
    CameraController& operator=(CameraController&&) = delete;
    ~CameraController() = default;

    /// @name Pointer gestures
    /// @{

    /// @brief Starts a drag of the given kind, replacing any drag in progress.
    /// @param[in] kind What the drag does.
    /// @param[in] x Horizontal pointer position in device pixels.
    /// @param[in] y Vertical pointer position in device pixels, from the top.
    void beginGesture(GestureKind kind, double x, double y) noexcept;

    /// @brief Continues the drag.
    ///
    /// Without a drag, or with a non-finite position, the call is ignored. A drag across the
    /// whole viewport height orbits by 180 degrees, or dollies by 10 steps (dragging upwards
    /// zooms in).
    /// @param[in] x Horizontal pointer position in device pixels.
    /// @param[in] y Vertical pointer position in device pixels, from the top.
    /// @throws Error if f3d fails to move the camera.
    void updateGesture(double x, double y);

    /// @brief Ends the drag. Has no effect without one.
    void endGesture() noexcept;
    /// @}

    /// @name Zoom and rotation
    /// @{

    /// @brief Dollies by wheel steps.
    ///
    /// A positive value zooms in by a factor of 1.1 per step.
    /// @param[in] steps Number of steps, limited to +/- 100.
    void scroll(double steps);

    /// @brief Zooms by an incremental pinch factor, keeping the point under the gesture center
    ///        in place.
    /// @param[in] scaleFactor Ratio to the previous event, positive; greater than 1 zooms in.
    /// @param[in] centerX Horizontal center of the gesture in device pixels.
    /// @param[in] centerY Vertical center of the gesture in device pixels, from the top.
    void pinch(double scaleFactor, double centerX, double centerY);

    /// @brief Turns the turntable about the world up direction.
    /// @param[in] degrees Angle added to the azimuth, in degrees.
    void rotate(double degrees);
    /// @}

    /// @name Views and projection
    /// @{

    /// @brief Shows the front view, framing the whole model.
    void resetView();

    /// @brief Shows one of the predefined views, framing the whole model.
    /// @param[in] view The view to show.
    void setStandardView(StandardView view);

    /// @brief Switches between orthographic and perspective projection.
    /// @param[in] enabled true for orthographic, false for perspective.
    /// @note Renders one frame, so the OpenGL context must be current.
    void setOrthographic(bool enabled);

    /// @brief Whether the projection is orthographic.
    [[nodiscard]] bool isOrthographic() const;
    /// @}

    /// @name Pose
    /// @{

    /// @brief Current pose, as last applied or read back from the camera.
    /// @return The default pose until a model has been framed or a pose set.
    [[nodiscard]] CameraPose pose() const noexcept;

    /// @brief Applies a pose.
    ///
    /// The azimuth is wrapped, and the distance and elevation are clamped (see camera_math.hpp).
    /// @param[in] pose The pose to apply; angles are in degrees.
    /// @throws Error if a value is not finite, if the distance is not positive, if the view
    ///         angle is outside (0, 180) or if the orthographic half height is not positive.
    void setPose(const CameraPose& pose);
    /// @}

private:
    friend class Engine;
    /// Creates the camera of an Engine; only the Engine does it.
    /// @param[in] core The engine state, which must outlive the camera.
    explicit CameraController(internal::EngineCore& core) noexcept : core_(core) {}

    /// @cond INTERNAL
    /// Multiplies the magnification by @p factor (perspective: moves; orthographic: zooms).
    void dolly(double factor);
    /// Moves the focal point so that the world point under (fromX, fromY) follows the pointer.
    void pan(double fromX, double fromY, double toX, double toY);

    internal::EngineCore& core_;         ///< Owned by the Engine, which outlives this object.
    std::optional<GestureKind> gesture_; ///< Drag in progress, if any.
    double lastX_ = 0.0;                 ///< Previous pointer position of the drag, in pixels.
    double lastY_ = 0.0;                 ///< Same, vertical.
    /// @endcond
};

} // namespace solid
