#pragma once

/// @file runtime.hpp
/// @brief Process-wide initialization: plugins, logging and supported formats.
///
/// The state lives in the shared library, so every module of a process (the Python extension,
/// a Qt plugin) sees the same one.

#include "solid/export.hpp"
#include "solid/types.hpp"

#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace solid {

/// Options of Runtime::initialize.
struct RuntimeConfig {
    /// Extra directories searched for dynamic f3d plugins. Absent directories are skipped.
    /// The SOLID_PLUGIN_PATH environment variable (colon separated) is searched as well.
    std::vector<std::filesystem::path> pluginDirectories;

    /// f3d log level. When unset, the SOLID_LOG_LEVEL environment variable (debug, info,
    /// warning, error or quiet, case-insensitive) is used, else LogLevel::Warning.
    std::optional<LogLevel> logLevel;
};

/// Process-wide state of libsolid: f3d plugins, log level and the supported formats.
///
/// Thread safety: every function may be called from any thread. Initialization runs once, and
/// concurrent callers wait for it to complete.
class SOLID_EXPORT Runtime {
public:
    Runtime() = delete;

    /// Loads the f3d plugins and sets the log level.
    ///
    /// Only the first successful call has an effect; later calls return immediately. Every
    /// other libsolid entry point calls it with a default configuration.
    /// @param config Plugin directories and log level.
    /// @throws Error if f3d cannot be initialized. Dynamic plugins that fail to load are
    ///         reported by failedPlugins() instead.
    static void initialize(const RuntimeConfig& config = {});

    /// Whether initialization has completed.
    [[nodiscard]] static bool isInitialized() noexcept;

    /// All formats that can be loaded. Initializes the runtime if needed.
    /// @return A list that stays valid until the process exits.
    [[nodiscard]] static const std::vector<FormatInfo>& supportedFormats();

    /// Whether @p fileName ends with a supported extension (ASCII case-insensitive).
    /// A name made of an extension only (".obj") is a hidden file and does not match.
    [[nodiscard]] static bool isSupportedFileName(std::string_view fileName);

    /// Like isSupportedFileName(), but excluding raster image formats (textures, HDRIs), which
    /// must not appear while browsing the models of a directory.
    [[nodiscard]] static bool isNavigableFileName(std::string_view fileName);

    /// Versions of the libraries and names of the plugins providing readers.
    [[nodiscard]] static LibraryInfo libraryInfo();

    /// Dynamic plugins that were found but could not be loaded.
    [[nodiscard]] static std::vector<std::string> failedPlugins();
};

} // namespace solid
