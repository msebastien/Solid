// Engine and the rendering half of EngineCore: engine creation, model loading with rollback,
// snapshots and scene restoration.
//
// An Engine is confined to the thread owning its OpenGL context. Every call that formats or
// parses numbers in f3d runs under a CNumericLocale, and every f3d call that can throw runs
// under callF3d(), which also serializes it with the engines of the other threads (the f3d
// lock, see f3d_lock.hpp). The calls that do not go through it take an F3dLock themselves:
// loading a file, testing a file name and destroying the f3d engine.

#include "solid/engine.hpp"

#include "internal/c_numeric_locale.hpp"
#include "internal/engine_core.hpp"
#include "internal/f3d_boundary.hpp"
#include "internal/f3d_lock.hpp"

#include "solid/runtime.hpp"

#include <f3d/context.h>
#include <f3d/image.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <format>
#include <print>
#include <span>
#include <string>
#include <system_error>
#include <utility>

namespace solid {

// --- EngineCore: rendering and scene ---

internal::EngineCore::~EngineCore() {
    // Destroying an f3d engine creates, binds and destroys Dear ImGui contexts, which are
    // process-wide: another engine must not be drawing meanwhile. The members that follow
    // never reach f3d.
    const internal::F3dLock lock;
    engine.reset();
}

f3d::window& internal::EngineCore::window() const {
    if (headless) {
        throw Error("this operation needs a window, but the engine is headless");
    }
    return engine->getWindow();
}

bool internal::EngineCore::renderWindow() const {
    const internal::CNumericLocale locale;
    return internal::callF3d("render", [this] { return window().render(); });
}

void internal::EngineCore::applyPresets() const {
    // Only the settings that differ from the f3d defaults are listed.
    internal::callF3d("apply presets", [this] {
        options().set("render.effect.tone_mapping", true);
        options().set("render.effect.antialiasing.mode", std::string{"fxaa"});
    });
}

void internal::EngineCore::clearScene() {
    internal::callF3d("clear scene", [this] { scene().clear(); });
    // f3d drops every light together with the scene content: they must be added again.
    appliedLights = 0;
    lightsDirty = true;
    model.reset();
}

void internal::EngineCore::loadFile(const std::filesystem::path& path) {
    // scene.add() skips a file that is already in the scene, hence the unconditional clear.
    clearScene();
    const internal::CNumericLocale locale;
    // A raw f3d call: open() reports its exceptions as a reader failure, so it is not wrapped
    // by callF3d(), which would change their type.
    const internal::F3dLock lock;
    scene().add(path);
    const f3d::scene_info_t info = scene().getSceneInfo();
    model = ModelInfo{path, info.numberOfFiles, info.numberOfActors, info.numberOfPoints,
                      info.numberOfCells};
}

// --- Helpers ---

/// Directory of the f3d caches (HDRI): `$XDG_CACHE_HOME/<app ID>/f3d` when that variable is an
/// absolute path, else `~/.cache/<app ID>/f3d`; the app ID is the CMake variable SOLID_APP_ID.
/// @return An empty path if neither is usable, which keeps the f3d default.
static std::filesystem::path cacheDirectory() {
    if (const char* xdg = std::getenv("XDG_CACHE_HOME"); xdg != nullptr) {
        if (const std::filesystem::path path{xdg}; path.is_absolute()) {
            return path / SOLID_APP_ID / "f3d";
        }
    }
    if (const char* home = std::getenv("HOME"); home != nullptr && *home != '\0') {
        return std::filesystem::path{home} / ".cache" / SOLID_APP_ID / "f3d";
    }
    return {};
}

/// Runs @p factory to create the f3d engine of a new EngineCore, initializing the runtime first.
/// @param operation Names the step in error messages.
template <typename Factory>
static std::unique_ptr<internal::EngineCore> makeCore(const char* operation, Factory&& factory) {
    Runtime::initialize();
    auto core = std::make_unique<internal::EngineCore>();
    internal::callF3d(operation, [&] {
        const internal::CNumericLocale locale;
        core->engine = std::make_unique<f3d::engine>(std::forward<Factory>(factory)());
        if (const auto cache = cacheDirectory(); !cache.empty()) {
            core->engine->setCachePath(cache);
        }
    });
    return core;
}

/// Converts the output of f3d into a top-down RGBA image.
///
/// f3d renders bottom-up (OpenGL order) in 8-bit RGB or RGBA: rows are flipped, and a missing
/// alpha channel is filled with 255.
static Image toTopDownRgba(const f3d::image& source) {
    const auto width = static_cast<std::size_t>(source.getWidth());
    const auto height = static_cast<std::size_t>(source.getHeight());
    const auto channels = static_cast<std::size_t>(source.getChannelCount());
    if (source.getChannelType() != f3d::image::ChannelType::BYTE ||
        (channels != 3 && channels != Image::channels)) {
        throw Error("unexpected pixel format of the rendered image");
    }

    Image result{static_cast<int>(width), static_cast<int>(height),
                 std::vector<std::uint8_t>(width * height * Image::channels, 255)};
    const std::span<const std::uint8_t> input{static_cast<const std::uint8_t*>(source.getContent()),
                                              width * height * channels};
    const std::span<std::uint8_t> output{result.pixels};

    for (std::size_t row = 0; row < height; ++row) {
        const auto from = input.subspan((height - 1 - row) * width * channels, width * channels);
        const auto to = output.subspan(row * width * Image::channels, width * Image::channels);
        for (std::size_t column = 0; column < width; ++column) {
            std::ranges::copy(from.subspan(column * channels, channels),
                              to.subspan(column * Image::channels, channels).begin());
        }
    }
    return result;
}

/// Builds the error side of a Result.
static std::unexpected<LoadError> loadError(LoadErrorKind kind, std::string message) {
    return std::unexpected<LoadError>{LoadError{kind, std::move(message)}};
}

// --- Engine ---

Engine::Engine(std::unique_ptr<internal::EngineCore> core) noexcept
    : core_(std::move(core)), settings_(*core_), camera_(*core_) {}

Engine::~Engine() {
    if (!core_->externalContext) {
        return;
    }
    const auto current = internal::currentGlContext(core_->externalContext->backend);
    if (!current || current->handle != core_->externalContext->handle) {
        // Releasing GL resources without their context current is undefined behavior: leak the
        // f3d engine instead.
        [[maybe_unused]] const f3d::engine* leaked = core_->engine.release();
        // std::fputs rather than std::println: a destructor must not throw.
        std::fputs("libsolid: warning: engine destroyed without its OpenGL context current; "
                   "leaking it (release graphics on the GL thread first)\n",
                   stderr);
    }
}

std::unique_ptr<Engine> Engine::createExternal(GlBackend backend) {
    const auto context = internal::currentGlContext(backend);
    if (!context) {
        throw ContextError("no current OpenGL context of the requested kind on this thread");
    }
    auto core = makeCore("create external engine", [&context] {
        return f3d::engine::createExternal(
            context->backend == GlBackend::EGL ? f3d::context::egl() : f3d::context::glx());
    });
    core->externalContext = context;
    core->applyPresets();
    internal::callF3d("enable HDRI cache", [&core] { core->window().setUseHDRICache(true); });
    // The constructor is private, which rules out std::make_unique.
    return std::unique_ptr<Engine>{new Engine(std::move(core))};
}

std::unique_ptr<Engine> Engine::createOffscreen(int width, int height) {
    if (width <= 0 || height <= 0) {
        throw Error("the offscreen size must be positive");
    }
    if (!internal::offscreenEglAvailable()) {
        throw ContextError("offscreen rendering needs an EGL device, and none is usable");
    }
    std::unique_ptr<internal::EngineCore> core;
    try {
        core = makeCore("create offscreen engine", [] { return f3d::engine::createEGL(); });
    } catch (const ContextError&) {
        throw;
    } catch (const Error& error) {
        // Whatever fails while creating a window is a context failure for the caller.
        throw ContextError(error.what());
    }
    core->applyPresets();
    internal::callF3d("configure offscreen window", [&] {
        core->window().setUseHDRICache(true);
        core->window().setSize(width, height);
    });
    return std::unique_ptr<Engine>{new Engine(std::move(core))};
}

std::unique_ptr<Engine> Engine::createHeadless() {
    // createNone() has no window, hence no camera and no rendering.
    auto core = makeCore("create headless engine", [] { return f3d::engine::createNone(); });
    core->headless = true;
    core->applyPresets();
    return std::unique_ptr<Engine>{new Engine(std::move(core))};
}

bool Engine::isHeadless() const noexcept {
    return core_->headless;
}

Result<ModelInfo> Engine::open(const std::filesystem::path& path) {
    std::error_code error;
    const std::filesystem::path file = std::filesystem::absolute(path, error);
    if (path.empty() || error || !std::filesystem::is_regular_file(file, error)) {
        return loadError(LoadErrorKind::NotFound,
                         std::format("'{}' is not a readable file", path.string()));
    }

    // Reject unsupported files before touching the scene, which stays intact.
    f3d::file_availability availability{};
    try {
        const internal::CNumericLocale locale;
        const internal::F3dLock lock;
        availability = core_->scene().supports(file);
    } catch (const std::exception& exception) {
        return loadError(LoadErrorKind::ReaderFailed, exception.what());
    }
    switch (availability) {
    case f3d::file_availability::SUPPORTED:
        break;
    case f3d::file_availability::UNSUPPORTED_EXTENSION:
        return loadError(LoadErrorKind::UnsupportedFormat,
                         std::format("unsupported file format: '{}'", file.string()));
    case f3d::file_availability::UNSUPPORTED_CONTENT:
        return loadError(LoadErrorKind::UnsupportedContent,
                         std::format("unsupported file content: '{}'", file.string()));
    }

    // Rollback state. A failing reader leaves the scene cleared, so the previous model is
    // loaded again, with its camera.
    const std::optional<ModelInfo> previous = core_->model;
    const CameraPose previousPose = core_->pose;
    const bool hadPose = core_->hasPose;

    try {
        core_->loadFile(file);
    } catch (const std::exception& exception) {
        std::string message =
            std::format("failed to load '{}': {}", file.string(), exception.what());
        if (!previous) {
            core_->clearScene(); // nothing to go back to
            return loadError(LoadErrorKind::ReaderFailed, std::move(message));
        }
        try {
            core_->loadFile(previous->path);
            if (!core_->headless && hadPose) {
                core_->pose = previousPose; // loading moved the camera
                core_->applyPose();
            }
        } catch (const std::exception& reloadFailure) {
            core_->clearScene();
            return loadError(LoadErrorKind::ModelCleared,
                             std::format("{}; the previous model could not be reloaded: {}",
                                         message, reloadFailure.what()));
        }
        if (core_->headless) {
            core_->syncLights();
        }
        return loadError(LoadErrorKind::ReaderFailed, std::move(message));
    }

    if (core_->headless) {
        core_->syncLights();
    } else {
        core_->frameModel(orientationOf(StandardView::Front));
    }
    // loadFile() succeeded, so `model` is set.
    return core_->model.value_or(ModelInfo{});
}

std::optional<ModelInfo> Engine::modelInfo() const {
    return core_->model;
}

void Engine::resize(int widthPx, int heightPx) {
    if (widthPx <= 0 || heightPx <= 0) {
        throw Error("the framebuffer size must be positive");
    }
    internal::callF3d("resize", [&] { core_->window().setSize(widthPx, heightPx); });
}

void Engine::render() {
    static_cast<void>(core_->window()); // throws for a headless engine
    core_->syncLights();
    if (!core_->renderWindow()) {
        throw Error("rendering failed");
    }
}

Image Engine::snapshot(bool transparentBackground) {
    static_cast<void>(core_->window());
    core_->syncLights();
    const internal::CNumericLocale locale;
    return internal::callF3d("snapshot", [&] {
        return toTopDownRgba(core_->window().renderToImage(transparentBackground));
    });
}

void Engine::saveSnapshot(const std::filesystem::path& path, bool transparentBackground) {
    static_cast<void>(core_->window());
    core_->syncLights();
    const internal::CNumericLocale locale;
    internal::callF3d("save snapshot",
                      [&] { core_->window().renderToImage(transparentBackground).save(path); });
}

SceneModel Engine::sceneModel() const {
    SceneModel model;
    if (core_->model) {
        model.modelPath = core_->model->path;
    }
    model.options = core_->overrides;
    if (core_->hasPose) {
        model.camera = core_->pose;
    }
    model.lights = core_->lights;
    return model;
}

Result<void> Engine::restore(const SceneModel& model) {
    // Back to the state of a new engine: no model, no light, options reset to their defaults.
    core_->clearScene();
    core_->lights.clear();
    core_->hasPose = false;
    camera_.endGesture();
    const auto previousOverrides = core_->overrides;
    for (const auto& [name, value] : previousOverrides) {
        internal::callF3d("reset option", [&] {
            if (core_->options().isOptional(name)) {
                core_->setOption(name, std::nullopt);
            } else {
                core_->options().reset(name);
                core_->onOptionChanged(name);
            }
        });
    }
    core_->overrides.clear();
    core_->applyPresets();

    for (const auto& [name, value] : model.options) {
        try {
            core_->setOption(name, value);
        } catch (const OptionError& error) {
            std::println(stderr, "libsolid: warning: option '{}' not restored: {}", name,
                         error.what());
        }
    }
    for (const Light& light : model.lights) {
        settings_.addLight(light.state, light.id);
    }

    Result<void> result;
    if (model.modelPath) {
        if (auto loaded = open(*model.modelPath); !loaded) {
            result = std::unexpected<LoadError>{std::move(loaded.error())};
        }
    }
    if (model.camera && !core_->headless) {
        camera_.setPose(*model.camera);
    }
    return result;
}

CameraController& Engine::camera() {
    if (core_->headless) {
        throw Error("a headless engine has no camera");
    }
    return camera_;
}

RenderSettings& Engine::settings() noexcept {
    return settings_;
}

const RenderSettings& Engine::settings() const noexcept {
    return settings_;
}

} // namespace solid
