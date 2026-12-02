#pragma once

/// @file engine.hpp
/// @brief Synchronous rendering engine: one scene, its settings and its camera.
///
/// An Engine wraps one f3d engine. Applications normally use it through Viewer, which adds
/// request queuing and thread safety.

#include "solid/camera_controller.hpp"
#include "solid/errors.hpp"
#include "solid/export.hpp"
#include "solid/render_settings.hpp"
#include "solid/scene_model.hpp"
#include "solid/types.hpp"

#include <filesystem>
#include <memory>
#include <optional>

namespace solid {

namespace internal {
/// @cond INTERNAL
/// Opaque here: defined in the private header internal/engine_core.hpp, never installed.
struct EngineCore;
/// @endcond
} // namespace internal

/// A scene, its settings and, unless headless, a camera and a rendering window.
///
/// There are three kinds of engines:
/// - external: draws into the framebuffer of an OpenGL context owned by a GUI toolkit;
/// - offscreen: owns an EGL context and renders to memory (tests, thumbnails, snapshots);
/// - headless: has no window and so no camera nor rendering, only a scene for metadata and
///   options.
///
/// Thread safety: not thread-safe. An Engine is confined to the thread that owns its OpenGL
/// context. For an external engine, that context must be current for every call, destruction
/// included. An external engine destroyed without its context current is deliberately leaked,
/// with a warning on stderr, because releasing GL resources then would be undefined behavior.
class SOLID_EXPORT Engine {
public:
    /// Creates an engine drawing into the framebuffer bound in the current, toolkit owned,
    /// OpenGL context of the calling thread.
    /// @param backend The kind of context to look for; Auto probes EGL, then GLX.
    /// @throws ContextError if no context of the requested kind is current.
    [[nodiscard]] static std::unique_ptr<Engine>
    createExternal(GlBackend backend = GlBackend::Auto);

    /// Creates an engine with its own offscreen EGL context.
    /// @param width Initial width in pixels, positive.
    /// @param height Initial height in pixels, positive.
    /// @throws ContextError if no EGL device is usable.
    /// @throws Error if a dimension is not positive.
    [[nodiscard]] static std::unique_ptr<Engine> createOffscreen(int width, int height);

    /// Creates an engine without window nor camera, for metadata and options.
    [[nodiscard]] static std::unique_ptr<Engine> createHeadless();

    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;
    Engine(Engine&&) = delete;
    Engine& operator=(Engine&&) = delete;
    ~Engine();

    /// Whether the engine has no window (and so no camera, rendering or snapshot).
    [[nodiscard]] bool isHeadless() const noexcept;

    /// @name Model and scene
    /// @{

    /// Loads a model, replacing the current one, and shows it from the front.
    ///
    /// On failure, the scene and camera are untouched for NotFound, UnsupportedFormat and
    /// UnsupportedContent. For ReaderFailed the previous model and camera are restored.
    /// After ModelCleared, the engine holds no model.
    /// @return The loaded model, or the reason why it could not be loaded.
    [[nodiscard]] Result<ModelInfo> open(const std::filesystem::path& path);

    /// The loaded model, if any.
    [[nodiscard]] std::optional<ModelInfo> modelInfo() const;

    /// Description of the current scene: model, options set through libsolid, camera, lights.
    [[nodiscard]] SceneModel sceneModel() const;

    /// Replaces the whole state with @p model.
    ///
    /// The options, lights and camera are restored even if the model file cannot be loaded.
    /// Options that can no longer be set are skipped with a warning on stderr.
    /// @return Success, or the error of loading the model file.
    [[nodiscard]] Result<void> restore(const SceneModel& model);
    /// @}

    /// @name Rendering
    /// @{

    /// Sets the framebuffer size in device pixels.
    /// @throws Error if the engine is headless or if a dimension is not positive.
    void resize(int widthPx, int heightPx);

    /// Draws a frame into the bound framebuffer.
    /// @throws Error if the engine is headless or if rendering fails.
    void render();

    /// Renders the scene to memory.
    /// @param transparentBackground Leaves the background transparent instead of drawing it.
    /// @return An RGBA image whose first row is the top of the picture.
    /// @throws Error if the engine is headless or if rendering fails.
    [[nodiscard]] Image snapshot(bool transparentBackground = false);

    /// Renders the scene and writes it as a PNG file.
    /// @throws Error if the engine is headless, or on rendering or write failure.
    void saveSnapshot(const std::filesystem::path& path, bool transparentBackground = false);
    /// @}

    /// @name Camera and settings
    /// @{

    /// The camera, which stays valid as long as the engine.
    /// @throws Error if the engine is headless.
    [[nodiscard]] CameraController& camera();

    /// Rendering options and lights.
    [[nodiscard]] RenderSettings& settings() noexcept;
    /// @copydoc settings()
    [[nodiscard]] const RenderSettings& settings() const noexcept;
    /// @}

private:
    explicit Engine(std::unique_ptr<internal::EngineCore> core) noexcept;

    std::unique_ptr<internal::EngineCore> core_; ///< Defined in the private header engine_core.hpp.
    RenderSettings settings_;
    CameraController camera_;
};

} // namespace solid
