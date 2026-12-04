// Shared by the tests of the private GL code: a second thread, a toolkit chosen by backend and
// the few GL functions that only tests need.
#pragma once

#include "gl_toolkit.hpp"
#include "internal/gl_api.hpp"

#include <gtest/gtest.h>

#include <GL/glcorearb.h>
#include <algorithm>
#include <array>
#include <condition_variable>
#include <cstdint>
#include <deque>
#include <functional>
#include <future>
#include <memory>
#include <mutex>
#include <print>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

namespace solid::test {

/// A thread that runs the tasks given to it, in order: it plays the render thread.
class WorkerThread {
public:
    WorkerThread() : thread_([this](const std::stop_token& stop) { loop(stop); }) {}

    /// Runs @p task on the thread and returns at once.
    [[nodiscard]] std::future<void> post(std::function<void()> task) {
        std::packaged_task<void()> packaged(std::move(task));
        auto done = packaged.get_future();
        {
            const std::scoped_lock lock(mutex_);
            tasks_.push_back(std::move(packaged));
        }
        wake_.notify_one();
        return done;
    }

    /// Runs @p task on the thread, waits for it and rethrows what it threw.
    void run(std::function<void()> task) {
        post(std::move(task)).get();
    }

private:
    void loop(const std::stop_token& stop) {
        while (true) {
            std::packaged_task<void()> task;
            {
                std::unique_lock lock(mutex_);
                if (!wake_.wait(lock, stop, [this] { return !tasks_.empty(); })) {
                    return;
                }
                task = std::move(tasks_.front());
                tasks_.pop_front();
            }
            task();
        }
    }

    std::mutex mutex_;
    std::condition_variable_any wake_;
    std::deque<std::packaged_task<void()>> tasks_;
    std::jthread thread_; // last: it uses the members above
};

inline std::string backendName(GlBackend backend) {
    return backend == GlBackend::EGL ? "EGL" : "GLX";
}

inline std::unique_ptr<TestToolkit> makeToolkit(GlBackend backend, const ToolkitOptions& options,
                                                std::string& reason) {
    return backend == GlBackend::EGL ? makeEglToolkit(options, reason)
                                     : makeGlxToolkit(options, reason);
}

/// GL functions used by the tests only, resolved from @p toolkit.
struct TestGl {
    explicit TestGl(const TestToolkit& toolkit)
        : api(internal::loadGlApi(
              [&toolkit](const char* name) { return toolkit.procAddress(name); })) {
        load(toolkit, getString, "glGetString");
        load(toolkit, readPixels, "glReadPixels");
        load(toolkit, scissor, "glScissor");
        load(toolkit, finish, "glFinish");
        load(toolkit, isFramebuffer, "glIsFramebuffer");
        load(toolkit, isTexture, "glIsTexture");
        load(toolkit, genBuffers, "glGenBuffers");
        load(toolkit, bufferData, "glBufferData");
        load(toolkit, deleteBuffers, "glDeleteBuffers");
    }

    template <typename Function>
    static void load(const TestToolkit& toolkit, Function& target, const char* name) {
        target = reinterpret_cast<Function>(toolkit.procAddress(name));
        if (target == nullptr) {
            throw std::runtime_error(name);
        }
    }

    /// Which implementation the test ran on, for the logs.
    void printRenderer(GlBackend backend) const {
        std::println("[ RENDERER ] {} | {} | {}", backendName(backend),
                     reinterpret_cast<const char*>(getString(GL_RENDERER)),
                     reinterpret_cast<const char*>(getString(GL_VERSION)));
    }

    /// Clears the bound framebuffer with an 8 bit color.
    void clear(int red, int green, int blue, int alpha = 255) const {
        api.clearColor(static_cast<float>(red) / 255.0F, static_cast<float>(green) / 255.0F,
                       static_cast<float>(blue) / 255.0F, static_cast<float>(alpha) / 255.0F);
        api.clear(GL_COLOR_BUFFER_BIT);
    }

    internal::GlApi api;
    PFNGLGETSTRINGPROC getString = nullptr;
    PFNGLREADPIXELSPROC readPixels = nullptr;
    PFNGLSCISSORPROC scissor = nullptr;
    PFNGLFINISHPROC finish = nullptr;
    PFNGLISFRAMEBUFFERPROC isFramebuffer = nullptr;
    PFNGLISTEXTUREPROC isTexture = nullptr;
    PFNGLGENBUFFERSPROC genBuffers = nullptr;
    PFNGLBUFFERDATAPROC bufferData = nullptr;
    PFNGLDELETEBUFFERSPROC deleteBuffers = nullptr;
};

using Rgba = std::array<std::uint8_t, 4>;

/// The framebuffer of the toolkit: what presentFrame() draws into. Its context must be current
/// for every function, destructor included.
class TargetFramebuffer {
public:
    TargetFramebuffer(const TestGl& gl, int width, int height, GLenum format = GL_RGBA8)
        : gl_(gl), width_(width), height_(height) {
        gl_.api.genRenderbuffers(1, &color_);
        gl_.api.bindRenderbuffer(GL_RENDERBUFFER, color_);
        gl_.api.renderbufferStorage(GL_RENDERBUFFER, format, width, height);
        gl_.api.bindRenderbuffer(GL_RENDERBUFFER, 0);
        gl_.api.genFramebuffers(1, &framebuffer_);
        bind();
        gl_.api.framebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER,
                                        color_);
    }
    ~TargetFramebuffer() {
        gl_.api.deleteFramebuffers(1, &framebuffer_);
        gl_.api.deleteRenderbuffers(1, &color_);
    }
    TargetFramebuffer(const TargetFramebuffer&) = delete;
    TargetFramebuffer& operator=(const TargetFramebuffer&) = delete;
    TargetFramebuffer(TargetFramebuffer&&) = delete;
    TargetFramebuffer& operator=(TargetFramebuffer&&) = delete;

    void bind() const {
        gl_.api.bindFramebuffer(GL_FRAMEBUFFER, framebuffer_);
    }

    [[nodiscard]] GLuint name() const {
        return framebuffer_;
    }
    [[nodiscard]] int width() const {
        return width_;
    }
    [[nodiscard]] int height() const {
        return height_;
    }

    void fill(int red, int green, int blue) const {
        bind();
        gl_.clear(red, green, blue);
    }

    /// The stored value of one pixel (GL origin: bottom left).
    [[nodiscard]] Rgba pixel(int x, int y) const {
        bind();
        Rgba rgba{};
        gl_.readPixels(x, y, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, rgba.data());
        return rgba;
    }

    /// Whether every pixel has the color of the first one.
    [[nodiscard]] bool uniform() const {
        bind();
        std::vector<Rgba> pixels(static_cast<std::size_t>(width_) *
                                 static_cast<std::size_t>(height_));
        gl_.readPixels(0, 0, width_, height_, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
        return std::ranges::all_of(pixels,
                                   [&pixels](const Rgba& each) { return each == pixels.front(); });
    }

private:
    const TestGl& gl_;
    int width_;
    int height_;
    GLuint color_ = 0;
    GLuint framebuffer_ = 0;
};

} // namespace solid::test
