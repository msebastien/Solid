#pragma once

#include "solid/engine.hpp"

#include <gtest/gtest.h>

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>

namespace solid::test {

/// Whether the tests are built with AddressSanitizer or ThreadSanitizer, which slow the code
/// down enough to void timing bounds and to change how threads interleave.
#if defined(__has_feature)
#if __has_feature(address_sanitizer) || __has_feature(thread_sanitizer)
#define SOLID_TEST_SANITIZED 1
#endif
#endif
#ifdef SOLID_TEST_SANITIZED
inline constexpr bool sanitized = true;
#else
inline constexpr bool sanitized = false;
#endif

inline std::filesystem::path dataFile(std::string_view name) {
    return std::filesystem::path{SOLID_TEST_DATA_DIR} / name;
}

/// Unique directory below TMPDIR (which ctest points into the build tree), removed on exit.
class TempDir {
public:
    TempDir() {
        std::string pattern =
            (std::filesystem::temp_directory_path() / "solid-test-XXXXXX").string();
        if (mkdtemp(pattern.data()) == nullptr) {
            throw std::runtime_error("mkdtemp failed");
        }
        path_ = pattern;
    }
    ~TempDir() {
        std::error_code ignored;
        std::filesystem::remove_all(path_, ignored);
    }
    TempDir(const TempDir&) = delete;
    TempDir& operator=(const TempDir&) = delete;
    TempDir(TempDir&&) = delete;
    TempDir& operator=(TempDir&&) = delete;

    [[nodiscard]] const std::filesystem::path& path() const noexcept {
        return path_;
    }

    std::filesystem::path touch(std::string_view name, std::string_view content = "x") const {
        const auto file = path_ / name;
        std::ofstream{file, std::ios::binary} << content;
        return file;
    }

    [[nodiscard]] std::filesystem::path copy(std::string_view data, std::string_view name) const {
        const auto file = path_ / name;
        std::filesystem::copy_file(dataFile(data), file);
        return file;
    }

private:
    std::filesystem::path path_;
};

/// Changes the permissions of a directory and restores them on exit, so that TempDir can
/// remove it.
class ScopedPermissions {
public:
    ScopedPermissions(std::filesystem::path directory, std::filesystem::perms perms)
        : directory_(std::move(directory)),
          original_(std::filesystem::status(directory_).permissions()) {
        std::filesystem::permissions(directory_, perms);
    }
    ~ScopedPermissions() {
        std::error_code ignored;
        std::filesystem::permissions(directory_, original_, ignored);
    }
    ScopedPermissions(const ScopedPermissions&) = delete;
    ScopedPermissions& operator=(const ScopedPermissions&) = delete;
    ScopedPermissions(ScopedPermissions&&) = delete;
    ScopedPermissions& operator=(ScopedPermissions&&) = delete;

    /// Whether listing @p directory fails with the current permissions.
    [[nodiscard]] static bool cannotList(const std::filesystem::path& directory) {
        std::error_code error;
        const std::filesystem::directory_iterator iterator{directory, error};
        return static_cast<bool>(error);
    }

private:
    std::filesystem::path directory_;
    std::filesystem::perms original_;
};

} // namespace solid::test

/// Declares `engine` as an offscreen engine, skipping the test when EGL is unavailable.
#define SOLID_OFFSCREEN_OR_SKIP(engine, width, height)                                             \
    std::unique_ptr<solid::Engine> engine;                                                         \
    try {                                                                                          \
        engine = solid::Engine::createOffscreen(width, height);                                    \
    } catch (const solid::ContextError& error) {                                                   \
        GTEST_SKIP() << "offscreen EGL rendering is unavailable: " << error.what();                \
    }                                                                                              \
    static_assert(true)
