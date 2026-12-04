// Shared by the tests that drive a Viewer, whose work happens on its render thread.
#pragma once

#include "internal/render_thread_testing.hpp"
#include "test_support.hpp"

#include "solid/runtime.hpp"
#include "solid/viewer.hpp"

#include <chrono>
#include <cmath>
#include <condition_variable>
#include <format>
#include <fstream>
#include <iterator>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <variant>
#include <vector>

namespace solid::test {

/// Whether the tests are built with AddressSanitizer or ThreadSanitizer, which slow the calls
/// down enough to void the timing bounds.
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

/// Long enough for any load of the tests, sanitizers included.
inline constexpr std::chrono::seconds settleTimeout{120};

/// Waits until the requests of @p viewer are applied, presenting the frames it publishes
/// meanwhile: with toolkit graphics, the toolkit context is current and its framebuffer bound.
/// @return Viewer::waitUntilIdle().
inline bool pumpUntilSettled(solid::Viewer& viewer) {
    do {
        if (!viewer.waitUntilIdle(settleTimeout)) {
            return false;
        }
    } while (viewer.needsRedraw() && viewer.presentFrame());
    return true;
}

/// Waits until @p done is true. @return Whether it became true in time.
template <typename Predicate> bool eventually(const Predicate& done) {
    const auto deadline = std::chrono::steady_clock::now() + settleTimeout;
    while (!done()) {
        if (std::chrono::steady_clock::now() > deadline) {
            return false;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds{1});
    }
    return true;
}

/// The events of type Event.
template <typename Event> std::vector<Event> only(const std::vector<solid::ViewerEvent>& events) {
    std::vector<Event> result;
    for (const solid::ViewerEvent& event : events) {
        if (const auto* typed = std::get_if<Event>(&event)) {
            result.push_back(*typed);
        }
    }
    return result;
}

/// The messages of the failures that no test expects.
inline std::string unexpectedFailures(const std::vector<solid::ViewerEvent>& events) {
    std::string result;
    for (const auto& failure : only<solid::OperationFailed>(events)) {
        result += failure.message + '\n';
    }
    for (const auto& failure : only<solid::GraphicsFailed>(events)) {
        result += failure.message + '\n';
    }
    for (const auto& failure : only<solid::LoadFailed>(events)) {
        result += failure.error.message + '\n';
    }
    return result;
}

/// A notifier that counts its calls and can hold the render thread inside it, so that what is
/// requested meanwhile meets a thread that is busy. Calls made by the thread that created the
/// probe (a request notifies on its own thread) are counted but never held.
///
/// The notifier shares the state, since a call may outlive both the probe and the viewer.
class NotifierProbe {
public:
    NotifierProbe() = default;
    ~NotifierProbe() {
        open();
    }
    NotifierProbe(const NotifierProbe&) = delete;
    NotifierProbe& operator=(const NotifierProbe&) = delete;
    NotifierProbe(NotifierProbe&&) = delete;
    NotifierProbe& operator=(NotifierProbe&&) = delete;

    void install(solid::Viewer& viewer) {
        viewer.setNotifier([state = state_] { state->called(); });
    }

    /// The next call from another thread blocks until open(), after @p passing more calls were
    /// let through. A load makes two: one for LoadStarted, one for its outcome.
    void close(int passing = 0) {
        const std::scoped_lock lock{state_->mutex};
        state_->closed = true;
        state_->passing = passing;
    }

    void open() {
        {
            const std::scoped_lock lock{state_->mutex};
            state_->closed = false;
        }
        state_->changed.notify_all();
    }

    /// Waits until a thread is held. @return false on timeout.
    [[nodiscard]] bool waitUntilHeld() {
        std::unique_lock lock{state_->mutex};
        return state_->changed.wait_for(lock, settleTimeout, [this] { return state_->held > 0; });
    }

    /// Calls made by other threads than the creator of the probe.
    [[nodiscard]] int foreignCalls() const {
        const std::scoped_lock lock{state_->mutex};
        return state_->foreign;
    }

