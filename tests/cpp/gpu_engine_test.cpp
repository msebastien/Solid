// Tests needing offscreen EGL rendering. They are skipped when it is unavailable.
#include "viewer_test_support.hpp"

#include "solid/viewer.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <latch>
#include <mutex>
#include <string>
#include <thread>
#include <variant>
#include <vector>

namespace {

using solid::Engine;
using solid::GestureKind;
using solid::Image;
using solid::test::dataFile;
using solid::test::pumpUntilSettled;
using solid::test::settleTimeout;
using solid::test::TempDir;

constexpr int size = 200;

using Pixel = std::array<int, 4>;

Pixel pixel(const Image& image, int x, int y) {
    const auto offset = (static_cast<std::size_t>(y) * static_cast<std::size_t>(image.width) +
                         static_cast<std::size_t>(x)) *
                        Image::channels;
    return {image.pixels[offset], image.pixels[offset + 1], image.pixels[offset + 2],
            image.pixels[offset + 3]};
}

/// Pixels differing from the top left (background) pixel inside the rows [top, bottom).
struct Blob {
    int count = 0;
    double x = 0.0; ///< Centroid.
    double y = 0.0;
};

Blob foreground(const Image& image, int top, int bottom) {
    const Pixel background = pixel(image, 0, 0);
    Blob blob;
    for (int y = top; y < bottom; ++y) {
        for (int x = 0; x < image.width; ++x) {
            const Pixel current = pixel(image, x, y);
            if (std::abs(current[0] - background[0]) + std::abs(current[1] - background[1]) +
                    std::abs(current[2] - background[2]) >
                24) {
                ++blob.count;
                blob.x += x;
                blob.y += y;
            }
        }
    }
    if (blob.count > 0) {
        blob.x /= blob.count;
        blob.y /= blob.count;
    }
    return blob;
}

Blob foreground(const Image& image) {
    return foreground(image, 0, image.height);
}

/// Number of pixels with a channel differing by more than @p tolerance.
std::size_t differingPixels(const Image& lhs, const Image& rhs, int tolerance = 2) {
    if (lhs.width != rhs.width || lhs.height != rhs.height ||
        lhs.pixels.size() != rhs.pixels.size()) {
        return std::max(lhs.pixels.size(), rhs.pixels.size());
    }
    std::size_t differences = 0;
    for (std::size_t offset = 0; offset < lhs.pixels.size(); offset += Image::channels) {
        for (std::size_t channel = 0; channel < Image::channels; ++channel) {
            if (std::abs(lhs.pixels[offset + channel] - rhs.pixels[offset + channel]) > tolerance) {
                ++differences;
                break;
            }
        }
    }
    return differences;
}

/// Black background and no post-processing, so that pixel tests are exact.
void plainRendering(Engine& engine) {
    engine.settings().setBackgroundColor({0.0, 0.0, 0.0});
    engine.settings().setToneMapping(false);
    engine.settings().setAntialiasing(solid::Antialiasing::None);
}

void load(Engine& engine, const char* name) {
    const auto result = engine.open(dataFile(name));
    ASSERT_TRUE(result) << result.error().message;
}

#define SOLID_GPU_SCENE(engine, name)                                                              \
    SOLID_OFFSCREEN_OR_SKIP(engine, size, size);                                                   \
    plainRendering(*engine);                                                                       \
    load(*engine, name)

TEST(GpuSnapshot, IsTopDownRgba) {
    SOLID_GPU_SCENE(engine, "asym.obj");
    const Image image = engine->snapshot();
    ASSERT_EQ(image.width, size);
    ASSERT_EQ(image.height, size);
    ASSERT_EQ(image.pixels.size(), static_cast<std::size_t>(size) * size * 4);
    EXPECT_EQ(pixel(image, 0, 0), (Pixel{0, 0, 0, 255}));

    // The large triangle of asym.obj is on top, the tiny one at the bottom.
    const Blob top = foreground(image, 0, size / 2);
    const Blob bottom = foreground(image, size / 2, size);
    EXPECT_GT(bottom.count, 0);
    EXPECT_GT(top.count, 10 * bottom.count) << top.count << " vs " << bottom.count;
    EXPECT_NEAR(bottom.x, size / 2.0, 3.0);
}

TEST(GpuSnapshot, HasTheRequestedChannelOrderAndTransparency) {
    SOLID_GPU_SCENE(engine, "asym.obj");
    engine->settings().setBackgroundColor({1.0, 0.0, 0.0});
    EXPECT_EQ(pixel(engine->snapshot(), 0, 0), (Pixel{255, 0, 0, 255}));
    EXPECT_EQ(pixel(engine->snapshot(true), 0, 0)[3], 0);
}

TEST(GpuSnapshot, IsSavedAsPng) {
    SOLID_GPU_SCENE(engine, "asym.obj");
    const TempDir directory;
    const auto file = directory.path() / "snapshot.png";
    engine->saveSnapshot(file);
    ASSERT_TRUE(std::filesystem::exists(file));
    std::ifstream stream{file, std::ios::binary};
    std::array<char, 4> magic{};
    stream.read(magic.data(), magic.size());
    EXPECT_EQ(std::string_view(magic.data(), magic.size()), "\x89PNG");
    EXPECT_THROW(engine->saveSnapshot("/proc/solid/forbidden.png"), solid::Error);
}

TEST(GpuSnapshot, RenderAndResize) {
    SOLID_GPU_SCENE(engine, "asym.obj");
    EXPECT_NO_THROW(engine->render());
    engine->resize(120, 80);
    const Image image = engine->snapshot();
    EXPECT_EQ(image.width, 120);
    EXPECT_EQ(image.height, 80);
    EXPECT_THROW(engine->resize(0, 80), solid::Error);
}

TEST(GpuCamera, HundredOrbitStepsLeaveNoHiddenState) {
    SOLID_GPU_SCENE(engine, "asym.obj");
    auto& camera = engine->camera();
    const solid::CameraPose start = camera.pose();
    const Image initial = engine->snapshot();

    double x = 100.0;
    double y = 100.0;
    camera.beginGesture(GestureKind::Orbit, x, y);
    for (int step = 0; step < 100; ++step) {
        x += 9.0 * std::sin(step * 0.7) + 2.0;
        y += 7.0 * std::cos(step * 1.3);
        camera.updateGesture(x, y);
    }
    camera.endGesture();
    const solid::CameraPose orbited = camera.pose();
    const Image after = engine->snapshot();
    EXPECT_NE(orbited, start);

    // A camera placed directly on the final pose must show the same picture: any roll
    // accumulated by the real camera during the orbit would make them differ.
    SOLID_GPU_SCENE(reference, "asym.obj");
    reference->camera().setPose(orbited);
    EXPECT_LE(differingPixels(after, reference->snapshot()), 5U);

    camera.setPose(start);
    EXPECT_LE(differingPixels(initial, engine->snapshot()), 5U);
}

TEST(GpuCamera, DragDirectionsAndStandardViews) {
    SOLID_GPU_SCENE(engine, "asym.obj");
    auto& camera = engine->camera();
    camera.beginGesture(GestureKind::Orbit, 100.0, 100.0);
    camera.updateGesture(150.0, 120.0); // right and down
    EXPECT_NEAR(camera.pose().azimuthDeg, -45.0, 1e-6);
    EXPECT_NEAR(camera.pose().elevationDeg, 18.0, 1e-6);
    camera.updateGesture(150.0, 5000.0);
    EXPECT_DOUBLE_EQ(camera.pose().elevationDeg, 89.0);
    camera.endGesture();
    const solid::CameraPose ended = camera.pose();
    camera.updateGesture(0.0, 0.0);
    EXPECT_EQ(camera.pose(), ended) << "no movement without a gesture";

    camera.setStandardView(solid::StandardView::Right);
    EXPECT_NEAR(camera.pose().azimuthDeg, 90.0, 1e-6);
    camera.rotate(15.0);
    EXPECT_NEAR(camera.pose().azimuthDeg, 105.0, 1e-6);
    camera.resetView();
    EXPECT_NEAR(camera.pose().azimuthDeg, 0.0, 1e-6);
    EXPECT_NEAR(camera.pose().elevationDeg, 0.0, 1e-6);

    engine->settings().setUpDirection({0.0, 0.0, 1.0});
    EXPECT_NEAR(camera.pose().azimuthDeg, 0.0, 1e-6);
    // With +Z up the XY plane of asym.obj is seen edge-on from the front.
    EXPECT_LT(foreground(engine->snapshot()).count, 500);
    camera.setStandardView(solid::StandardView::Top);
    EXPECT_GT(foreground(engine->snapshot()).count, 1000);

    solid::CameraPose invalid = camera.pose();
    invalid.distance = -1.0;
    EXPECT_THROW(camera.setPose(invalid), solid::Error);
}

void expectPanFollowsTheCursor(bool orthographic) {
    SOLID_GPU_SCENE(engine, "asym.obj");
    engine->camera().setOrthographic(orthographic);
    engine->camera().scroll(-3.0); // margin around the model
    const Blob before = foreground(engine->snapshot());
    engine->camera().beginGesture(GestureKind::Pan, 60.0, 70.0);
    engine->camera().updateGesture(75.0, 80.0);
    engine->camera().updateGesture(80.0, 90.0);
    engine->camera().endGesture();
    const Blob after = foreground(engine->snapshot());
    EXPECT_NEAR(after.x - before.x, 20.0, 1.5);
    EXPECT_NEAR(after.y - before.y, 20.0, 1.5);
    EXPECT_NEAR(after.count, before.count, before.count * 0.05);
}

TEST(GpuCamera, PanFollowsTheCursorInPerspective) {
    expectPanFollowsTheCursor(false);
}

TEST(GpuCamera, PanFollowsTheCursorInOrthographic) {
    expectPanFollowsTheCursor(true);
}

void expectZoom(bool orthographic) {
    SOLID_GPU_SCENE(engine, "asym.obj");
    auto& camera = engine->camera();
    camera.setOrthographic(orthographic);
    camera.scroll(-4.0);
    const solid::CameraPose far = camera.pose();
    const Blob small = foreground(engine->snapshot());
    camera.scroll(2.0);
    const Blob large = foreground(engine->snapshot());
    EXPECT_NEAR(static_cast<double>(large.count) / small.count, std::pow(1.1, 4), 0.12);
    if (orthographic) {
        ASSERT_TRUE(far.orthographicHalfHeight && camera.pose().orthographicHalfHeight);
        EXPECT_NEAR(*far.orthographicHalfHeight / *camera.pose().orthographicHalfHeight, 1.21,
                    1e-3);
    } else {
        EXPECT_NEAR(far.distance / camera.pose().distance, 1.21, 1e-9);
    }

    // Dragging upwards zooms in.
    camera.beginGesture(GestureKind::Dolly, 10.0, 100.0);
    camera.updateGesture(10.0, 90.0);
    camera.endGesture();
    EXPECT_GT(foreground(engine->snapshot()).count, large.count);

    // A pinch keeps the point under its center in place: here the tiny bottom triangle.
    camera.setPose(far);
    const Blob anchor = foreground(engine->snapshot(), size * 2 / 3, size);
    ASSERT_GT(anchor.count, 0);
    camera.pinch(1.2, anchor.x, anchor.y);
    const Blob pinched = foreground(engine->snapshot(), size * 2 / 3, size);
    EXPECT_NEAR(pinched.x, anchor.x, 2.0);
    EXPECT_NEAR(pinched.y, anchor.y, 2.0);
    EXPECT_GT(pinched.count, anchor.count);
}

TEST(GpuCamera, ZoomsInPerspective) {
    expectZoom(false);
}

TEST(GpuCamera, ZoomsInOrthographic) {
    expectZoom(true);
}

TEST(GpuCamera, ProjectionAndEdgesCanBeUnset) {
    SOLID_GPU_SCENE(engine, "cube.obj");
    auto& settings = engine->settings();
    engine->camera().setStandardView(solid::StandardView::Isometric);
    const Image perspective = engine->snapshot();

    engine->camera().setOrthographic(true);
    EXPECT_TRUE(engine->camera().isOrthographic());
    EXPECT_TRUE(engine->camera().pose().orthographicHalfHeight);
    const Image orthographic = engine->snapshot();
    EXPECT_GT(differingPixels(perspective, orthographic), 200U);

    settings.set("scene.camera.orthographic", std::nullopt);
    EXPECT_FALSE(engine->camera().isOrthographic());
    EXPECT_FALSE(engine->camera().pose().orthographicHalfHeight);
    EXPECT_LE(differingPixels(perspective, engine->snapshot()), 400U);

    const Image plain = engine->snapshot();
    settings.set("render.line_width", solid::OptionValue{3.0});
    settings.setEdges(true);
    EXPECT_GT(differingPixels(plain, engine->snapshot()), 100U);
    settings.setEdges(std::nullopt);
    EXPECT_LE(differingPixels(plain, engine->snapshot()), 5U);
}

TEST(GpuOpen, AFailedOpenKeepsThePreviousPictureAndCamera) {
    SOLID_GPU_SCENE(engine, "asym.obj");
    solid::LightState light;
    light.color = {0.0, 1.0, 0.0};
    light.direction = {0.0, 0.0, -1.0};
    engine->settings().addLight(light);
    engine->camera().rotate(30.0);
    engine->camera().scroll(-2.0);
    const solid::CameraPose pose = engine->camera().pose();
    const Image before = engine->snapshot();

    for (const char* name : {"broken.glb", "truncated.ply"}) {
        EXPECT_FALSE(engine->open(dataFile(name))) << name;
        EXPECT_EQ(engine->camera().pose(), pose) << name;
        EXPECT_LE(differingPixels(before, engine->snapshot()), 5U) << name;
    }
}

TEST(GpuOpen, ANewModelIsFramedFromTheFront) {
    SOLID_GPU_SCENE(engine, "asym.obj");
    const Image first = engine->snapshot();
    engine->camera().rotate(80.0);
    engine->camera().scroll(5.0);
    load(*engine, "cube.obj");
    EXPECT_NEAR(engine->camera().pose().azimuthDeg, 0.0, 1e-6);
    load(*engine, "asym.obj");
    EXPECT_LE(differingPixels(first, engine->snapshot()), 5U);
}

solid::LightState coloredLight(const solid::Color& color, double intensity) {
    solid::LightState light;
    light.color = color;
    light.direction = {-0.3, -0.5, -1.0};
    light.intensity = intensity;
    return light;
}

TEST(GpuLights, TheGlobalLightIntensityAppliesToThem) {
    SOLID_GPU_SCENE(engine, "cube.obj");
    auto& settings = engine->settings();
    engine->camera().setStandardView(solid::StandardView::Isometric);

    const auto light = [&](double globalIntensity) {
        settings.removeAllLights();
        settings.setLightIntensity(globalIntensity);
        const Image unlit = engine->snapshot();
        settings.addLight(coloredLight({1.0, 0.0, 0.0}, 1.0));
        return std::pair{unlit, engine->snapshot()};
    };

    // Like the lights of f3d, those of libsolid are switched off by a null global intensity.
    const auto [darkUnlit, darkLit] = light(0.0);
    EXPECT_LE(differingPixels(darkUnlit, darkLit, 1), 5U);
    const auto [normalUnlit, normalLit] = light(1.0);
    EXPECT_GT(differingPixels(normalUnlit, normalLit), 500U);
    // Changing the intensity afterwards, with the light in place, behaves the same.
    settings.setLightIntensity(0.0);
    EXPECT_LE(differingPixels(darkUnlit, engine->snapshot(), 1), 5U);
}

TEST(GpuRestore, ReproducesTheSnapshotAfterTeardownWithLights) {
    solid::SceneModel saved;
    Image before;
    Image withoutLights;
    {
        SOLID_OFFSCREEN_OR_SKIP(engine, size, size);
        engine->settings().setBackgroundColor({0.1, 0.1, 0.1});
        load(*engine, "cube.obj");
        engine->camera().setStandardView(solid::StandardView::Isometric);
        withoutLights = engine->snapshot();

        // A deliberately convoluted history, in the middle of rendered frames.
        auto& settings = engine->settings();
        const auto red = settings.addLight(coloredLight({1.0, 0.0, 0.0}, 0.4));
        engine->render();
        settings.setLightIntensity(1.6);
        engine->render();
        const auto green = settings.addLight(coloredLight({0.0, 1.0, 0.0}, 0.9));
        engine->render();
        settings.removeLight(green);
        settings.updateLight(red, coloredLight({1.0, 0.0, 0.0}, 0.7));
        engine->render();
        settings.setLightIntensity(0.8);
        settings.addLight(coloredLight({0.0, 0.0, 1.0}, 0.5));
        engine->camera().rotate(20.0);
        before = engine->snapshot();
        saved = engine->sceneModel();
        // Stable across repeated frames.
        EXPECT_LE(differingPixels(before, engine->snapshot()), 5U);
    }
    EXPECT_GT(differingPixels(before, withoutLights), 500U) << "the lights are visible";
    ASSERT_EQ(saved.lights.size(), 2U);

    SOLID_OFFSCREEN_OR_SKIP(restored, size, size);
    ASSERT_TRUE(restored->restore(saved));
    EXPECT_EQ(restored->sceneModel(), saved);
    EXPECT_LE(differingPixels(before, restored->snapshot()), 5U);

    // Lights survive a change of model.
    load(*restored, "asym.obj");
    static_cast<void>(restored->snapshot());
    load(*restored, "cube.obj");
    restored->camera().setPose(saved.camera.value_or(solid::CameraPose{}));
    EXPECT_LE(differingPixels(before, restored->snapshot()), 5U);

    // The global intensity still applies to libsolid and default lights afterwards.
    restored->settings().setLightIntensity(2.0);
    const Image brighter = restored->snapshot();
    EXPECT_GT(differingPixels(before, brighter), 500U);
    restored->settings().setLightIntensity(0.8);
    EXPECT_LE(differingPixels(before, restored->snapshot()), 5U);

    // Removing every libsolid light gives the original lighting back.
    restored->settings().removeAllLights();
    restored->settings().setLightIntensity(1.0);
    restored->camera().setStandardView(solid::StandardView::Isometric);
    EXPECT_LE(differingPixels(withoutLights, restored->snapshot()), 5U);
}

TEST(GpuRestore, KeepsTheCameraOfAVanishedModel) {
    const TempDir directory;
    const auto file = directory.copy("asym.obj", "vanishing.obj");
    SOLID_OFFSCREEN_OR_SKIP(engine, size, size);
    ASSERT_TRUE(engine->open(file));
    engine->camera().rotate(33.0);
    const solid::SceneModel saved = engine->sceneModel();
    std::filesystem::remove(file);

    const auto result = engine->restore(saved);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.error().kind, solid::LoadErrorKind::NotFound);
    ASSERT_TRUE(engine->sceneModel().camera);
    EXPECT_NEAR(engine->sceneModel().camera->azimuthDeg, 33.0, 1e-6);
}

