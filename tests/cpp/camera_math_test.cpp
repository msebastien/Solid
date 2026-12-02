#include "solid/camera_math.hpp"

#include <gtest/gtest.h>

#include <array>
#include <cmath>

namespace {

using solid::CameraFrame;
using solid::CameraPose;
using solid::clampElevationDeg;
using solid::dollyFactor;
using solid::frameFromPose;
using solid::makeBasis;
using solid::normalizedOr;
using solid::orbitPose;
using solid::poseFromFrame;
using solid::Vec3;
using solid::vecCross;
using solid::vecDot;
using solid::vecLength;
using solid::vecSubtract;
using solid::wrapDegrees;

static_assert(clampElevationDeg(120.0) == 89.0);
static_assert(clampElevationDeg(-120.0) == -89.0);
static_assert(vecCross({1, 0, 0}, {0, 1, 0}) == Vec3{0, 0, 1});
static_assert(vecDot({1, 2, 3}, {4, 5, 6}) == 32.0);

constexpr std::array<Vec3, 5> upDirections{
    {{0, 1, 0}, {0, 0, 1}, {-1, 0, 0}, {0, 0, -1}, {1, 2, 3}}};

void expectNear(const Vec3& actual, const Vec3& expected, double tolerance = 1e-9) {
    for (std::size_t axis = 0; axis < 3; ++axis) {
        EXPECT_NEAR(actual[axis], expected[axis], tolerance) << "axis " << axis;
    }
}

/// The camera is level when its right vector is horizontal and its view-up points upwards.
void expectNoRoll(const CameraFrame& frame, const Vec3& worldUp) {
    const Vec3 up = normalizedOr(worldUp, {0, 1, 0});
    const Vec3 direction = normalizedOr(vecSubtract(frame.position, frame.focalPoint), {0, 0, 1});
    const Vec3 right = vecCross(frame.viewUp, direction);
    EXPECT_NEAR(vecDot(right, up), 0.0, 1e-9);
    EXPECT_NEAR(vecDot(frame.viewUp, direction), 0.0, 1e-9);
    EXPECT_NEAR(vecLength(frame.viewUp), 1.0, 1e-9);
    EXPECT_GT(vecDot(frame.viewUp, up), 0.0);
}

TEST(CameraMath, BasisFollowsTheUpDirection) {
    const auto yUp = makeBasis({0, 1, 0});
    expectNear(yUp.front, {0, 0, 1});
    expectNear(yUp.right, {1, 0, 0});
    const auto zUp = makeBasis({0, 0, 1});
    expectNear(zUp.front, {0, -1, 0});
    expectNear(zUp.right, {1, 0, 0});
    expectNear(makeBasis({0, 0, 0}).up, {0, 1, 0});
}

TEST(CameraMath, PoseRoundTrips) {
    for (const Vec3& up : upDirections) {
        for (double azimuth = -175.0; azimuth <= 180.0; azimuth += 35.0) {
            for (const double elevation : {-89.0, -45.0, 0.0, 30.0, 89.0}) {
                CameraPose pose;
                pose.focalPoint = {1.0, -2.0, 3.0};
                pose.distance = 7.5;
                pose.azimuthDeg = azimuth;
                pose.elevationDeg = elevation;
                const CameraFrame frame = frameFromPose(pose, up);
                expectNoRoll(frame, up);
                const CameraPose back = poseFromFrame(frame, up);
                expectNear(back.focalPoint, pose.focalPoint);
                EXPECT_NEAR(back.distance, pose.distance, 1e-9);
                EXPECT_NEAR(wrapDegrees(back.azimuthDeg - pose.azimuthDeg), 0.0, 1e-7);
                EXPECT_NEAR(back.elevationDeg, pose.elevationDeg, 1e-7);
            }
        }
    }
}

TEST(CameraMath, HundredOrbitStepsDoNotDriftInRoll) {
    for (const Vec3& up : upDirections) {
        CameraPose pose;
        pose.distance = 4.0;
        for (int step = 0; step < 100; ++step) {
            const double deltaAzimuth = 17.0 * std::sin(step * 0.7) + 5.0;
            const double deltaElevation = 40.0 * std::cos(step * 1.3);
            pose = orbitPose(pose, deltaAzimuth, deltaElevation);
            const CameraFrame frame = frameFromPose(pose, up);
            expectNoRoll(frame, up);
            // Feed the placement back, as when the pose is read from a real camera.
            pose = poseFromFrame(frame, up);
            EXPECT_NEAR(pose.distance, 4.0, 1e-9);
        }
    }
}

TEST(CameraMath, ElevationIsClamped) {
    const CameraPose high = orbitPose({}, 0.0, 500.0);
    EXPECT_DOUBLE_EQ(high.elevationDeg, 89.0);
    const CameraPose low = orbitPose(high, 0.0, -500.0);
    EXPECT_DOUBLE_EQ(low.elevationDeg, -89.0);
    // A placement exactly on the pole is clamped too, and keeps its azimuth.
    const Vec3 up{0, 1, 0};
    CameraPose pole;
    pole.azimuthDeg = 30.0;
    pole.elevationDeg = 90.0;
    const CameraPose back = poseFromFrame(frameFromPose(pole, up), up);
    EXPECT_DOUBLE_EQ(back.elevationDeg, 89.0);
    EXPECT_NEAR(back.azimuthDeg, 30.0, 1e-7);
}

TEST(CameraMath, AzimuthWrapsAndDollyIsExponential) {
    EXPECT_DOUBLE_EQ(wrapDegrees(190.0), -170.0);
    EXPECT_DOUBLE_EQ(wrapDegrees(-180.0), 180.0);
    EXPECT_DOUBLE_EQ(wrapDegrees(720.0), 0.0);
    EXPECT_NEAR(dollyFactor(2.0), 1.21, 1e-12);
    EXPECT_NEAR(dollyFactor(-1.0) * dollyFactor(1.0), 1.0, 1e-12);
}

} // namespace