    /// Calls made by the creator of the probe.
    [[nodiscard]] int ownCalls() const {
        const std::scoped_lock lock{state_->mutex};
        return state_->own;
    }

    /// Waits for more than @p count foreign calls. @return false after @p timeout.
    [[nodiscard]] bool waitForForeignCall(int count, std::chrono::milliseconds timeout) {
        std::unique_lock lock{state_->mutex};
        return state_->changed.wait_for(lock, timeout,
                                        [this, count] { return state_->foreign > count; });
    }

private:
    struct State {
        mutable std::mutex mutex;
        std::condition_variable changed;
        const std::thread::id creator = std::this_thread::get_id();
        bool closed = false;
        int passing = 0;
        int held = 0;
        int own = 0;
        int foreign = 0;

        void called() {
            std::unique_lock lock{mutex};
            if (std::this_thread::get_id() == creator) {
                ++own;
                return;
            }
            ++foreign;
            if (closed && passing > 0) {
                --passing;
            } else if (closed) {
                ++held;
                changed.notify_all();
                changed.wait(lock, [this] { return !closed; });
                --held;
            }
            changed.notify_all();
        }
    };

    std::shared_ptr<State> state_ = std::make_shared<State>();
};

/// Releases the graphics and waits for the release, its notification included: the thread
/// makes that last call after waitUntilIdle() may have returned, so a probe closed next could
/// otherwise catch it instead of the call meant.
[[nodiscard]] inline bool releaseAndWait(solid::Viewer& viewer, NotifierProbe& probe) {
    const int calls = probe.foreignCalls();
    viewer.releaseGraphics();
    return pumpUntilSettled(viewer) && probe.waitForForeignCall(calls, settleTimeout);
}

/// Joins every render thread when it goes, then lets new ones start again. Declare it after
/// the toolkit context of a test, so that the threads end before the context goes.
class RenderThreadsJoined {
public:
    RenderThreadsJoined() = default;
    ~RenderThreadsJoined() {
        solid::Runtime::joinRenderThreads();
        solid::internal::resetRenderThreadShutdownForTests();
    }
    RenderThreadsJoined(const RenderThreadsJoined&) = delete;
    RenderThreadsJoined& operator=(const RenderThreadsJoined&) = delete;
    RenderThreadsJoined(RenderThreadsJoined&&) = delete;
    RenderThreadsJoined& operator=(RenderThreadsJoined&&) = delete;
};

/// How long @p operation takes.
template <typename Operation> std::chrono::milliseconds timed(const Operation& operation) {
    const auto start = std::chrono::steady_clock::now();
    operation();
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() -
                                                                 start);
}

/// Writes an OBJ wavy square of 2 * side * side triangles, which takes long to load: the text
/// is parsed by the reader. 500 gives about 20 MB.
inline void writeLargeModel(const std::filesystem::path& file, int side) {
    std::ofstream stream{file, std::ios::binary};
    std::string text;
    const auto flush = [&stream, &text] {
        stream.write(text.data(), static_cast<std::streamsize>(text.size()));
        text.clear();
    };
    for (int row = 0; row <= side; ++row) {
        for (int column = 0; column <= side; ++column) {
            const double x = static_cast<double>(column) / side;
            const double y = static_cast<double>(row) / side;
            std::format_to(std::back_inserter(text), "v {:.6f} {:.6f} {:.6f}\n", x, y,
                           0.1 * std::sin(20.0 * x) * std::cos(20.0 * y));
        }
        flush();
    }
    for (int row = 0; row < side; ++row) {
        for (int column = 0; column < side; ++column) {
            const int first = row * (side + 1) + column + 1;
            const int above = first + side + 1;
            std::format_to(std::back_inserter(text), "f {} {} {}\nf {} {} {}\n", first, first + 1,
                           above + 1, first, above + 1, above);
        }
        flush();
    }
    if (!stream) {
        throw std::runtime_error("cannot write the large model");
    }
}

} // namespace solid::test