TEST(GpuRestore, RestoresAnOrthographicCamera) {
    solid::SceneModel saved;
    Image before;
    {
        SOLID_GPU_SCENE(engine, "asym.obj");
        engine->camera().setOrthographic(true);
        engine->camera().scroll(-3.0);
        engine->camera().rotate(25.0);
        before = engine->snapshot();
        saved = engine->sceneModel();
    }
    SOLID_OFFSCREEN_OR_SKIP(restored, size, size);
    ASSERT_TRUE(restored->restore(saved));
    EXPECT_TRUE(restored->camera().isOrthographic());
    EXPECT_LE(differingPixels(before, restored->snapshot()), 5U);
}

TEST(GpuSettings, HdriSkyboxCanBeSetAndUnset) {
    const TempDir directory;
    const auto file = directory.path() / "sky.hdr";
    {
        // Minimal uncompressed Radiance image of a uniform greenish sky.
        std::ofstream stream{file, std::ios::binary};
        stream << "#?RADIANCE\nFORMAT=32-bit_rle_rgbe\n\n-Y 32 +X 64\n";
        for (int index = 0; index < 32 * 64; ++index) {
            const std::array<char, 4> texel{20, static_cast<char>(200), 20, static_cast<char>(129)};
            stream.write(texel.data(), texel.size());
        }
    }
    SOLID_GPU_SCENE(engine, "asym.obj");
    engine->settings().setHdriFile(file);
    engine->settings().setSkybox(solid::Skybox::Enabled);
    engine->settings().setHdriAmbient(true);
    const Pixel sky = pixel(engine->snapshot(), 0, 0);
    EXPECT_GT(sky[1], 100);
    EXPECT_GT(sky[1], sky[0] + 50);

    engine->settings().setHdriAmbient(false);
    engine->settings().setSkybox(solid::Skybox::Disabled);
    engine->settings().setHdriFile(std::nullopt);
    EXPECT_EQ(pixel(engine->snapshot(), 0, 0), (Pixel{0, 0, 0, 255}));
}

