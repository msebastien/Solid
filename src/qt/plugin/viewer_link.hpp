#pragma once

/// @cond INTERNAL
/// @file viewer_link.hpp
/// @brief Thread-safe bridge between the Viewer threads and the GUI thread item.
/// @internal

#include <QtCore/QPointer>
#include <QtCore/QString>
#include <atomic>
#include <cstdint>
#include <memory>
#include <mutex>
#include <optional>
#include <vector>

namespace solid::qt {

class SolidView;

/// @brief Kind of the OpenGL context seen by the render thread.
enum class ContextKind : std::uint8_t { None, Egl, Glx, Other };

/// @brief What the render thread did, for tests and diagnostics. See SolidView::diagnostics().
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

/// @brief What the notifier of the Viewer, the render thread and the item share.
/// @internal
///
/// Ownership: it is reference counted and never owns the item nor the Viewer (a Viewer owning a
/// notifier owning a link owning the Viewer would be a cycle). The item is only ever
/// dereferenced from the GUI thread, by the function posted to the event loop by wake(): the
/// item is destroyed on that same thread, so a function that runs either finds it alive or
/// finds the QPointer cleared. Nothing is posted to the item itself, which a foreign thread
/// could not touch safely.
///
/// Threading: each member states the thread allowed to call it. The counters are atomics read
/// with relaxed ordering, since they are only diagnostics.
class ViewerLink : public std::enable_shared_from_this<ViewerLink> {
public:
    /// @brief Creates the link of @p item. GUI thread.
    /// @param[in] item The item to wake; not owned.
    explicit ViewerLink(SolidView* item);

    ViewerLink(const ViewerLink&) = delete;
    ViewerLink& operator=(const ViewerLink&) = delete;
    ViewerLink(ViewerLink&&) = delete;
    ViewerLink& operator=(ViewerLink&&) = delete;
    ~ViewerLink() = default;

    /// @brief Cuts the link: pending and future wake-ups do nothing.
    /// @note GUI thread, from the destructor of the item.
    void detach();

    /// @brief Asks the GUI thread to run SolidView::serviceViewer().
    ///
    /// At most one request is queued at a time. Never blocks and never throws out of a foreign
    /// thread.
    /// @note Any thread.
    void wake() noexcept;

    /// @brief Queues @p message for operationFailed(), then wakes the GUI thread.
    /// @param[in] message Text shown to the user.
    /// @note Any thread.
    void reportFailure(const QString& message) noexcept;

    /// @brief Takes the queued failure messages.
    /// @note GUI thread.
    [[nodiscard]] std::vector<QString> takeFailures();

    /// @brief Records that the graphics of the item cannot be attached, and wakes the GUI thread.
    ///
    /// The failure is latched for the whole life of the item (the link belongs to the item, not
    /// to a renderer): graphicsFailed() stays true, so no later renderer tries again. Only the
    /// first report is kept and delivered; the others are ignored. It is not a failure of
    /// reportFailure(): it never reaches operationFailed().
    /// @param[in] message Text for the user or the log.
    /// @note Any thread (the render thread in practice).
    void reportGraphicsFailure(const QString& message) noexcept;

    /// @brief Whether reportGraphicsFailure() was called. Never goes back to false.
    /// @note Any thread. The value is read with relaxed ordering: a renderer that misses a very
    ///       recent report only attempts (and fails) once more.
    [[nodiscard]] bool graphicsFailed() const noexcept;

    /// @brief Takes the message of the graphics failure, once.
    /// @return The message of the first report, or nothing if there is none or it was taken.
    /// @note GUI thread.
    [[nodiscard]] std::optional<QString> takeGraphicsFailure();

    /// @brief Records where the last frame was drawn.
    /// @param[in] onGuiThread Whether the frame was drawn on the GUI thread (a defect).
    /// @return Whether the recorded value changed.
    /// @note Render thread.
    bool setRenderedOnGuiThread(bool onGuiThread) noexcept;

    /// @brief Where the last frame was drawn (false before the first frame).
    /// @note Any thread.
    [[nodiscard]] bool renderedOnGuiThread() const noexcept;

    /// @name Render thread notes (no wake-up: the GUI thread polls statistics())
    /// @{
    void noteRendererCreated() noexcept;
    void noteFramebuffer(int width, int height) noexcept;
    void noteAttached(ContextKind kind) noexcept;
    void noteFrame() noexcept;
    void noteRelease(bool contextCurrent, bool onGuiThread) noexcept;
    /// @}

    /// @brief A consistent enough snapshot of the notes: each counter is exact, but they are not
    ///        read together.
    /// @note Any thread.
    [[nodiscard]] RenderStatistics statistics() const noexcept;

private:
    QPointer<SolidView> item_;             ///< GUI thread only.
    std::atomic<bool> wakePending_{false}; ///< A posted function has not started yet.
    std::atomic<bool> renderedOnGui_{false};
    std::atomic<bool> graphicsFailed_{false}; ///< Latched by reportGraphicsFailure().
    std::atomic<std::uint64_t> frames_{0};
    std::atomic<int> renderers_{0};
    std::atomic<int> framebufferWidth_{0};
    std::atomic<int> framebufferHeight_{0};
    std::atomic<int> firstContext_{static_cast<int>(ContextKind::None)};
    std::atomic<int> lastContext_{static_cast<int>(ContextKind::None)};
    std::atomic<int> releases_{0};
    std::atomic<int> releasesWithContext_{0};
    std::atomic<int> releasesOnGui_{0};
    std::mutex mutex_; ///< Guards failures_ and graphicsFailure_.
    std::vector<QString> failures_;
    std::optional<QString> graphicsFailure_; ///< Reported and not taken yet.
};

} // namespace solid::qt

/// @endcond
