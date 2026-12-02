#pragma once

/// @file camera_math.hpp
/// @brief Pure turntable camera mathematics, independent of any rendering library.
///
/// Angles are in degrees unless a name says otherwise. Every function is header-only,
/// `noexcept` and free of side effects, hence safe to call from any thread.
///
/// Conventions: the turntable orbits a focal point around a world up direction. At azimuth 0
/// the camera sits on the "front" axis of the TurntableBasis, and at azimuth 90 on its
/// "right" axis. With +Y up, front is +Z and right is +X.

#include "solid/types.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <numbers>
#include <optional>

namespace solid {

// --- Camera types ---

/// @brief Predefined viewing directions, framed on the whole model.
enum class StandardView : std::uint8_t {
    Front,    ///< Looking along the front axis (azimuth 0, elevation 0).
    Back,     ///< Opposite of Front (azimuth 180).
    Left,     ///< Camera on the left of Front (azimuth -90).
    Right,    ///< Camera on the right of Front (azimuth 90).
    Top,      ///< Camera above the model (elevation +89).
    Bottom,   ///< Camera below the model (elevation -89).
    Isometric ///< Diagonal view (azimuth 45, elevation of about 35.26).
};

/// @brief Turntable camera pose around a fixed world up direction. It cannot express any roll.
///
/// Angles are in degrees and distances in world units. The world up direction is not part of
/// the pose: it comes from the scene (see RenderSettings::upDirection()).
struct CameraPose {
    Vec3 focalPoint{0.0, 0.0, 0.0}; ///< Point the camera looks at and orbits around.
    double distance = 1.0;          ///< Distance from the focal point to the camera.
    double azimuthDeg = 0.0;        ///< Rotation about world up, in (-180, 180].
    double elevationDeg = 0.0;      ///< Angle above the horizon, within +/- 89.
    double viewAngleDeg = 30.0;     ///< Vertical field of view (perspective zoom).
    /// Half of the visible world height, set while the projection is orthographic.
    std::optional<double> orthographicHalfHeight;