/// Makes an offscreen engine on the render thread of a viewer.
solid::Viewer::EngineFactory offscreen(int side) {
    return [side] { return Engine::createOffscreen(side, side); };
}

TEST(GpuSession, TheFrontendFacadeDrawsAndSurvivesReattaching) {
    SOLID_OFFSCREEN_OR_SKIP(first, size, size);
    solid::Viewer viewer;
    EXPECT_THROW(viewer.attachEngine(std::move(first)), solid::Error)
        << "its context belongs to this thread";
    EXPECT_FALSE(viewer.hasGraphics());
    viewer.requestResize(size, size);
    viewer.requestOpen(dataFile("asym.obj"));
    viewer.attachEngine(offscreen(size));
    ASSERT_TRUE(pumpUntilSettled(viewer)) << viewer.graphicsError().value_or("");
    viewer.beginGesture(GestureKind::Orbit, 10.0, 10.0);
    viewer.updateGesture(20.0, 10.0);
    viewer.updateGesture(60.0, 30.0);
    viewer.endGesture();
    ASSERT_TRUE(pumpUntilSettled(viewer));
    EXPECT_FALSE(viewer.needsRedraw()) << "an offscreen engine presents nothing";
    EXPECT_FALSE(viewer.presentFrame());
    const auto camera = viewer.sceneModel().camera;
    ASSERT_TRUE(camera);
    EXPECT_NEAR(camera->azimuthDeg, -45.0, 1e-6) << "coalesced updates keep the total motion";
    EXPECT_NEAR(camera->elevationDeg, 18.0, 1e-6);
    for (const auto& event : viewer.drainEvents()) {
        EXPECT_FALSE(std::holds_alternative<solid::OperationFailed>(event));
    }

    viewer.releaseGraphics();
    // A new engine, of another size: the last requested size must be applied to it.
    viewer.attachEngine(offscreen(size / 2));
    auto snapshot = viewer.requestSnapshot();
    ASSERT_TRUE(pumpUntilSettled(viewer));
    ASSERT_EQ(snapshot.wait_for(settleTimeout), std::future_status::ready);
    const Image image = snapshot.get();
    EXPECT_EQ(image.width, size);
    EXPECT_GT(foreground(image).count, 0);
    ASSERT_TRUE(viewer.sceneModel().camera);
    EXPECT_NEAR(viewer.sceneModel().camera->azimuthDeg, -45.0, 1e-6);
    EXPECT_EQ(viewer.sceneModel().modelPath, dataFile("asym.obj"));
}

