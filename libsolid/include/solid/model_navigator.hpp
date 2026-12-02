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

/// @brief Strict ordering of file names that is ASCII case-insensitive and numeric-aware, so
///        that "m2" sorts before "m10".
///
/// Names that differ only by case or by leading zeros are ordered by a plain comparison, which
/// makes the order total. It does not depend on the process locale.
/// @param[in] lhs First file name, without directory.
/// @param[in] rhs Second file name, without directory.
/// @return Whether @p lhs sorts strictly before @p rhs.
[[nodiscard]] SOLID_EXPORT bool naturalLess(std::string_view lhs, std::string_view rhs) noexcept;

/// @brief Walks through the models of the directory of the current file.
///
/// The directory is listed by setCurrent() and refresh(). next() and previous() reuse that
/// listing, and list the directory again only when a single stat() shows that it changed (or
/// was changed too recently for its time stamp to prove otherwise). Hidden files (leading dot)
/// are skipped. The filter is called during the listings, so it must not block.
///
/// The requested file stays current even if it does not exist, and refresh() makes the nearest
/// neighbor current once the current file has disappeared.
///
/// Listing never throws. A directory that cannot be read completely is reported once, by
/// takeScanError().
///
/// @note Thread safety: may be used from any thread, since nothing here touches OpenGL, but an
///       instance is not internally synchronized.
class SOLID_EXPORT ModelNavigator {
public:
    /// @brief Predicate on a file name (without directory) selecting the models.
    using Filter = std::function<bool(std::string_view)>;

    /// @brief Creates a navigator without a current file.
    /// @param[in] filter Selects the files to browse. When empty, Runtime::isNavigableFileName
    ///            is used.
    explicit ModelNavigator(Filter filter = {});

    /// @brief Makes @p file current and lists its directory.
    ///
    /// The file is listed if it exists, whether or not it passes the filter, and even if the
    /// directory cannot be read (see takeScanError()). If it does not exist, it is not listed
    /// but stays current: index() is then where it would be, and next() and previous() go to
    /// its neighbors.
    /// @param[in] file The file to show; its directory is the one browsed.
    void setCurrent(const std::filesystem::path& file);

    /// @brief Lists the directory again.
    ///
    /// A current file that no longer exists gives way to its nearest neighbor.
    void refresh();

    /// @brief Forgets the current file and the listing.
    void clear() noexcept;

    /// @brief The current file, if any.
    [[nodiscard]] std::optional<std::filesystem::path> current() const;

    /// @brief Moves to the following file, wrapping around.
    /// @return The new current file, or an empty optional if there is none.
    std::optional<std::filesystem::path> next();
    /// @brief Moves to the preceding file, wrapping around.
    /// @return The new current file, or an empty optional if there is none.
    std::optional<std::filesystem::path> previous();

    /// @brief Zero based position of the current file in the listing (0 when empty).
    [[nodiscard]] std::size_t index() const noexcept;
    /// @brief Number of listed files.
    [[nodiscard]] std::size_t count() const noexcept;

    /// @brief Position of @p file in the listing, if it is listed.
    ///
    /// The directory and the name must both match.
    /// @param[in] file The file to look for.
    [[nodiscard]] std::optional<std::size_t> indexOf(const std::filesystem::path& file) const;

    /// @brief Takes the error that made the last listing incomplete, if any.
    ///
    /// It is reported once. After an error, the files seen so far (and the current file, if it
    /// exists) are what is listed. A missing directory is an error like another.
    /// @return The error, or an empty optional if the last listing was complete or the error
    ///         was already taken.
    [[nodiscard]] std::optional<std::error_code> takeScanError() noexcept;

private:
    /// @cond INTERNAL
    /// Where the current file is in the listing, or would be.
    struct Position {
        std::size_t index; ///< Index in the sorted listing.
        bool found;        ///< Whether a file of that name is listed.
    };
    /// Lists the directory again, keeping `pinned_` in it. @return Where `current_` is.
    Position rescan();
    /// Where `current_` is in the present listing, without listing again.
    [[nodiscard]] Position locate() const;
    /// Whether the listing may be reused: the directory time stamp is unchanged and old enough.
    [[nodiscard]] bool isListingFresh() const;
    /// Makes the file at @p index current. @return It, or an empty optional if the listing is
    /// empty.
    std::optional<std::filesystem::path> select(std::size_t index);

    Filter filter_;                                ///< Never empty: defaulted by the constructor.
    std::optional<std::filesystem::path> current_; ///< Absolute path of the current file.
    std::optional<std::filesystem::path> pinned_;  ///< Requested file, listed even if filtered.
    std::vector<std::filesystem::path> files_;     ///< The listing, sorted with naturalLess().
    std::size_t index_ = 0;                        ///< Position of current_ in files_.

    bool listed_ = false; ///< Whether files_ is a complete enough listing of the directory.
    std::filesystem::file_time_type directoryTime_; ///< Modification time seen by the listing.
    std::filesystem::file_time_type scannedAt_;     ///< When the listing started.
    std::optional<std::error_code> scanError_;      ///< Pending error of the last listing.
    /// @endcond
};

} // namespace solid