    /// @brief Member-wise comparison.
    bool operator==(const CameraPose&) const = default;
};

/// @brief Camera placement derived from a CameraPose, in world coordinates.
struct CameraFrame {
    Vec3 position{0.0, 0.0, 1.0};   ///< Camera position.
    Vec3 focalPoint{0.0, 0.0, 0.0}; ///< Point the camera looks at.
    Vec3 viewUp{0.0, 1.0, 0.0};     ///< Unit view-up, orthogonal to the view direction.
};

/// @brief Orthonormal basis of the turntable.
struct TurntableBasis {
    Vec3 up;    ///< World up.
    Vec3 front; ///< Direction from the focal point to the camera at azimuth 0.
    Vec3 right; ///< Direction from the focal point to the camera at azimuth 90.
};

/// @brief Azimuth and elevation of a standard view, in degrees.
struct ViewOrientation {
    double azimuthDeg = 0.0;   ///< Rotation about world up.
    double elevationDeg = 0.0; ///< Angle above the horizon.
};

// --- Limits ---

/// @brief Largest absolute elevation in degrees, which keeps the turntable away from the poles.
inline constexpr double maxCameraElevationDeg = 89.0;

/// @brief Smallest camera distance, in world units.
inline constexpr double minCameraDistance = 1e-9;
/// @brief Largest camera distance, in world units.
inline constexpr double maxCameraDistance = 1e15;

/// @brief Magnification applied by one dolly step (one scroll step).
inline constexpr double dollyFactorPerStep = 1.1;

// --- Vector helpers ---

/// @brief Component-wise sum.
[[nodiscard]] constexpr Vec3 vecAdd(const Vec3& a, const Vec3& b) noexcept {
    return {a[0] + b[0], a[1] + b[1], a[2] + b[2]};
}

/// @brief Component-wise difference `a - b`.
[[nodiscard]] constexpr Vec3 vecSubtract(const Vec3& a, const Vec3& b) noexcept {
    return {a[0] - b[0], a[1] - b[1], a[2] - b[2]};
}

/// @brief Product with the scalar @p s.
[[nodiscard]] constexpr Vec3 vecScale(const Vec3& a, double s) noexcept {
    return {a[0] * s, a[1] * s, a[2] * s};
}

/// @brief Dot product.
[[nodiscard]] constexpr double vecDot(const Vec3& a, const Vec3& b) noexcept {
    return (a[0] * b[0]) + (a[1] * b[1]) + (a[2] * b[2]);
}

/// @brief Cross product `a x b` (right-handed).
[[nodiscard]] constexpr Vec3 vecCross(const Vec3& a, const Vec3& b) noexcept {
    return {(a[1] * b[2]) - (a[2] * b[1]), (a[2] * b[0]) - (a[0] * b[2]),
            (a[0] * b[1]) - (a[1] * b[0])};
}

/// @brief Euclidean norm.
[[nodiscard]] inline double vecLength(const Vec3& a) noexcept {
    return std::hypot(a[0], a[1], a[2]);
}

/// @brief Unit vector along @p a.
/// @param[in] a Vector to normalize.
/// @param[in] fallback Returned if @p a is null (norm below 1e-12) or not finite.
[[nodiscard]] inline Vec3 normalizedOr(const Vec3& a, const Vec3& fallback) noexcept {
    const double norm = vecLength(a);
    if (!std::isfinite(norm) || norm < 1e-12) {
        return fallback;
    }
    return vecScale(a, 1.0 / norm);
}

// --- Angles and limits ---

/// @brief Converts degrees to radians.
[[nodiscard]] constexpr double degreesToRadians(double degrees) noexcept {
    return degrees * std::numbers::pi / 180.0;
}

/// @brief Converts radians to degrees.
[[nodiscard]] constexpr double radiansToDegrees(double radians) noexcept {
    return radians * 180.0 / std::numbers::pi;
}

/// @brief Limits an elevation, in degrees, to +/- maxCameraElevationDeg.
[[nodiscard]] constexpr double clampElevationDeg(double degrees) noexcept {
    return std::clamp(degrees, -maxCameraElevationDeg, maxCameraElevationDeg);
}

/// @brief Limits a distance to [minCameraDistance, maxCameraDistance].
[[nodiscard]] constexpr double clampCameraDistance(double distance) noexcept {
    return std::clamp(distance, minCameraDistance, maxCameraDistance);
}

/// @brief Wraps an angle, in degrees, into (-180, 180].
[[nodiscard]] inline double wrapDegrees(double degrees) noexcept {
    const double wrapped = std::remainder(degrees, 360.0);
    return wrapped <= -180.0 ? wrapped + 360.0 : wrapped;
}

// --- Turntable ---

/// @brief Builds the turntable basis of a world up direction.
///
/// With +Y up, front is +Z. With +Z up, front is -Y (the camera looks at the model from the
/// negative Y side).
/// @param[in] worldUp World up direction, which need not be normalized. A null or non-finite
///            value falls back to +Y.
[[nodiscard]] inline TurntableBasis makeBasis(const Vec3& worldUp) noexcept {
    const Vec3 up = normalizedOr(worldUp, {0.0, 1.0, 0.0});
    Vec3 reference{0.0, 0.0, 1.0};
    if (std::abs(up[2]) > 0.9) {
        reference = {0.0, up[2] > 0.0 ? -1.0 : 1.0, 0.0};
    }
    const Vec3 front =
        normalizedOr(vecSubtract(reference, vecScale(up, vecDot(reference, up))), {0.0, 0.0, 1.0});
    return {up, front, vecCross(up, front)};
}

/// @brief Computes the camera placement of @p pose around the up direction @p worldUp.
/// @param[in] pose The pose, with angles in degrees.
/// @param[in] worldUp World up direction, handled as in makeBasis().
/// @return The camera position, focal point and view-up, in world coordinates.
[[nodiscard]] inline CameraFrame frameFromPose(const CameraPose& pose,
                                               const Vec3& worldUp) noexcept {
    const TurntableBasis basis = makeBasis(worldUp);
    const double azimuth = degreesToRadians(pose.azimuthDeg);
    const double elevation = degreesToRadians(pose.elevationDeg);
    const Vec3 horizontal =
        vecAdd(vecScale(basis.front, std::cos(azimuth)), vecScale(basis.right, std::sin(azimuth)));
    const Vec3 offset =
        vecAdd(vecScale(horizontal, std::cos(elevation)), vecScale(basis.up, std::sin(elevation)));
    const Vec3 viewUp =
        vecAdd(vecScale(horizontal, -std::sin(elevation)), vecScale(basis.up, std::cos(elevation)));
    return {vecAdd(pose.focalPoint, vecScale(offset, pose.distance)), pose.focalPoint, viewUp};
}

/// @brief Recovers a pose from a camera placement.
///
/// Roll is discarded, the distance is clamped to the camera limits and the elevation to
/// +/- maxCameraElevationDeg. The view angle and the orthographic half height keep their
/// default values: the caller fills them in. Looking exactly along the up axis, the azimuth
/// is deduced from the view-up.
/// @param[in] frame The camera placement.
/// @param[in] worldUp World up direction, handled as in makeBasis().
/// @return The pose; it is the inverse of frameFromPose() up to the limits above.
[[nodiscard]] inline CameraPose poseFromFrame(const CameraFrame& frame,
                                              const Vec3& worldUp) noexcept {
    const TurntableBasis basis = makeBasis(worldUp);
    const Vec3 offset = vecSubtract(frame.position, frame.focalPoint);
    const double distance = vecLength(offset);
    const Vec3 direction = normalizedOr(offset, basis.front);
    const double vertical = std::clamp(vecDot(direction, basis.up), -1.0, 1.0);

    double x = vecDot(direction, basis.front);
    double y = vecDot(direction, basis.right);
    if (std::hypot(x, y) < 1e-9) {
        // The camera is on the up axis: only the view-up still carries the azimuth.
        const double sign = vertical > 0.0 ? -1.0 : 1.0;
        x = sign * vecDot(frame.viewUp, basis.front);
        y = sign * vecDot(frame.viewUp, basis.right);
    }

    CameraPose pose;
    pose.focalPoint = frame.focalPoint;
    pose.distance = clampCameraDistance(distance);
    pose.azimuthDeg = radiansToDegrees(std::atan2(y, x));
    pose.elevationDeg = clampElevationDeg(radiansToDegrees(std::asin(vertical)));
    return pose;
}

/// @brief Rotates @p pose around its focal point.
/// @param[in] pose The pose to rotate (taken by value, hence left untouched).
/// @param[in] deltaAzimuthDeg Rotation about world up, in degrees.
/// @param[in] deltaElevationDeg Rotation toward world up, in degrees.
/// @return The pose with the azimuth wrapped into (-180, 180] and the elevation clamped.
[[nodiscard]] inline CameraPose orbitPose(CameraPose pose, double deltaAzimuthDeg,
                                          double deltaElevationDeg) noexcept {
    pose.azimuthDeg = wrapDegrees(pose.azimuthDeg + deltaAzimuthDeg);
    pose.elevationDeg = clampElevationDeg(pose.elevationDeg + deltaElevationDeg);
    return pose;
}

/// @brief Magnification obtained after @p steps dolly steps.
/// @param[in] steps Number of steps; a positive value zooms in.
/// @return The factor, always positive.
[[nodiscard]] inline double dollyFactor(double steps) noexcept {
    return std::pow(dollyFactorPerStep, steps);
}

/// @brief Azimuth and elevation of a predefined view.
/// @param[in] view The view.
[[nodiscard]] constexpr ViewOrientation orientationOf(StandardView view) noexcept {
    switch (view) {
    case StandardView::Front:
        return {0.0, 0.0};
    case StandardView::Back:
        return {180.0, 0.0};
    case StandardView::Left:
        return {-90.0, 0.0};
    case StandardView::Right:
        return {90.0, 0.0};
    case StandardView::Top:
        return {0.0, maxCameraElevationDeg};
    case StandardView::Bottom:
        return {0.0, -maxCameraElevationDeg};
    case StandardView::Isometric:
        return {45.0, 35.264389682754654};
    }
    return {};
}

} // namespace solid
