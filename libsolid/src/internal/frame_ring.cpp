// The frame ring; the protocol and the locking rules are in frame_ring.hpp.

#include "internal/frame_ring.hpp"

#include "solid/errors.hpp"

#include <cstdio>
#include <format>
#include <utility>

namespace solid::internal {

/// Throws for a size that no framebuffer can have.
static void requirePositiveSize(int width, int height) {
    if (width <= 0 || height <= 0) {
        throw Error(std::format("invalid frame size {}x{}", width, height));
    }
}

/// Discards the errors left by earlier drawing, so that the next getError() is about what
/// follows. Bounded: a lost context may report errors forever.
static void drainGlErrors(const GlApi& gl) noexcept {
    for (int i = 0; i < 16 && gl.getError() != GL_NO_ERROR; ++i) {
    }
}

static GLuint boundName(const GlApi& gl, GLenum binding) noexcept {
    GLint name = 0;
    gl.getIntegerv(binding, &name);
    return static_cast<GLuint>(name);
}

static void setCapability(const GlApi& gl, GLenum capability, bool enabled) noexcept {
    if (enabled) {
        gl.enable(capability);
    } else {
        gl.disable(capability);
    }
}

FrameRing::FrameRing(const GlApi& gl, GlContextProbe reader) noexcept : gl_(gl), reader_(reader) {}

// --- Writer ---

void FrameRing::allocateRenderbuffer(GLuint& name, GLenum format, int width, int height) {
    if (name == 0) {
        gl_.genRenderbuffers(1, &name);
    }
    const GLuint previous = boundName(gl_, GL_RENDERBUFFER_BINDING);
    drainGlErrors(gl_);
    gl_.bindRenderbuffer(GL_RENDERBUFFER, name);
    gl_.renderbufferStorage(GL_RENDERBUFFER, format, width, height);
    const GLenum error = gl_.getError();
    gl_.bindRenderbuffer(GL_RENDERBUFFER, previous);
    if (error != GL_NO_ERROR) {
        throw ContextError(
            std::format("cannot allocate a {}x{} renderbuffer (0x{:x})", width, height, error));
    }
}

void FrameRing::allocateSlot(Slot& slot, int width, int height) {
    if (slot.texture == 0) {
        gl_.genTextures(1, &slot.texture);
        gl_.genFramebuffers(1, &slot.framebuffer);
    }
    if (slot.width == width && slot.height == height) {
        return;
    }
    const GLuint previousTexture = boundName(gl_, GL_TEXTURE_BINDING_2D);
    // With an unpack buffer bound, the null pointer below would be an offset into it.
    const GLuint previousUnpack = boundName(gl_, GL_PIXEL_UNPACK_BUFFER_BINDING);
    gl_.bindBuffer(GL_PIXEL_UNPACK_BUFFER, 0);
    drainGlErrors(gl_);
    gl_.bindTexture(GL_TEXTURE_2D, slot.texture);
    gl_.texImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE,
                   nullptr);
    const GLenum error = gl_.getError();
    // Without mipmaps, the default filter would leave the texture incomplete.
    gl_.texParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    gl_.bindTexture(GL_TEXTURE_2D, previousTexture);
    gl_.bindBuffer(GL_PIXEL_UNPACK_BUFFER, previousUnpack);
    if (error != GL_NO_ERROR) {
        slot.width = 0;
        slot.height = 0;
        throw ContextError(
            std::format("cannot allocate a {}x{} frame (0x{:x})", width, height, error));
    }
    slot.width = width;
    slot.height = height;
}

void FrameRing::requireCompleteFramebuffer() const {
    const GLenum status = gl_.checkFramebufferStatus(GL_FRAMEBUFFER);
    if (status != GL_FRAMEBUFFER_COMPLETE) {
        gl_.bindFramebuffer(GL_FRAMEBUFFER, 0);
        throw ContextError(std::format("incomplete framebuffer (0x{:x})", status));
    }
}

void FrameRing::bindScratchFramebuffer(int width, int height) {
    requirePositiveSize(width, height);
    if (scratch_.framebuffer == 0) {
        gl_.genFramebuffers(1, &scratch_.framebuffer);
    }
    const bool resized = scratch_.width != width || scratch_.height != height;
    if (resized) {
        scratch_.width = 0;
        scratch_.height = 0;
        allocateRenderbuffer(scratch_.color, GL_RGBA8, width, height);
        allocateRenderbuffer(scratch_.depthStencil, GL_DEPTH24_STENCIL8, width, height);
    }
    gl_.bindFramebuffer(GL_FRAMEBUFFER, scratch_.framebuffer);
    if (resized) {
        gl_.framebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER,
                                    scratch_.color);
        gl_.framebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER,
                                    scratch_.depthStencil);
        requireCompleteFramebuffer();
        scratch_.width = width;
        scratch_.height = height;
    }
    gl_.viewport(0, 0, width, height);
}

