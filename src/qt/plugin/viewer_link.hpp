#pragma once

/// @file viewer_link.hpp
/// @brief Thread-safe bridge between the Viewer threads and the GUI thread item (internal).

#include <QtCore/QPointer>
#include <QtCore/QString>
#include <atomic>
#include <cstdint>
#include <memory>
#include <mutex>
#include <vector>

namespace solid::qt {

class SolidView;

/// Kind of the OpenGL context seen by the render thread.
enum class ContextKind : std::uint8_t { None, Egl, Glx, Other };

/// What the render thread did, for tests and diagnostics. See SolidView::diagnostics().
struct RenderStatistics {
    std::uint64_t frames = 0;  ///< Calls of render() that completed.
    int renderers = 0;         ///< Renderers created.
    int framebufferWidth = 0;  ///< Last framebuffer size asked by Qt, device pixels.
    int framebufferHeight = 0; ///< Idem.
    ContextKind firstContext = ContextKind::None; ///< Context kind at the first attach ever.
    ContextKind lastContext = ContextKind::None;  ///< Context kind at the last attach.
    int releases = 0;            ///< Renderers destroyed while graphics were attached.
    int releasesWithContext = 0; ///< ... with an OpenGL context current.
    int releasesOnGuiThread = 0; ///< ... on the GUI thread (must stay 0).
};

/// What the notifier of the Viewer, the render thread and the item share.
///
/// It is reference counted and never owns the item nor the Viewer (a Viewer owning a notifier
/// owning a link owning the Viewer would be a cycle). The item is only ever dereferenced from
/// the GUI thread, by the function posted to the event loop by wake(): the item is destroyed on
/// that same thread, so a function that runs either finds it alive or finds the QPointer
/// cleared. Nothing is posted to the item itself, which a foreign thread could not touch
/// safely.
class ViewerLink : public std::enable_shared_from_this<ViewerLink> {
public:
    /// GUI thread.
    explicit ViewerLink(SolidView* item);

    ViewerLink(const ViewerLink&) = delete;
    ViewerLink& operator=(const ViewerLink&) = delete;
    ViewerLink(ViewerLink&&) = delete;
    ViewerLink& operator=(ViewerLink&&) = delete;
    ~ViewerLink() = default;

    /// GUI thread, from the destructor of the item: pending and future wake-ups do nothing.
    void detach();

    /// Any thread. Asks the GUI thread to run SolidView::serviceViewer(). At most one request
    /// is queued at a time. Never blocks and never throws out of a foreign thread.
    void wake() noexcept;

    /// Any thread. Queues @p message for operationFailed(), then wakes the GUI thread.
    void reportFailure(const QString& message) noexcept;

    /// GUI thread. Takes the queued failure messages.
    [[nodiscard]] std::vector<QString> takeFailures();

    /// Render thread. Records where the last frame was drawn; returns whether it changed.
    bool setRenderedOnGuiThread(bool onGuiThread) noexcept;

    /// Any thread. Where the last frame was drawn (false before the first frame).
    [[nodiscard]] bool renderedOnGuiThread() const noexcept;

    /// @name Render thread notes (no wake-up: the GUI thread polls statistics())
    /// @{
    void noteRendererCreated() noexcept;
    void noteFramebuffer(int width, int height) noexcept;
    void noteAttached(ContextKind kind) noexcept;
    void noteFrame() noexcept;
    void noteRelease(bool contextCurrent, bool onGuiThread) noexcept;
    /// @}

    /// Any thread. A consistent enough snapshot of the notes.
    [[nodiscard]] RenderStatistics statistics() const noexcept;

private:
    QPointer<SolidView> item_;             ///< GUI thread only.
    std::atomic<bool> wakePending_{false}; ///< A posted function has not started yet.
    std::atomic<bool> renderedOnGui_{false};
    std::atomic<std::uint64_t> frames_{0};
    std::atomic<int> renderers_{0};
    std::atomic<int> framebufferWidth_{0};
    std::atomic<int> framebufferHeight_{0};
    std::atomic<int> firstContext_{static_cast<int>(ContextKind::None)};
    std::atomic<int> lastContext_{static_cast<int>(ContextKind::None)};
    std::atomic<int> releases_{0};
    std::atomic<int> releasesWithContext_{0};
    std::atomic<int> releasesOnGui_{0};
    std::mutex mutex_; ///< Guards failures_.
    std::vector<QString> failures_;
};

} // namespace solid::qt