/// Runs @p body on @p count threads that start together, and collects what escapes from them.
/// gtest assertions must not be made on foreign threads, hence the returned messages.
template <typename Body> std::vector<std::string> runConcurrently(int count, const Body& body) {
    std::latch start{count};
    std::mutex mutex;
    std::vector<std::string> failures;
    std::vector<std::jthread> threads;
    for (int index = 0; index < count; ++index) {
        threads.emplace_back([&, index] {
            try {
                start.arrive_and_wait();
                body(index);
            } catch (const std::exception& exception) {
                const std::scoped_lock lock{mutex};
                failures.emplace_back(exception.what());
            }
        });
    }
    threads.clear(); // joins
    return failures;
}

// f3d keeps the current Dear ImGui context in a process-wide variable, and asserts when two
// windows draw at once. Without the process-wide lock of libsolid this aborts the whole
// process (and, in a build of f3d without assertions, corrupts the interface state silently).
TEST(GpuThreads, EnginesOnDifferentThreadsCreateRenderAndDestroyConcurrently) {
    {
        SOLID_OFFSCREEN_OR_SKIP(probe, 16, 16);
    }
    const auto failures = runConcurrently(3, [](int index) {
        for (int round = 0; round < 3; ++round) {
            const auto engine = Engine::createOffscreen(size, size);
            const auto result = engine->open(dataFile(index % 2 == 0 ? "asym.obj" : "cube.obj"));
            if (!result) {
                throw solid::Error(result.error().message);
            }
            for (int frame = 0; frame < 40; ++frame) {
                engine->camera().setStandardView(static_cast<solid::StandardView>(frame % 6));
                engine->settings().setLightIntensity(1.0 + (frame % 5) * 0.25);
                engine->render();
            }
            if (round == 0) {
                static_cast<void>(engine->snapshot());
            }
        }
    });
    for (const std::string& failure : failures) {
        ADD_FAILURE() << failure;
    }
}

TEST(GpuThreads, ViewersOnDifferentThreadsRenderFramesConcurrently) {
    {
        SOLID_OFFSCREEN_OR_SKIP(probe, 16, 16);
    }
    const auto failures = runConcurrently(2, [](int index) {
        solid::Viewer viewer;
        viewer.requestResize(size, size);
        viewer.requestOpen(dataFile(index % 2 == 0 ? "asym.obj" : "cube.obj"));
        viewer.attachEngine(offscreen(size));
        for (int frame = 0; frame < 60; ++frame) {
            viewer.setStandardView(static_cast<solid::StandardView>(frame % 6));
            if (!pumpUntilSettled(viewer)) {
                throw solid::Error("the viewer did not settle");
            }
            for (const auto& event : viewer.drainEvents()) {
                if (const auto* failed = std::get_if<solid::OperationFailed>(&event)) {
                    throw solid::Error(failed->message);
                }
            }
        }
        viewer.releaseGraphics();
        if (!pumpUntilSettled(viewer)) {
            throw solid::Error("the viewer did not detach");
        }
    });
    for (const std::string& failure : failures) {
        ADD_FAILURE() << failure;
    }
}

} // namespace
