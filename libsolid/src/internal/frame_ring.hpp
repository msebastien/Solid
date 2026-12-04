#pragma once

/// @cond INTERNAL
/// @file frame_ring.hpp
/// @brief Private: hands finished frames from a render thread to the toolkit thread.
/// @internal
///
/// Three RGBA8 textures shared by the two contexts of a share group. At any time:
/// - the writer (render thread, shared context) may draw into the *back* slot;
/// - at most one slot is *latest*: published, not yet taken by the reader;
/// - at most one slot is *held* by the reader (toolkit thread, toolkit context), which presents
///   it again and again until a newer one is published.
/// The back slot is chosen among those that are neither latest nor held. With three slots there
/// is always one, so neither side ever waits for the other, and the writer never touches the
/// texture the reader shows.
///
/// GPU ordering uses sync objects, waited on by the GPU (glWaitSync), never by the CPU:
/// - the *ready* fence is made by the writer at publication; the reader waits for it once, when
///   it takes the slot, and deletes it. A frame replaced before being taken has its fence
///   deleted by the writer;
/// - the *consumed* fence is made by the reader when it gives a slot back, which happens only
///   when it takes a newer one; the writer waits for it once, when it reuses the slot, and
///   deletes it.
/// Every fence is flushed as soon as it is made: the other context could otherwise wait forever.
///
/// Locks. `mutex_` guards every handoff: latest_, held_, closed_ and the fences of the slots. It
/// is held for a few instructions (plus the creation of the consumed fence) and never while
/// drawing. The texture and size of a slot are written by the writer only while the slot is
/// neither latest nor held, and read by the reader only after it took the slot under `mutex_`.
/// `presentMutex_` guards the reader's objects and is held during the whole of present(), so that
/// releaseWriter() cannot delete a texture that is being shown; the writer takes it nowhere
/// else. Order: presentMutex_, then mutex_.
///
/// Release. Each side releases its own objects, in either order, with one exception: GL commands
/// of the reader may run later than they are made (Mesa's glthread), and a fence of the writer
/// cannot order them. So releaseWriter() leaves the texture of the held slot to the reader,
/// unless releaseReader() already ran with the reader context current and thereby ran the queue.
/// A texture left to a reader that never releases is freed with its share group.
///
/// Neither side signals the other: the owner of the render thread does, with what publishFrame()
/// and present() return. It must update the state its condition variable waits on, or lock the
/// associated mutex, before it notifies, or the wake-up can be lost.

#include "internal/gl_api.hpp"
#include "internal/shared_gl_context.hpp"

#include <GL/glcorearb.h>
#include <array>
#include <cstddef>
#include <mutex>
#include <optional>

namespace solid::internal {

/// @brief Outcome of FrameRing::present().
/// @internal
struct FramePresentResult {
    bool presented = false; ///< A frame was copied into the draw framebuffer.
    /// A newly published frame was taken: FrameRing::hasUnconsumedFrame() became false.
    bool tookFrame = false;
};

/// @brief Triple buffer of frames between two contexts of one share group.
/// @internal
///
/// See the file comment. The writer functions are called by one thread, with the writer context
/// current; the reader functions by one thread (the other one), with the reader context
/// current. Release both sides explicitly: the destructor makes no OpenGL call and leaks what
/// was not released, since it cannot know which context is current.
class FrameRing {
public:
    static constexpr std::size_t slotCount = 3;

    /// @brief Makes no OpenGL call: objects are created on first use.
    /// @param[in] gl Entry points valid in both contexts.
    /// @param[in] reader The toolkit context, the only one present() draws with.
    FrameRing(const GlApi& gl, GlContextProbe reader) noexcept;
    ~FrameRing() = default;

    FrameRing(const FrameRing&) = delete;
    FrameRing& operator=(const FrameRing&) = delete;
    FrameRing(FrameRing&&) = delete;
    FrameRing& operator=(FrameRing&&) = delete;

    // --- Writer: render thread, writer context current ---

    /// @brief Binds, as GL_FRAMEBUFFER, a framebuffer that is never presented, and sets the
    ///        viewport to its size.
    ///
    /// f3d draws a progress bar into whatever is bound while it loads: bind this one around
    /// anything that is not the drawing of a frame.
    /// @param[in] width,height Size in pixels, positive.
    /// @throws Error on a non-positive size; ContextError if the framebuffer cannot be made.
    void bindScratchFramebuffer(int width, int height);

