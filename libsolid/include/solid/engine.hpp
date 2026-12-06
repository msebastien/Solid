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

/// @brief A scene, its settings and, unless headless, a camera and a rendering window.
///
/// There are three kinds of engines:
/// - external: draws into the framebuffer of an OpenGL context owned by a GUI toolkit;
/// - offscreen: owns an EGL context and renders to memory (tests, thumbnails, snapshots);
/// - headless: has no window and so no camera nor rendering, only a scene for metadata and
///   options.
///
/// Every engine starts with libsolid's presets, which differ from the f3d defaults: tone
/// mapping on and FXAA anti-aliasing. The f3d caches (HDRI) live in
/// `$XDG_CACHE_HOME/<app ID>/f3d`, or `~/.cache/<app ID>/f3d`, where the app ID is the CMake
/// variable `SOLID_APP_ID` libsolid was built with (`io.github.msebastien.Solid` by default).
///
/// @note Thread safety: an Engine is not thread-safe. It is confined to the thread that owns
///       its OpenGL context. For an external engine, that context must be current for every
///       call, destruction included. Engines of different threads, each used by its own
///       thread, are supported: f3d shares state between all the engines of a process (the
///       current Dear ImGui context, among others), so libsolid runs every f3d call of every
///       engine, creation and destruction included, under one process-wide lock. A call
///       waits for the f3d calls of the other threads in progress: a frame of one engine
///       never overlaps a frame, a load or a destruction of another. The lock is not held
///       between two calls, and it does not change the current OpenGL context of the waiting
///       thread. Costs: with several busy engines their f3d work is serialized (no
///       parallelism gain), and a long model load delays the new frames of the other engines.
///       A Viewer runs its engine on a thread of its own, so that this delays no toolkit
///       thread.
/// @warning An external engine destroyed without its context current is deliberately leaked,
///          with a warning on stderr, because releasing GL resources then would be undefined
///          behavior.
/// @note Failures of f3d never escape as f3d exceptions: they are reported as Error,
///       ContextError or OptionError.
class SOLID_EXPORT Engine {
public:
    /// @brief Creates an engine drawing into the framebuffer bound in the current, toolkit
    ///        owned, OpenGL context of the calling thread.
    ///
    /// The toolkit keeps the ownership of the context, which must outlive the engine.
    /// @param[in] backend The kind of context to look for; Auto probes EGL, then GLX.
    /// @return The engine, which must be used and destroyed on the calling thread.
    /// @throws ContextError if no context of the requested kind is current.
    /// @throws Error if f3d cannot create the engine.
    [[nodiscard]] static std::unique_ptr<Engine>
    createExternal(GlBackend backend = GlBackend::Auto);

    /// @brief Creates an engine with its own offscreen EGL context.
    /// @param[in] width Initial width in pixels, positive.
    /// @param[in] height Initial height in pixels, positive.
    /// @throws Error if a dimension is not positive.
    /// @throws ContextError if no EGL device is usable, or if the window cannot be created.
    [[nodiscard]] static std::unique_ptr<Engine> createOffscreen(int width, int height);

    /// @brief Creates an engine without window nor camera, for metadata and options.
    ///
    /// No OpenGL context is needed.
    /// @throws Error if f3d cannot create the engine.
    [[nodiscard]] static std::unique_ptr<Engine> createHeadless();

    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;
    Engine(Engine&&) = delete;
    Engine& operator=(Engine&&) = delete;
    ~Engine();

    /// @brief Whether the engine has no window (and so no camera, rendering or snapshot).
    [[nodiscard]] bool isHeadless() const noexcept;

    /// @name Model and scene
    /// @{

    /// @brief Loads a model, replacing the current one, and shows it from the front.
    ///
    /// On failure, the scene and camera are untouched for NotFound, UnsupportedFormat and
    /// UnsupportedContent. For ReaderFailed the previous model and camera are restored.
    /// After ModelCleared, the engine holds no model. A headless engine has no camera, so
    /// nothing is framed.
    /// @param[in] path The model file. A relative path is resolved against the current
    ///            directory, and ModelInfo::path is absolute.
    /// @return The loaded model, or the reason why it could not be loaded.
    /// @throws Error if f3d fails in a way that is not a reader failure.
    [[nodiscard]] Result<ModelInfo> open(const std::filesystem::path& path);

    /// @brief The loaded model, if any.
    [[nodiscard]] std::optional<ModelInfo> modelInfo() const;

    /// @brief Description of the current scene: model, options set through libsolid, camera,
    ///        lights.
    /// @see restore()
    [[nodiscard]] SceneModel sceneModel() const;

    /// @brief Replaces the whole state with @p model.
    ///
    /// The engine first goes back to the state of a new one: no model, no light and the
    /// options set through libsolid reset to their defaults. The options, lights and camera
    /// are restored even if the model file cannot be loaded. Options that can no longer be set
    /// are skipped with a warning on stderr. A headless engine ignores the camera.
    /// @param[in] model A scene, typically obtained from sceneModel().
    /// @return Success, or the error of loading the model file.
    /// @throws Error if a light identifier is zero or duplicated, or if the camera pose is
    ///         invalid.
    /// @throws OptionError if a light of @p model has an invalid value.
    [[nodiscard]] Result<void> restore(const SceneModel& model);
    /// @}

    /// @name Rendering
    /// @{

    /// @brief Sets the framebuffer size in device pixels.
    /// @param[in] widthPx Width, positive.
    /// @param[in] heightPx Height, positive.
    /// @throws Error if the engine is headless or if a dimension is not positive.
    void resize(int widthPx, int heightPx);

    /// @brief Draws a frame into the bound framebuffer.
    ///
    /// The OpenGL context of an external engine must be current.
    /// @throws Error if the engine is headless or if rendering fails.
    void render();

    /// @brief Renders the scene to memory.
    /// @param[in] transparentBackground Leaves the background transparent instead of drawing
    ///            it.
    /// @return An RGBA image whose first row is the top of the picture.
    /// @throws Error if the engine is headless or if rendering fails.
    [[nodiscard]] Image snapshot(bool transparentBackground = false);

    /// @brief Renders the scene and writes it as a PNG file.
    /// @param[in] path Destination file, overwritten if it exists.
    /// @param[in] transparentBackground Leaves the background transparent instead of drawing
    ///            it.
    /// @throws Error if the engine is headless, or on rendering or write failure.
    void saveSnapshot(const std::filesystem::path& path, bool transparentBackground = false);
    /// @}

    /// @name Camera and settings
    /// @{

    /// @brief The camera, which stays valid as long as the engine.
    /// @throws Error if the engine is headless.
    [[nodiscard]] CameraController& camera();

    /// @brief Rendering options and lights, which stay valid as long as the engine.
    [[nodiscard]] RenderSettings& settings() noexcept;
    /// @copydoc settings()
    [[nodiscard]] const RenderSettings& settings() const noexcept;
    /// @}

private:
    /// Wraps an engine state made by one of the factories (the constructor is private so that
    /// they are the only way to create an Engine).
    /// @param[in] core The state, not null.
    explicit Engine(std::unique_ptr<internal::EngineCore> core) noexcept;

    /// @cond INTERNAL
    /// Declared before its two views, which keep a reference to it (see internal/engine_core.hpp).
    std::unique_ptr<internal::EngineCore> core_;
    RenderSettings settings_; ///< View on core_.
    CameraController camera_; ///< View on core_.
    /// @endcond
};

} // namespace solid