void FrameRing::beginFrame(int width, int height) {
    requirePositiveSize(width, height);
    back_.reset();
    std::size_t back = 0;
    GLsync consumed = nullptr;
    {
        const std::scoped_lock lock(mutex_);
        if (closed_) {
            throw Error("the frame ring has been released");
        }
        // Only this thread sets latest_, and the reader only moves latest_ to held_: the slot
        // chosen here stays ours until it is published.
        while (latest_ == back || held_ == back) {
            ++back;
        }
        consumed = std::exchange(slots_.at(back).consumed, nullptr);
    }
    if (consumed != nullptr) {
        // Our commands on this slot run after the reader's, on the GPU.
        gl_.waitSync(consumed, 0, GL_TIMEOUT_IGNORED);
        gl_.deleteSync(consumed);
    }
    Slot& slot = slots_.at(back);
    allocateSlot(slot, width, height);
    if (depthWidth_ != width || depthHeight_ != height) {
        depthWidth_ = 0;
        depthHeight_ = 0;
        allocateRenderbuffer(depthStencil_, GL_DEPTH24_STENCIL8, width, height);
        depthWidth_ = width;
        depthHeight_ = height;
    }
    gl_.bindFramebuffer(GL_FRAMEBUFFER, slot.framebuffer);
    gl_.framebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, slot.texture, 0);
    gl_.framebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER,
                                depthStencil_);
    requireCompleteFramebuffer();
    gl_.viewport(0, 0, width, height);
    back_ = back;
}

void FrameRing::writeOpaqueAlpha() const noexcept {
    const bool scissor = gl_.isEnabled(GL_SCISSOR_TEST) == GL_TRUE;
    std::array<GLboolean, 4> mask{};
    std::array<GLfloat, 4> color{};
    gl_.getBooleanv(GL_COLOR_WRITEMASK, mask.data());
    gl_.getFloatv(GL_COLOR_CLEAR_VALUE, color.data());
    gl_.disable(GL_SCISSOR_TEST);
    gl_.colorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_TRUE);
    gl_.clearColor(0.0F, 0.0F, 0.0F, 1.0F);
    gl_.clear(GL_COLOR_BUFFER_BIT);
    gl_.colorMask(mask[0], mask[1], mask[2], mask[3]);
    gl_.clearColor(color[0], color[1], color[2], color[3]);
    setCapability(gl_, GL_SCISSOR_TEST, scissor);
}

bool FrameRing::publishFrame() noexcept {
    if (!back_) {
        return false;
    }
    const std::size_t back = *back_;
    back_.reset();
    // The renderer may have left another target bound.
    gl_.bindFramebuffer(GL_FRAMEBUFFER, slots_.at(back).framebuffer);
    writeOpaqueAlpha();
    gl_.bindFramebuffer(GL_FRAMEBUFFER, 0);
    const GLsync ready = gl_.fenceSync(GL_SYNC_GPU_COMMANDS_COMPLETE, 0);
    gl_.flush();
    GLsync stale = nullptr;
    bool wasWaiting = false;
    {
        const std::scoped_lock lock(mutex_);
        wasWaiting = latest_.has_value();
        if (wasWaiting) {
            stale = std::exchange(slots_.at(*latest_).ready, nullptr); // never presented
        }
        slots_.at(back).ready = ready;
        latest_ = back;
    }
    gl_.deleteSync(stale); // deleting a null sync does nothing
    return !wasWaiting;
}

void FrameRing::releaseWriter() noexcept {
    {
        // Waits for a present() in progress; the next ones see closed_ and touch no slot.
        const std::scoped_lock lock(presentMutex_, mutex_);
        closed_ = true;
        // What the reader made with the slot it holds may not have run yet, and only the reader
        // can see to it: unless releaseReader() did, that texture is left to it.
        if (held_ && !readerDrained_) {
            orphanTexture_ = std::exchange(slots_.at(*held_).texture, 0);
        }
        latest_.reset();
        held_.reset();
    }
    back_.reset();
    for (Slot& slot : slots_) {
        gl_.deleteSync(std::exchange(slot.ready, nullptr));
        gl_.deleteSync(std::exchange(slot.consumed, nullptr));
        // Deleting the name 0 does nothing.
        gl_.deleteFramebuffers(1, &slot.framebuffer);
        gl_.deleteTextures(1, &slot.texture);
        slot = Slot{};
    }
    gl_.deleteRenderbuffers(1, &depthStencil_);
    depthStencil_ = 0;
    depthWidth_ = 0;
    depthHeight_ = 0;
    gl_.deleteFramebuffers(1, &scratch_.framebuffer);
    gl_.deleteRenderbuffers(1, &scratch_.color);
    gl_.deleteRenderbuffers(1, &scratch_.depthStencil);
    scratch_ = Scratch{};
}