    /// @brief Binds, as GL_FRAMEBUFFER, a back slot to draw the next frame into (RGBA8 color,
    ///        24 bit depth, 8 bit stencil), and sets the viewport to its size.
    ///
    /// The content is undefined. Calling it again without publishFrame() abandons the frame.
    /// @param[in] width,height Size in pixels, positive.
    /// @throws Error on a non-positive size or after releaseWriter(); ContextError if the
    ///         framebuffer cannot be made (the published frames are untouched).
    void beginFrame(int width, int height);

    /// @brief Publishes the frame begun by beginFrame(), replacing a published frame that was
    ///        not taken. Without a begun frame, does nothing.
    ///
    /// Sets alpha to 1 over the whole frame, colors untouched (f3d clears with alpha 0, and the
    /// toolkits composite premultiplied alpha), then restores the scissor test, color mask and
    /// clear color, which VTK caches. Leaves framebuffer 0 bound, so that nothing draws into a
    /// published frame by accident.
    /// @return true if no frame was waiting before: the moment to notify the toolkit.
    [[nodiscard]] bool publishFrame() noexcept;

    /// @brief Deletes the textures, framebuffers, renderbuffers and fences. present() shows
    ///        nothing from then on. Waits for a present() in progress. Idempotent.
    ///
    /// The texture the reader holds is left to releaseReader(), if that has not run yet.
    void releaseWriter() noexcept;

    // --- Reader: toolkit thread, reader context current ---

    /// @brief Copies the newest frame into the current draw framebuffer, scaled to the given
    ///        size.
    ///
    /// Never waits for the writer. Restores the read framebuffer binding, the scissor test and
    /// GL_FRAMEBUFFER_SRGB, and does not rebind the draw framebuffer, which must not be
    /// multisampled. Does nothing before the first frame, after either release, for a
    /// non-positive size, or if the reader context is not current.
    /// @param[in] width,height Size in pixels of the destination.
    [[nodiscard]] FramePresentResult present(int width, int height) noexcept;

    /// @brief Deletes the reader's framebuffer object, and the texture releaseWriter() left to
    ///        it. present() shows nothing from then on.
    ///
    /// Without the reader context current the objects are leaked, with a warning: their names
    /// mean something else in any other context. Idempotent.
    void releaseReader() noexcept;

    // --- Any thread ---

    /// @brief Whether a published frame has not been taken by present() yet.
    [[nodiscard]] bool hasUnconsumedFrame() const noexcept;

private:
    struct Slot {
        GLuint texture = 0;
        GLuint framebuffer = 0; ///< Writer context.
        int width = 0;          ///< Size of the texture storage.
        int height = 0;
        GLsync ready = nullptr;    ///< Guarded by mutex_.
        GLsync consumed = nullptr; ///< Guarded by mutex_.
    };

    /// A framebuffer with renderbuffers only, never shared.
    struct Scratch {
        GLuint framebuffer = 0;
        GLuint color = 0;
        GLuint depthStencil = 0;
        int width = 0;
        int height = 0;
    };

    void allocateSlot(Slot& slot, int width, int height);
    void allocateRenderbuffer(GLuint& name, GLenum format, int width, int height);
    void requireCompleteFramebuffer() const;
    void writeOpaqueAlpha() const noexcept;

    const GlApi gl_;
    const GlContextProbe reader_;

    mutable std::mutex mutex_;
    std::array<Slot, slotCount> slots_{};
    std::optional<std::size_t> latest_; ///< Guarded by mutex_.
    std::optional<std::size_t> held_;   ///< Guarded by mutex_.
    bool closed_ = false;               ///< Guarded by mutex_: releaseWriter() has started.

    // Writer thread only.
    std::optional<std::size_t> back_; ///< Slot between beginFrame() and publishFrame().
    GLuint depthStencil_ = 0;         ///< Shared by the slots: only one is drawn at a time.
    int depthWidth_ = 0;
    int depthHeight_ = 0;
    Scratch scratch_;

    std::mutex presentMutex_;
    GLuint readFramebuffer_ = 0;  ///< Reader context, guarded by presentMutex_.
    bool readerReleased_ = false; ///< Guarded by presentMutex_.
    bool readerDrained_ = false;  ///< Guarded by presentMutex_: the reader's commands have run.
    GLuint orphanTexture_ = 0;    ///< Left to the reader to delete, guarded by presentMutex_.
};

} // namespace solid::internal

/// @endcond
