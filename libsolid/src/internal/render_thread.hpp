#pragma once

/// @cond INTERNAL
/// @file render_thread.hpp
/// @brief Private: the state a Viewer shares with its render threads, and the threads' registry.
/// @internal
///
/// Ownership. A Viewer holds a std::shared_ptr<ViewerState>, and so does every render thread it
/// started: a thread can outlive its Viewer (the destructor never joins), and nothing a thread
/// uses is a member of Viewer. ViewerState lasts as long as the Viewer; a RenderSession is one
/// attach of graphics, with the engine, the shared GL context and the frame ring of one thread.
/// The request queue lives in ViewerState, since it is kept while graphics are detached.
///
/// Queued commands never capture the state (it owns them: that would be a cycle). It is handed
/// to them when they run, see ViewerCommandTarget.
///
/// Session lifecycle. The toolkit thread creates the session (and, for a toolkit context, the
/// shared context and the ring) and starts the thread. The thread waits for its predecessor if
/// there is one still detaching, creates the engine, loops, then destroys the engine, the ring's
/// writer side and the context, and only then sets `done`. Three flags end the loop:
/// - `releaseRequested` (Viewer::releaseGraphics): commands already taken still run, the rest
///   stays queued for the next engine, the scene is saved;
/// - `stopRequested` (Runtime::joinRenderThreads): as above, but the commands taken and not
///   started yet are dropped, so that the wait is that of the load in progress only;
/// - `ViewerState::abandoned` (~Viewer, all the sessions of the viewer): like stopRequested,
///   and nothing is saved.
///
/// Locks, in order: ViewerState::navigatorMutex, then ViewerState::mutex, then the mutexes of the
/// FrameRing. The registry mutex is taken before ViewerState::mutex. None of them is held while
/// f3d runs or while a callback is called.
///
/// Condition variables, both used with ViewerState::mutex: `work` wakes render threads (any
/// request, a release, a frame taken by the toolkit); `settled` wakes Viewer::waitUntilIdle().
/// `RenderSession::done` is an atomic that a successor thread waits on.

#include "internal/frame_ring.hpp"
#include "internal/render_thread_testing.hpp"
#include "internal/shared_gl_context.hpp"

#include "solid/engine.hpp"
#include "solid/model_navigator.hpp"
#include "solid/viewer.hpp"

#include <atomic>
#include <condition_variable>
#include <cstdint>
#include <deque>
#include <filesystem>
#include <functional>
#include <future>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace solid::internal {

struct ViewerState;

/// @brief How the queue treats a command when it is pushed.
enum class ViewerCommandKind : std::uint8_t {
    Open,          ///< Replaces any pending open command.
    GestureUpdate, ///< Replaces a directly preceding update.
    Other          ///< Kept as is, in order.
};

/// @brief What a command works on, valid during its call only. Render thread.
struct ViewerCommandTarget {
    // NOLINTBEGIN(cppcoreguidelines-avoid-const-or-ref-data-members): lives for one call
    Engine& engine;
    ViewerState& state;
    std::vector<ViewerEvent>& events; ///< Published together after the batch.
    // NOLINTEND(cppcoreguidelines-avoid-const-or-ref-data-members)
};

/// @brief A queued operation on the engine.
struct ViewerCommand final {
    ViewerCommandKind kind;
    /// Runs on the render thread, with no lock held. Must not own the ViewerState.
    std::function<void(const ViewerCommandTarget&)> apply;
    std::filesystem::path file{}; ///< Open only: the file to load, announced beforehand.
};

/// @brief A Viewer::requestSnapshot() that is not answered yet.
struct ViewerSnapshotRequest final {
    bool transparentBackground = false;
    std::promise<Image> result;
};

/// @brief Fails every request of @p requests with an Error saying @p reason.
void failSnapshots(std::vector<ViewerSnapshotRequest>& requests, const char* reason) noexcept;

/// @brief One attach of graphics to a Viewer, run by one thread.
struct RenderSession final {
    // Set before the thread starts; afterwards the render thread's only.
    std::unique_ptr<SharedGlContext> context;   ///< Toolkit graphics only.
    std::unique_ptr<Engine> engine;             ///< Attached headless engine, until adopted.
    Viewer::EngineFactory factory;              ///< Creates the engine, if set.
    std::shared_ptr<RenderSession> predecessor; ///< Still detaching: wait for it.