// --- Reader ---

FramePresentResult FrameRing::present(int width, int height) noexcept {
    const std::scoped_lock presentLock(presentMutex_);
    if (readerReleased_ || width <= 0 || height <= 0 || !reader_.isCurrent()) {
        return {};
    }
    FramePresentResult result;
    GLsync ready = nullptr;
    std::size_t held = 0;
    {
        const std::scoped_lock lock(mutex_);
        if (closed_) {
            return {};
        }
        if (latest_) {
            if (held_) {
                // Every command of ours that reads the slot given back precedes this fence.
                slots_.at(*held_).consumed = gl_.fenceSync(GL_SYNC_GPU_COMMANDS_COMPLETE, 0);
                gl_.flush();
            }
            const std::size_t taken = *latest_;
            latest_.reset();
            held_ = taken;
            ready = std::exchange(slots_.at(taken).ready, nullptr);
            result.tookFrame = true;
        }
        if (!held_) {
            return {};
        }
        held = *held_;
    }
    if (ready != nullptr) {
        gl_.waitSync(ready, 0, GL_TIMEOUT_IGNORED);
        gl_.deleteSync(ready);
    }
    const Slot& source = slots_.at(held);
    if (readFramebuffer_ == 0) {
        gl_.genFramebuffers(1, &readFramebuffer_);
    }
    const GLuint previousRead = boundName(gl_, GL_READ_FRAMEBUFFER_BINDING);
    const bool scissor = gl_.isEnabled(GL_SCISSOR_TEST) == GL_TRUE;
    const bool srgb = gl_.isEnabled(GL_FRAMEBUFFER_SRGB) == GL_TRUE;
    gl_.disable(GL_SCISSOR_TEST);
    gl_.disable(GL_FRAMEBUFFER_SRGB); // the pixels are already encoded
    gl_.bindFramebuffer(GL_READ_FRAMEBUFFER, readFramebuffer_);
    // Detached then attached on every present: a change made to a texture in the other context
    // is only guaranteed to be seen after the object is attached or bound again.
    gl_.framebufferTexture2D(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, 0, 0);
    gl_.framebufferTexture2D(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D,
                             source.texture, 0);
    gl_.blitFramebuffer(0, 0, source.width, source.height, 0, 0, width, height, GL_COLOR_BUFFER_BIT,
                        GL_LINEAR);
    gl_.bindFramebuffer(GL_READ_FRAMEBUFFER, previousRead);
    setCapability(gl_, GL_SCISSOR_TEST, scissor);
    setCapability(gl_, GL_FRAMEBUFFER_SRGB, srgb);
    result.presented = true;
    return result;
}

void FrameRing::releaseReader() noexcept {
    const std::scoped_lock lock(presentMutex_);
    readerReleased_ = true;
    if (readFramebuffer_ == 0) {
        return; // nothing was ever presented, or already released
    }
    if (reader_.isCurrent()) {
        // A driver may queue the commands of a context and run them later on a thread of its
        // own (Mesa's glthread), so that the writer could delete a texture before the present()
        // that shows it has run. Making a fence returns a value, which runs the queue first.
        gl_.deleteSync(gl_.fenceSync(GL_SYNC_GPU_COMMANDS_COMPLETE, 0));
        gl_.deleteFramebuffers(1, &readFramebuffer_);
        gl_.deleteTextures(1, &orphanTexture_); // deleting the name 0 does nothing
        orphanTexture_ = 0;
        readerDrained_ = true;
    } else {
        // std::fputs rather than std::println: this must not throw.
        std::fputs("libsolid: warning: graphics released without the toolkit's OpenGL context "
                   "current; leaking OpenGL objects\n",
                   stderr);
    }
    readFramebuffer_ = 0;
}

// --- Any thread ---

bool FrameRing::hasUnconsumedFrame() const noexcept {
    const std::scoped_lock lock(mutex_);
    return latest_.has_value();
}

} // namespace solid::internal
