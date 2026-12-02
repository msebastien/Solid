// CameraController and the camera half of EngineCore.
//
// The camera is driven through a CameraPose (turntable parameters): every change updates the
// pose, then pushes it to f3d with applyPose(). f3d's own azimuth() and elevation() are never
// used, because they drift and flip at the poles. Confined to the thread of the Engine.

#include "solid/camera_controller.hpp"

#include "internal/engine_core.hpp"
#include "internal/f3d_boundary.hpp"

#include <algorithm>
#include <cmath>
#include <variant>
#include <vector>

namespace solid {

// --- Gesture tuning ---

/// Rotation produced by a drag across the whole viewport height, in degrees. Tied to the
/// viewport so that the gesture feels the same at any resolution.
static constexpr double orbitDegreesPerViewportHeight = 180.0;
/// Dolly steps produced by a drag across the whole viewport height.
static constexpr double dollyStepsPerViewportHeight = 10.0;
/// Bound of one scroll event, in steps (a magnification of about 1.4e4 at most).
static constexpr double maxScrollSteps = 100.0;

// --- Helpers ---

/// Converts a Vec3 to an f3d point.
static f3d::point3_t toPoint(const Vec3& value) {
    return {value};
}

/// Whether every component of @p value is finite.
static bool allFinite(const Vec3& value) {
    return std::ranges::all_of(value, [](double component) { return std::isfinite(component); });
}

/// Viewport height in device pixels, at least 1 so that it can be divided by.
static double viewportHeight(const internal::EngineCore& core) {
    return std::max(1, core.window().getHeight());
}

// --- EngineCore: camera ---

Vec3 internal::EngineCore::worldUp() const {
    constexpr Vec3 fallback{0.0, 1.0, 0.0};
    const auto value = getOption(internal::upDirectionOption);
    if (value) {
        if (const auto* vector = std::get_if<std::vector<double>>(&*value);
            vector != nullptr && vector->size() == 3) {
            return normalizedOr({(*vector)[0], (*vector)[1], (*vector)[2]}, fallback);
        }
    }
    return fallback;
}

bool internal::EngineCore::isOrthographic() const {
    const auto value = getOption(internal::orthographicOption);
    const bool* enabled = value ? std::get_if<bool>(&*value) : nullptr;
    return enabled != nullptr && *enabled;
}

double internal::EngineCore::orthographicHalfHeight() const {
    f3d::window& view = window();
    const f3d::point3_t focal = view.getDisplayFromWorld(camera().getFocalPoint());
    const f3d::point3_t bottom = view.getWorldFromDisplay(toPoint({focal[0], 0.0, focal[2]}));
    const f3d::point3_t top = view.getWorldFromDisplay(
        toPoint({focal[0], static_cast<double>(view.getHeight()), focal[2]}));
    return vecLength(vecSubtract(top, bottom)) / 2.0;
}

Vec3 internal::EngineCore::worldAtDisplay(double x, double yFromTop) const {
    f3d::window& view = window();
    // f3d display coordinates have their origin at the bottom left, hence the flip of y.
    // The depth is that of the focal point, so the result lies in the focal plane.
    const double depth = view.getDisplayFromWorld(camera().getFocalPoint())[2];
    return view.getWorldFromDisplay(
        toPoint({x, static_cast<double>(view.getHeight()) - yFromTop, depth}));
}

void internal::EngineCore::applyPose() {
    const CameraFrame frame = frameFromPose(pose, worldUp());
    internal::callF3d("move camera", [&] {
        f3d::camera& view = camera();
        view.setFocalPoint(toPoint(frame.focalPoint));
        view.setPosition(toPoint(frame.position));
        // Last: f3d orthogonalizes the view-up against the position and focal point set above.
        view.setViewUp({frame.viewUp});
        view.setViewAngle(pose.viewAngleDeg);
        if (isOrthographic() && pose.orthographicHalfHeight) {
            // f3d has no parallel scale setter: reach the target with a relative zoom.
            const double ratio = orthographicHalfHeight() / *pose.orthographicHalfHeight;
            if (std::isfinite(ratio) && ratio > 0.0) {
                view.zoom(ratio);
            }
        }
    });
}

void internal::EngineCore::readPose() {
    internal::callF3d("read camera", [&] {
        const f3d::camera_state_t state = camera().getState();
        pose = poseFromFrame({state.position, state.focalPoint, state.viewUp}, worldUp());
        pose.viewAngleDeg = state.viewAngle;
        if (isOrthographic()) {
            pose.orthographicHalfHeight = orthographicHalfHeight();
        }
    });
}

void internal::EngineCore::frameModel(const ViewOrientation& orientation) {
    pose.azimuthDeg = orientation.azimuthDeg;
    pose.elevationDeg = orientation.elevationDeg;
    pose.orthographicHalfHeight.reset();
    applyPose();
    internal::callF3d("frame model", [this] { camera().resetToBounds(); });
    readPose();
    hasPose = true;
}

// --- CameraController ---

void CameraController::beginGesture(GestureKind kind, double x, double y) noexcept {
    gesture_ = kind;
    lastX_ = x;
    lastY_ = y;
}

void CameraController::updateGesture(double x, double y) {
    if (!gesture_ || !std::isfinite(x) || !std::isfinite(y)) {
        return;
    }
    const double fromX = lastX_;
    const double fromY = lastY_;
    lastX_ = x;
    lastY_ = y;
    if (!core_.model || !std::isfinite(fromX) || !std::isfinite(fromY)) {
        return;
    }

    const double height = viewportHeight(core_);
    switch (*gesture_) {
    case GestureKind::Orbit: {
        const double degreesPerPixel = orbitDegreesPerViewportHeight / height;
        core_.pose =
            orbitPose(core_.pose, -(x - fromX) * degreesPerPixel, (y - fromY) * degreesPerPixel);
        core_.applyPose();
        break;
    }
    case GestureKind::Pan:
        pan(fromX, fromY, x, y);
        break;
    case GestureKind::Dolly:
        // The y axis points down: dragging upwards (decreasing y) zooms in.
        dolly(dollyFactor((fromY - y) / height * dollyStepsPerViewportHeight));
        break;
    }
}

void CameraController::endGesture() noexcept {
    gesture_.reset();
}

void CameraController::pan(double fromX, double fromY, double toX, double toY) {
    const Vec3 from = core_.worldAtDisplay(fromX, fromY);
    const Vec3 to = core_.worldAtDisplay(toX, toY);
    const Vec3 focal = vecAdd(core_.pose.focalPoint, vecSubtract(from, to));
    if (allFinite(focal)) {
        core_.pose.focalPoint = focal;
        core_.applyPose();
    }
}

void CameraController::dolly(double factor) {
    if (!std::isfinite(factor) || factor <= 0.0) {
        return;
    }
    if (core_.isOrthographic()) {
        internal::callF3d("zoom", [&] { core_.camera().zoom(factor); });
        core_.pose.orthographicHalfHeight = core_.orthographicHalfHeight();
    } else {
        core_.pose.distance = clampCameraDistance(core_.pose.distance / factor);
        core_.applyPose();
    }
}

void CameraController::scroll(double steps) {
    if (core_.model && std::isfinite(steps)) {
        dolly(dollyFactor(std::clamp(steps, -maxScrollSteps, maxScrollSteps)));
    }
}

void CameraController::pinch(double scaleFactor, double centerX, double centerY) {
    if (!core_.model || !std::isfinite(scaleFactor) || scaleFactor <= 0.0 ||
        !std::isfinite(centerX) || !std::isfinite(centerY)) {
        return;
    }
    const Vec3 before = core_.worldAtDisplay(centerX, centerY);
    dolly(scaleFactor);
    const Vec3 after = core_.worldAtDisplay(centerX, centerY);
    const Vec3 focal = vecAdd(core_.pose.focalPoint, vecSubtract(before, after));
    if (allFinite(focal)) {
        core_.pose.focalPoint = focal;
        core_.applyPose();
    }
}

void CameraController::rotate(double degrees) {
    if (core_.model && std::isfinite(degrees)) {
        core_.pose = orbitPose(core_.pose, degrees, 0.0);
        core_.applyPose();
    }
}

void CameraController::resetView() {
    setStandardView(StandardView::Front);
}

void CameraController::setStandardView(StandardView view) {
    if (core_.model) {
        core_.frameModel(orientationOf(view));
    }
}

void CameraController::setOrthographic(bool enabled) {
    core_.setOption(internal::orthographicOption, OptionValue{enabled});
}

bool CameraController::isOrthographic() const {
    return core_.isOrthographic();
}

CameraPose CameraController::pose() const noexcept {
    return core_.pose;
}

void CameraController::setPose(const CameraPose& pose) {
    const bool validHeight =
        !pose.orthographicHalfHeight ||
        (std::isfinite(*pose.orthographicHalfHeight) && *pose.orthographicHalfHeight > 0.0);
    if (!allFinite(pose.focalPoint) || !std::isfinite(pose.distance) || pose.distance <= 0.0 ||
        !std::isfinite(pose.azimuthDeg) || !std::isfinite(pose.elevationDeg) ||
        !(pose.viewAngleDeg > 0.0 && pose.viewAngleDeg < 180.0) || !validHeight) {
        throw Error("invalid camera pose");
    }
    core_.pose = pose;
    core_.pose.distance = clampCameraDistance(pose.distance);
    core_.pose.azimuthDeg = wrapDegrees(pose.azimuthDeg);
    core_.pose.elevationDeg = clampElevationDeg(pose.elevationDeg);
    core_.applyPose();
    core_.hasPose = true;
}

} // namespace solid