    /// Toolkit graphics only. Set before the thread starts and never reassigned, so both
    /// threads may follow the pointer; FrameRing does its own locking.
    std::unique_ptr<FrameRing> ring;

    // Guarded by ViewerState::mutex.
    bool attachPending = false;    ///< The thread has not created its engine yet.
    bool releaseRequested = false; ///< See the file comment for these two.
    bool stopRequested = false;
    bool idle = false;      ///< The thread found nothing to do and waits.
    bool frameOwed = false; ///< A frame waits for the toolkit to take the published one.
    /// The thread holds a load it has not published the outcome of, or has one to restore.
    /// Cleared with the events of the batch, under the same lock.
    bool loading = false;
    std::optional<std::pair<int, int>> appliedSize; ///< The size the thread has seen.

    /// Set (under ViewerState::mutex) once the engine and the GL objects are destroyed.
    std::atomic<bool> done{false};
    /// Last thing the thread does: joining it will not wait for anything of ours.
    std::atomic<bool> exited{false};
};

/// @brief The state of a Viewer, shared with its render threads.
struct ViewerState final {
    explicit ViewerState(ModelNavigator::Filter filter)
        : defaultFilter(!filter), navigator(std::move(filter)) {}

    // --- Navigation ---

    const bool defaultFilter;          ///< Whether navigator uses the f3d formats.
    mutable std::mutex navigatorMutex; ///< Guards navigator, loadedState and failed.
    ModelNavigator navigator;          ///< Browsing cursor: the file last requested.
    /// State of the model actually shown, kept while the cursor's file could not be loaded.
    std::optional<NavigatorState> loadedState;
    std::optional<std::filesystem::path> failed; ///< The cursor's file, if its load failed.

    // --- Requests and results, guarded by mutex ---

    mutable std::mutex mutex;
    std::condition_variable work;
    std::condition_variable settled;
    std::deque<ViewerCommand> commands;      ///< Commands in request order.
    std::optional<std::pair<int, int>> size; ///< Latest requested size.
    std::vector<ViewerSnapshotRequest> snapshots;
    std::vector<ViewerEvent> events;                       ///< Not drained yet.
    std::shared_ptr<const std::function<void()>> notifier; ///< Shared, to be called unlocked.
    SceneModel scene;                                      ///< Last published scene.
    LightId nextLightId = 1;
    std::optional<std::string> graphicsError; ///< Latched: no attach is accepted any more.
    std::shared_ptr<RenderSession> session;   ///< The latest attach, if any.
    bool abandoned = false;                   ///< The Viewer was destroyed.
    bool attachRefused = false;               ///< attachGraphics() threw: nothing will load.
    /// releaseGraphics() was called and no open requested since: the queued ones are kept, but
    /// do not count as loading until the next attach.
    bool releasedSinceOpen = false;

    /// @brief Calls the notifier, if any. The caller holds no lock. Whatever it throws is
    ///        logged and dropped.
    void notify() noexcept;
};

/// @brief Whether a load is running or waits for a thread that will run it. Requires
///        ViewerState::mutex.
/// @see Viewer::isLoading()
[[nodiscard]] bool viewerLoading(const ViewerState& state) noexcept;

/// @brief Installs @p session as the one of @p state and starts its thread.
///
/// A previous session that is still detaching becomes its predecessor. Finished threads of the
/// process are reaped.
/// @return false, with nothing changed, once joinRenderThreads() has been called.
/// @throws Error if the thread cannot be started (nothing changed).
[[nodiscard]] bool startRenderThread(const std::shared_ptr<ViewerState>& state,
                                     std::shared_ptr<RenderSession> session);

/// @brief Stops and joins every render thread, and refuses new ones from then on.
///
/// Idempotent. Called on a render thread (by a notifier running there, or an engine factory), it
/// requests the stop but joins nothing; on any other thread it joins.
void joinRenderThreads() noexcept;

/// @brief Whether joinRenderThreads() has been called.
[[nodiscard]] bool renderThreadsShutDown() noexcept;

} // namespace solid::internal

/// @endcond
