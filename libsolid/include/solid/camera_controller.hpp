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

/// What a pointer drag does to the camera.
enum class GestureKind : std::uint8_t {
    Orbit, ///< Rotates around the focal point.
    Pan,   ///< Translates the focal point in the view plane.
    Dolly  ///< Moves toward or away from the focal point.
};

/// Turntable camera of an Engine.
///
/// The camera orbits a focal point around the world up direction and never rolls. Pointer
/// coordinates are in device pixels, with the origin at the top left as in GUI toolkits. A
/// common mapping is: left drag orbits, middle or Shift+left drag pans, wheel and pinch dolly.
/// Gestures, scroll, pinch, rotate and view changes are ignored while no model is loaded.
///
/// Thread safety: not thread-safe. It is confined to the thread that owns the Engine, with
/// the OpenGL context current. A CameraController is neither copyable nor movable and is
/// valid as long as its Engine.
class SOLID_EXPORT CameraController {
public:
    CameraController(const CameraController&) = delete;
    CameraController& operator=(const CameraController&) = delete;
    CameraController(CameraController&&) = delete;
    CameraController& operator=(CameraController&&) = delete;
    ~CameraController() = default;

    /// @name Pointer gestures
    /// @{

    /// Starts a drag of the given kind at (@p x, @p y), replacing any drag in progress.
    void beginGesture(GestureKind kind, double x, double y) noexcept;

    /// Continues the drag at (@p x, @p y). Without a drag, or with a non-finite position, the
    /// call is ignored. A drag across the whole viewport height orbits by 180 degrees, or
    /// dollies by 10 steps (dragging upwards zooms in).
    void updateGesture(double x, double y);

    /// Ends the drag.
    void endGesture() noexcept;
    /// @}

    /// @name Zoom and rotation
    /// @{

    /// Dollies by wheel steps. A positive value zooms in by a factor of 1.1 per step. The
    /// value is limited to +/- 100 steps.
    void scroll(double steps);

    /// Zooms by an incremental pinch factor (greater than 1 zooms in) while keeping the
    /// point under (@p centerX, @p centerY) in place.
    void pinch(double scaleFactor, double centerX, double centerY);

    /// Turns the turntable about the world up direction by @p degrees.
    void rotate(double degrees);
    /// @}

    /// @name Views and projection
    /// @{

    /// Shows the front view, framing the whole model.
    void resetView();

    /// Shows one of the predefined views, framing the whole model.
    void setStandardView(StandardView view);

    /// Switches between orthographic and perspective projection. Renders one frame, so the
    /// OpenGL context must be current.
    void setOrthographic(bool enabled);

    /// Whether the projection is orthographic.
    [[nodiscard]] bool isOrthographic() const;
    /// @}

    /// @name Pose
    /// @{

    /// Current pose, as last applied or read back from the camera.
    [[nodiscard]] CameraPose pose() const noexcept;

    /// Applies @p pose. The azimuth is wrapped, and the distance and elevation are clamped.
    /// @throws Error if a value is not finite, if the distance is not positive, if the view
    ///         angle is outside (0, 180) or if the orthographic half height is not positive.
    void setPose(const CameraPose& pose);
    /// @}

private:
    friend class Engine;
    explicit CameraController(internal::EngineCore& core) noexcept : core_(core) {}

    void dolly(double factor);
    void pan(double fromX, double fromY, double toX, double toY);

    internal::EngineCore& core_;         ///< Owned by the Engine, which outlives this object.
    std::optional<GestureKind> gesture_; ///< Drag in progress, if any.
    double lastX_ = 0.0;                 ///< Previous pointer position of the drag.
    double lastY_ = 0.0;
};

} // namespace solid
