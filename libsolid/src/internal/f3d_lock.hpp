#pragma once

/// @cond INTERNAL
/// @file f3d_lock.hpp
/// @brief Private: the process-wide lock that serializes the work of every f3d engine.
/// @internal
///
/// Why. f3d and the libraries it embeds keep state that is shared by every engine of the
/// process, whichever thread and OpenGL context it uses. The one that is known to break is the
/// current Dear ImGui context, a plain global of libf3d: the constructor of an engine creates
/// and destroys contexts, every frame binds the context of its renderer and calls
/// `ImGui::NewFrame()`, and the destructor of an engine destroys the current one. Two engines
/// on two threads (two Qt Quick windows, each rendering on its own render thread) interleave
/// these steps, and f3d aborts in `ImGui::NewFrame()` or draws with the wrong context. The
/// output window, the log and the function tables of the OpenGL loader are global too.
///
/// What. Everything that reaches f3d for an engine runs under one recursive mutex:
/// - every callF3d(), hence creation, resizing, rendering, snapshots and option changes;
/// - the loading of a model and the test of a file name;
/// - the destruction of the f3d engine (EngineCore::~EngineCore()).
/// Not covered, on purpose: Runtime (it initializes f3d before any engine exists and only reads
/// the static tables afterwards) and a few reads of the state of one engine, namely the
/// coordinate conversions of the camera controller and the option queries of the render
/// settings. They are not known to reach the ImGui context or any other state shared between
/// engines. A new call that renders, creates, loads or destroys must still take the lock.
///
/// Contract of the lock.
/// - It is the innermost lock of libsolid. Code that holds it must not take a Viewer mutex, nor
///   call a notifier or any other callback, nor call into the toolkit. Today nothing under it
///   does: f3d never calls back into libsolid, and Viewer calls f3d with none of its own
///   locks held.
/// - It is recursive, because libsolid operations nest (restoring a scene opens a file, sets
///   options and renders).
/// - It is held for one f3d call, not for one frame: the frame of one engine is atomic with
///   respect to the others (a render is a single f3d call), and a multi-step operation lets
///   other engines in between its steps, which is harmless since engines share no state that
///   libsolid owns.
/// - It does not change which OpenGL context is current. A thread makes its context current
///   before using f3d and f3d draws without switching contexts, so a thread that waits for the
///   lock keeps its own context current and uses it after the wait.
/// - A Viewer does not take it on the calling thread: its engine lives on its render thread
///   (internal/render_thread.hpp), and the toolkit thread only copies finished frames
///   (FrameRing), so a toolkit never waits for a load or for another window's frame. The one
///   exception: an engine that Viewer::attachEngine() refuses is destroyed on the caller.
///
/// Maintenance: a new call into f3d that touches an engine goes through callF3d(), which takes
/// the lock. Code that cannot, such as a destructor, declares an F3dLock.

#include <mutex>

namespace solid::internal {

/// @brief Scoped ownership of the process-wide f3d lock.
/// @internal
///
/// Blocks until the lock is free. Recursive: the thread that owns the lock may declare more
/// guards. Never throws.
/// @note The lock is intentionally never destroyed: an engine may be destroyed while the
///       process exits (Python finalization, static destruction), and a destroyed mutex would
///       make that undefined behavior.
class F3dLock {
public:
    F3dLock();
    ~F3dLock();

    F3dLock(const F3dLock&) = delete;
    F3dLock& operator=(const F3dLock&) = delete;
    F3dLock(F3dLock&&) = delete;
    F3dLock& operator=(F3dLock&&) = delete;

private:
    std::unique_lock<std::recursive_mutex> lock_;
};

} // namespace solid::internal

/// @endcond
