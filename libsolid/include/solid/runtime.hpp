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

/// @brief Options of Runtime::initialize.
struct RuntimeConfig {
    /// @brief Extra directories searched for dynamic f3d plugins.
    ///
    /// Absent directories are skipped. The SOLID_PLUGIN_PATH environment variable (colon
    /// separated) is searched as well.
    std::vector<std::filesystem::path> pluginDirectories;

    /// @brief f3d log level.
    ///
    /// When unset, the SOLID_LOG_LEVEL environment variable (debug, info, warning, error or
    /// quiet, case-insensitive) is used, else LogLevel::Warning.
    std::optional<LogLevel> logLevel;
};

/// @brief Process-wide state of libsolid: f3d plugins, log level and the supported formats.
///
/// @note Thread safety: every function may be called from any thread. Initialization runs
///       once, and concurrent callers wait for it to complete.
/// @note The state lives in the shared library: all the modules of a process share one copy.
class SOLID_EXPORT Runtime {
public:
    Runtime() = delete;

    /// @brief Loads the f3d plugins and sets the log level.
    ///
    /// Only the first successful call has an effect; later calls return immediately. Every
    /// other libsolid entry point calls it with a default configuration, so an application that
    /// wants its own configuration must call this function first.
    /// @param[in] config Plugin directories and log level.
    /// @throws Error if f3d cannot be initialized. Dynamic plugins that fail to load are
    ///         reported by failedPlugins() instead.
    /// @see failedPlugins()
    static void initialize(const RuntimeConfig& config = {});

    /// @brief Whether initialization has completed.
    [[nodiscard]] static bool isInitialized() noexcept;

    /// @brief All formats that can be loaded. Initializes the runtime if needed.
    /// @return A list that stays valid, and unchanged, until the process exits.
    /// @throws Error if the runtime cannot be initialized.
    [[nodiscard]] static const std::vector<FormatInfo>& supportedFormats();

    /// @brief Whether @p fileName ends with a supported extension (ASCII case-insensitive).
    ///
    /// A name made of an extension only (".obj") is a hidden file and does not match.
    /// @param[in] fileName A file name, without its directory. No file system access is made.
    /// @throws Error if the runtime cannot be initialized.
    [[nodiscard]] static bool isSupportedFileName(std::string_view fileName);

    /// @brief Like isSupportedFileName(), but excluding raster image formats.
    ///
    /// Textures and HDRIs must not appear while browsing the models of a directory.
    /// @param[in] fileName A file name, without its directory.
    /// @throws Error if the runtime cannot be initialized.
    [[nodiscard]] static bool isNavigableFileName(std::string_view fileName);

    /// @brief Versions of the libraries and names of the plugins providing readers.
    /// @throws Error if the runtime cannot be initialized.
    [[nodiscard]] static LibraryInfo libraryInfo();

    /// @brief Dynamic plugins that were found but could not be loaded.
    ///
    /// Each failure was also reported on stderr. Initializes the runtime if needed.
    /// @return Plugin names, in the order the loads failed.
    /// @throws Error if the runtime cannot be initialized.
    [[nodiscard]] static std::vector<std::string> failedPlugins();

    /// @brief Stops and joins the render thread of every Viewer, attached or not.
    ///
    /// Call it before the toolkit application or its display is destroyed, and before the
    /// process exits. Blocks until the loads in progress end; the requests not started yet are
    /// dropped by the threads that had taken them. Idempotent. It is final: any later attach of
    /// graphics reports GraphicsFailed and starts no thread. Does not initialize the runtime.
    ///
    /// Called on a render thread (by a notifier that thread runs, or by an engine factory), it
    /// joins nothing, since a thread cannot wait for itself: it only requests the stop and
    /// prints a warning, and a later call from another thread joins. This depends on the
    /// thread, not on the caller: from a notifier that a request or an attach runs on the
    /// thread making that call, it joins and blocks like any other call.
    static void joinRenderThreads() noexcept;
};

} // namespace solid
