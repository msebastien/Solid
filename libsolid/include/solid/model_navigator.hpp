#pragma once

/// @file model_navigator.hpp
/// @brief Browsing of the models located in one directory, like an image viewer.
///
/// File system logic only: nothing here depends on OpenGL or on an Engine.

#include "solid/export.hpp"

#include <cstddef>
#include <filesystem>
#include <functional>
#include <optional>
#include <string_view>
#include <system_error>
#include <vector>

namespace solid {

/// Strict ordering of file names that is ASCII case-insensitive and numeric-aware, so that
/// "m2" sorts before "m10". Names that differ only by case or by leading zeros are ordered by
/// a plain comparison, which makes the order total.
[[nodiscard]] SOLID_EXPORT bool naturalLess(std::string_view lhs, std::string_view rhs) noexcept;

/// Walks through the models of the directory of the current file.
///
/// The directory is listed by setCurrent() and refresh(). next() and previous() reuse that
/// listing, and list the directory again only when a single stat() shows that it changed (or
/// was changed too recently for its time stamp to prove otherwise). Hidden files (leading dot)
/// are skipped. The filter is called during the listings, so it must not block.
///
/// The requested file stays current even if it does not exist, and refresh() makes the nearest
/// neighbor current once the current file has disappeared.
///
/// Thread safety: may be used from any thread, since nothing here touches OpenGL, but an
/// instance is not internally synchronized.
class SOLID_EXPORT ModelNavigator {
public:
    /// Predicate on a file name (without directory) selecting the models.
    using Filter = std::function<bool(std::string_view)>;

    /// Creates a navigator without a current file.
    /// @param filter Selects the files to browse. When empty, Runtime::isNavigableFileName is
    ///        used.
    explicit ModelNavigator(Filter filter = {});

    /// Makes @p file current and lists its directory.
    ///
    /// The file is listed if it exists, whether or not it passes the filter, and even if the
    /// directory cannot be read (see takeScanError()). If it does not exist, it is not listed
    /// but stays current: index() is then where it would be, and next() and previous() go to
    /// its neighbors.
    void setCurrent(const std::filesystem::path& file);

    /// Lists the directory again. A current file that no longer exists gives way to its
    /// nearest neighbor.
    void refresh();

    /// Forgets the current file and the listing.
    void clear() noexcept;

    /// The current file, if any.
    [[nodiscard]] std::optional<std::filesystem::path> current() const;

    /// Moves to the following file, wrapping around.
    /// @return The new current file, or an empty optional if there is none.
    std::optional<std::filesystem::path> next();
    /// Moves to the preceding file, wrapping around.
    /// @return The new current file, or an empty optional if there is none.
    std::optional<std::filesystem::path> previous();

    /// Zero based position of the current file in the listing (0 when empty).
    [[nodiscard]] std::size_t index() const noexcept;
    /// Number of listed files.
    [[nodiscard]] std::size_t count() const noexcept;

    /// Position of @p file in the listing, if it is listed. The directory and the name must
    /// both match.
    [[nodiscard]] std::optional<std::size_t> indexOf(const std::filesystem::path& file) const;

    /// Takes the error that made the last listing incomplete, if any. It is reported once.
    ///
    /// Listing never throws: after an error, the files seen so far (and the current file, if
    /// it exists) are what is listed. A missing directory is an error like another.
    [[nodiscard]] std::optional<std::error_code> takeScanError() noexcept;

private:
    /// Where the current file is in the listing, or would be.
    struct Position {
        std::size_t index; ///< Index in the sorted listing.
        bool found;        ///< Whether a file of that name is listed.
    };
    Position rescan();
    [[nodiscard]] Position locate() const;
    [[nodiscard]] bool isListingFresh() const;
    std::optional<std::filesystem::path> select(std::size_t index);

    Filter filter_;
    std::optional<std::filesystem::path> current_;
    std::optional<std::filesystem::path> pinned_; ///< Requested file, listed even if filtered.
    std::vector<std::filesystem::path> files_;    ///< The listing, sorted with naturalLess().
    std::size_t index_ = 0;                       ///< Position of current_ in files_.

    bool listed_ = false; ///< Whether files_ is a complete enough listing of the directory.
    std::filesystem::file_time_type directoryTime_; ///< Modification time seen by the listing.
    std::filesystem::file_time_type scannedAt_;     ///< When the listing started.
    std::optional<std::error_code> scanError_;      ///< Pending error of the last listing.
};

} // namespace solid
