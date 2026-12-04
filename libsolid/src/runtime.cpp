// Runtime: one-time f3d initialization (plugins, log level), cached format lists and file name
// matching.
//
// All state is process-wide and function-local static, so it is created on first use and
// shared by every module that loads libsolid. Thread safe: initialization is guarded by a
// std::once_flag, and the format lists are immutable once built. The f3d calls here do not take
// the f3d lock of the engines (callF3dUnlocked): they run before any engine exists, or only
// read tables that are immutable afterwards, so a GUI thread asking for the formats never waits
// for a frame.

#include "solid/runtime.hpp"

#include "internal/f3d_boundary.hpp"
#include "internal/render_thread.hpp"

#include "solid/errors.hpp"

#include <f3d/engine.h>
#include <f3d/log.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <iterator>
#include <mutex>
#include <print>
#include <ranges>
#include <set>
#include <system_error>

namespace solid {

// --- Process state ---

/// State written by the first Runtime::initialize() call.
struct RuntimeProcessState final {
    std::once_flag once;
    std::atomic<bool> initialized{false};
    std::vector<std::string> failedPlugins; ///< Written inside `once` only, then read-only.
};

/// The process-wide state, created on first use (a function-local static, so thread-safe) and
/// shared by every module that loads libsolid.
static RuntimeProcessState& runtimeState() {
    static RuntimeProcessState instance;
    return instance;
}

// --- Text helpers ---

/// ASCII lower case; other characters are unchanged, whatever the locale.
static constexpr char asciiLower(char character) noexcept {
    return character >= 'A' && character <= 'Z' ? static_cast<char>(character - 'A' + 'a')
                                                : character;
}

/// ASCII case-insensitive equality.
static bool equalsIgnoringCase(std::string_view lhs, std::string_view rhs) noexcept {
    return std::ranges::equal(lhs, rhs, {}, asciiLower, asciiLower);
}

/// Whether @p fileName ends with `.extension`. A name made of the extension only (".obj") is a
/// hidden file without extension and does not match.
static bool hasExtension(std::string_view fileName, std::string_view extension) noexcept {
    if (extension.empty() || fileName.size() <= extension.size() + 1) {
        return false;
    }
    const std::size_t dot = fileName.size() - extension.size() - 1;
    return fileName[dot] == '.' && equalsIgnoringCase(fileName.substr(dot + 1), extension);
}

// --- Configuration ---

/// Log level from SOLID_LOG_LEVEL; Warning if it is unset or unknown (the latter is reported).
static LogLevel logLevelFromEnvironment() {
    const char* variable = std::getenv("SOLID_LOG_LEVEL");
    if (variable == nullptr) {
        return LogLevel::Warning;
    }
    constexpr std::array<std::pair<std::string_view, LogLevel>, 5> levels{{
        {"debug", LogLevel::Debug},
        {"info", LogLevel::Info},
        {"warning", LogLevel::Warning},
        {"error", LogLevel::Error},
        {"quiet", LogLevel::Quiet},
    }};
    for (const auto& [name, level] : levels) {
        if (equalsIgnoringCase(variable, name)) {
            return level;
        }
    }
    std::println(stderr, "libsolid: warning: unknown SOLID_LOG_LEVEL '{}'", variable);
    return LogLevel::Warning;
}

/// Maps the libsolid log level to the f3d one.
static f3d::log::VerboseLevel toF3dLevel(LogLevel level) noexcept {
    switch (level) {
    case LogLevel::Debug:
        return f3d::log::VerboseLevel::DEBUG;
    case LogLevel::Info:
        return f3d::log::VerboseLevel::INFO;
    case LogLevel::Warning:
        return f3d::log::VerboseLevel::WARN;
    case LogLevel::Error:
        return f3d::log::VerboseLevel::ERROR;
    case LogLevel::Quiet:
        return f3d::log::VerboseLevel::QUIET;
    }
    return f3d::log::VerboseLevel::WARN;
}

/// Directories searched for dynamic plugins, in order: the one compiled in, those of the
/// configuration, then those of SOLID_PLUGIN_PATH (colon separated).
static std::vector<std::filesystem::path> pluginDirectories(const RuntimeConfig& config) {
    std::vector<std::filesystem::path> directories;
    if (constexpr std::string_view compiled = SOLID_F3D_PLUGIN_DIR; !compiled.empty()) {
        directories.emplace_back(compiled);
    }
    directories.insert(directories.end(), config.pluginDirectories.begin(),
                       config.pluginDirectories.end());
    if (const char* variable = std::getenv("SOLID_PLUGIN_PATH"); variable != nullptr) {
        for (const auto part : std::views::split(std::string_view{variable}, ':')) {
            if (const std::string_view directory{part}; !directory.empty()) {
                directories.emplace_back(directory);
            }
        }
    }
    return directories;
}

// --- Plugins and formats ---

/// Loads the dynamic plugins of @p directory. A failure is reported on stderr and appended to
/// @p failed, without aborting. An absent directory is skipped.
static void loadDynamicPlugins(const std::filesystem::path& directory,
                               std::vector<std::string>& failed) {
    std::error_code error;
    if (!std::filesystem::is_directory(directory, error)) {
        return;
    }
    std::vector<std::string> plugins;
    try {
        plugins = f3d::engine::getPluginsList(directory);
    } catch (const std::exception& exception) {
        std::println(stderr, "libsolid: warning: cannot list plugins in '{}': {}",
                     directory.string(), exception.what());
        return;
    }
    for (const std::string& plugin : plugins) {
        try {
            f3d::engine::loadPlugin(plugin, {directory});
        } catch (const std::exception& exception) {
            std::println(stderr, "libsolid: warning: cannot load plugin '{}': {}", plugin,
                         exception.what());
            failed.push_back(plugin);
        }
    }
}

/// Reads the readers of f3d, which must be initialized. Plugins loaded later are not seen.
static std::vector<FormatInfo> readFormats() {
    return internal::callF3dUnlocked("list formats", [] {
        std::vector<FormatInfo> formats;
        for (auto& reader : f3d::engine::getReadersInfo()) {
            formats.push_back({std::move(reader.Name), std::move(reader.Description),
                               std::move(reader.Extensions), std::move(reader.MimeTypes)});
        }
        return formats;
    });
}

/// Whether @p extension is a raster image format, which is a texture or an HDRI rather than a
/// model.
static bool isRasterImageExtension(std::string_view extension) noexcept {
    constexpr std::array<std::string_view, 9> images{"png", "jpg",  "jpeg", "bmp", "tga",
                                                     "tif", "tiff", "hdr",  "exr"};
    return std::ranges::any_of(images,
                               [extension](std::string_view image) {
                                   return equalsIgnoringCase(extension, image);
                               }) ||
           equalsIgnoringCase(extension, "pic");
}

// --- Runtime (runtime.hpp) ---

void Runtime::initialize(const RuntimeConfig& config) {
    std::call_once(runtimeState().once, [&config] {
        // A failure of the static plugins is fatal. Dynamic plugins only appear in
        // failedPlugins().
        internal::callF3dUnlocked("initialize f3d", [&config] {
            f3d::log::setVerboseLevel(
                toF3dLevel(config.logLevel ? *config.logLevel : logLevelFromEnvironment()));
            f3d::engine::autoloadPlugins();
        });
        for (const auto& directory : pluginDirectories(config)) {
            loadDynamicPlugins(directory, runtimeState().failedPlugins);
        }
        // Release/acquire: whoever sees the flag also sees the plugins loaded above.
        runtimeState().initialized.store(true, std::memory_order_release);
    });
}

bool Runtime::isInitialized() noexcept {
    return runtimeState().initialized.load(std::memory_order_acquire);
}

const std::vector<FormatInfo>& Runtime::supportedFormats() {
    initialize();
    static const std::vector<FormatInfo> formats = readFormats();
    return formats;
}

bool Runtime::isSupportedFileName(std::string_view fileName) {
    return std::ranges::any_of(supportedFormats(), [fileName](const FormatInfo& format) {
        return std::ranges::any_of(format.extensions, [fileName](const std::string& extension) {
            return hasExtension(fileName, extension);
        });
    });
}

bool Runtime::isNavigableFileName(std::string_view fileName) {
    // Computed once, so that later calls never reach f3d, whatever the thread.
    static const std::vector<std::string> extensions = [] {
        std::vector<std::string> navigable;
        for (const FormatInfo& format : supportedFormats()) {
            std::ranges::copy_if(
                format.extensions, std::back_inserter(navigable),
                [](const std::string& extension) { return !isRasterImageExtension(extension); });
        }
        return navigable;
    }();
    return std::ranges::any_of(extensions, [fileName](const std::string& extension) {
        return hasExtension(fileName, extension);
    });
}

LibraryInfo Runtime::libraryInfo() {
    initialize();
    return internal::callF3dUnlocked("library information", [] {
        const f3d::engine::libInformation library = f3d::engine::getLibInfo();
        std::set<std::string> plugins;
        for (const auto& reader : f3d::engine::getReadersInfo()) {
            plugins.insert(reader.PluginName);
        }
        return LibraryInfo{
            SOLID_VERSION, library.Version, library.VTKVersion, {plugins.begin(), plugins.end()}};
    });
}

std::vector<std::string> Runtime::failedPlugins() {
    initialize();
    return runtimeState().failedPlugins;
}

void Runtime::joinRenderThreads() noexcept {
    internal::joinRenderThreads();
}

} // namespace solid
