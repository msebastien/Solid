// ModelNavigator: directory listing, natural ordering and cursor movement.
//
// Pure file system code. The listing is sorted once with naturalLess() and reused until a
// cheap stat() of the directory shows that it may be stale.

#include "solid/model_navigator.hpp"

#include "solid/runtime.hpp"

#include <algorithm>
#include <chrono>
#include <string>
#include <system_error>
#include <utility>

namespace solid {

// --- Natural ordering helpers ---

/// Whether @p character is an ASCII digit, whatever the locale.
static constexpr bool isDigit(char character) noexcept {
    return character >= '0' && character <= '9';
}

/// ASCII lower case as an unsigned value, so that comparisons do not depend on the locale.
static constexpr unsigned char foldCase(char character) noexcept {
    return static_cast<unsigned char>(character >= 'A' && character <= 'Z' ? character - 'A' + 'a'
                                                                           : character);
}

/// Consumes the run of digits starting at @p position.
/// @return The digits without their leading zeros, as a view of @p text.
static std::string_view takeNumber(std::string_view text, std::size_t& position) noexcept {
    while (position < text.size() && text[position] == '0') {
        ++position;
    }
    const std::size_t begin = position;
    while (position < text.size() && isDigit(text[position])) {
        ++position;
    }
    return text.substr(begin, position - begin);
}

// --- Listing helpers ---

/// How long a directory must have been left alone for its time stamp to be trusted.
static constexpr std::chrono::seconds unchangedFor{2};

/// Orders paths by file name only: a listing holds the files of a single directory.
static bool nameLess(const std::filesystem::path& lhs, const std::filesystem::path& rhs) {
    return naturalLess(lhs.filename().native(), rhs.filename().native());
}

// --- ModelNavigator (model_navigator.hpp) ---

bool naturalLess(std::string_view lhs, std::string_view rhs) noexcept {
    std::size_t left = 0;
    std::size_t right = 0;
    while (left < lhs.size() && right < rhs.size()) {
        if (isDigit(lhs[left]) && isDigit(rhs[right])) {
            // Numbers are compared as text (length first), so that long ones cannot overflow.
            const std::string_view first = takeNumber(lhs, left);
            const std::string_view second = takeNumber(rhs, right);
            if (first.size() != second.size()) {
                return first.size() < second.size();
            }
            if (first != second) {
                return first < second;
            }
        } else {
            const unsigned char first = foldCase(lhs[left]);
            const unsigned char second = foldCase(rhs[right]);
            if (first != second) {
                return first < second;
            }
            ++left;
            ++right;
        }
    }
    const bool leftDone = left == lhs.size();
    const bool rightDone = right == rhs.size();
    if (leftDone != rightDone) {
        return leftDone;
    }
    return lhs < rhs; // makes the order total for names that differ by case or leading zeros
}

ModelNavigator::ModelNavigator(Filter filter) : filter_(std::move(filter)) {
    if (!filter_) {
        filter_ = &Runtime::isNavigableFileName;
    }
}

void ModelNavigator::setCurrent(const std::filesystem::path& file) {
    std::error_code error;
    std::filesystem::path absolute = std::filesystem::absolute(file, error);
    if (error) {
        absolute = file;
    }
    current_ = std::move(absolute);
    pinned_ = current_;
    // The requested file stays current whether it is listed or not: the caller asked for this
    // very file, and a neighbor must not be shown (or skipped) in its place.
    const Position position = rescan();
    index_ = files_.empty() ? 0 : std::min(position.index, files_.size() - 1);
}

void ModelNavigator::refresh() {
    if (!current_) {
        return;
    }
    const Position position = rescan();
    select(files_.empty() ? 0 : std::min(position.index, files_.size() - 1));
}

void ModelNavigator::clear() noexcept {
    current_.reset();
    pinned_.reset();
    files_.clear();
    index_ = 0;
    listed_ = false;
    scanError_.reset();
}

std::optional<std::filesystem::path> ModelNavigator::current() const {
    return current_;
}

std::optional<std::filesystem::path> ModelNavigator::next() {
    if (!current_) {
        return std::nullopt;
    }
    if (!isListingFresh()) {
        rescan();
    }
    if (files_.empty()) {
        index_ = 0;
        return std::nullopt;
    }
    const Position position = locate();
    // A current file that is not listed leaves its successor at its own position.
    const std::size_t step = position.found ? 1 : 0;
    return select((position.index + step) % files_.size());
}

std::optional<std::filesystem::path> ModelNavigator::previous() {
    if (!current_) {
        return std::nullopt;
    }
    if (!isListingFresh()) {
        rescan();
    }
    if (files_.empty()) {
        index_ = 0;
        return std::nullopt;
    }
    const Position position = locate();
    return select((position.index + files_.size() - 1) % files_.size());
}

std::size_t ModelNavigator::index() const noexcept {
    return index_;
}

std::size_t ModelNavigator::count() const noexcept {
    return files_.size();
}

std::optional<std::size_t> ModelNavigator::indexOf(const std::filesystem::path& file) const {
    const auto place = std::ranges::lower_bound(files_, file, nameLess);
    // The directory is compared too: nameLess() only looks at file names.
    if (place == files_.end() || place->filename() != file.filename() ||
        place->parent_path() != file.parent_path()) {
        return std::nullopt;
    }
    return static_cast<std::size_t>(place - files_.begin());
}

std::optional<std::error_code> ModelNavigator::takeScanError() noexcept {
    return std::exchange(scanError_, std::nullopt);
}

bool ModelNavigator::isListingFresh() const {
    if (!listed_ || !current_) {
        return false;
    }
    std::error_code error;
    const auto stamp = std::filesystem::last_write_time(current_->parent_path(), error);
    // A directory modified during the last seconds may be modified again within the resolution
    // of its time stamp: only an older time stamp proves that nothing changed.
    return !error && stamp == directoryTime_ && scannedAt_ - stamp > unchangedFor;
}

ModelNavigator::Position ModelNavigator::locate() const {
    const std::filesystem::path wanted = current_.value_or(std::filesystem::path{});
    const auto place = std::ranges::lower_bound(files_, wanted, nameLess);
    return {static_cast<std::size_t>(place - files_.begin()),
            place != files_.end() && place->filename() == wanted.filename()};
}

ModelNavigator::Position ModelNavigator::rescan() {
    files_.clear();
    scanError_.reset();
    listed_ = false;
    const std::filesystem::path wanted = current_.value_or(std::filesystem::path{});
    const std::filesystem::path directory = wanted.parent_path();

    // Read before listing: a change made during the listing then makes the stamp stale.
    scannedAt_ = std::filesystem::file_time_type::clock::now();
    std::error_code error;
    directoryTime_ = std::filesystem::last_write_time(directory, error);
    const bool stamped = !error;

    // The error_code overloads keep an unreadable directory from throwing.
    error.clear();
    std::filesystem::directory_iterator iterator{directory, error};
    const std::filesystem::directory_iterator end;
    while (!error && iterator != end) {
        std::error_code typeError;
        if (iterator->is_regular_file(typeError)) {
            const std::filesystem::path& path = iterator->path();
            const std::string name = path.filename().string();
            const bool pinned = pinned_ && path.filename() == pinned_->filename();
            if (pinned || (!name.starts_with('.') && filter_(name))) {
                files_.push_back(path);
            }
        }
        iterator.increment(error);
    }
    if (error) {
        // Incomplete listing: remembered for the caller. The requested file is still known if it
        // can be opened by name (a directory that is traversable but not listable).
        scanError_ = error;
        std::error_code existence;
        if (pinned_ && std::filesystem::is_regular_file(*pinned_, existence) &&
            std::ranges::none_of(files_, [this](const std::filesystem::path& path) {
                return path.filename() == pinned_->filename();
            })) {
            files_.push_back(*pinned_);
        }
    }
    std::ranges::sort(files_, nameLess);
    listed_ = stamped;
    return locate();
}

std::optional<std::filesystem::path> ModelNavigator::select(std::size_t index) {
    if (index >= files_.size()) {
        current_.reset();
        index_ = 0;
    } else {
        index_ = index;
        current_ = files_[index];
    }
    return current_;
}

} // namespace solid
