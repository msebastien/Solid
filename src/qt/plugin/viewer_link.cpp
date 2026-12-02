#include "viewer_link.hpp"

#include "solid_view.hpp"

#include <QtCore/QCoreApplication>
#include <QtCore/QMetaObject>
#include <exception>
#include <utility>

namespace solid::qt {

ViewerLink::ViewerLink(SolidView* item) : item_(item) {}

void ViewerLink::detach() {
    item_.clear();
}

void ViewerLink::wake() noexcept {
    if (wakePending_.exchange(true)) {
        return; // a posted function has not started yet: it will see the new state
    }
    try {
        QCoreApplication* const application = QCoreApplication::instance();
        if (application == nullptr) {
            wakePending_.store(false);
            return;
        }
        // The function owns a reference to the link, not to the item. It runs on the thread of
        // the application object (the GUI thread), the only one where item_ is touched.
        QMetaObject::invokeMethod(
            application,
            [self = shared_from_this()] {
                // Cleared first: anything that arrives from now on posts a new function.
                self->wakePending_.store(false);
                if (SolidView* const item = self->item_.data()) {
                    item->serviceViewer();
                }
            },
            Qt::QueuedConnection);
    } catch (const std::exception&) {
        wakePending_.store(false); // out of memory: the next wake-up tries again
    }
}

void ViewerLink::reportFailure(const QString& message) noexcept {
    try {
        {
            const std::scoped_lock lock{mutex_};
            failures_.push_back(message);
        }
    } catch (const std::exception&) {
        return; // out of memory: the failure is lost, the process is in worse trouble
    }
    wake();
}

std::vector<QString> ViewerLink::takeFailures() {
    const std::scoped_lock lock{mutex_};
    return std::exchange(failures_, {});
}

void ViewerLink::reportGraphicsFailure(const QString& message) noexcept {
    // The latch comes first: only the first report is stored, and even if storing it fails (out
    // of memory) no renderer will retry.
    if (graphicsFailed_.exchange(true, std::memory_order_relaxed)) {
        return;
    }
    try {
        const std::scoped_lock lock{mutex_};
        graphicsFailure_ = message;
    } catch (const std::exception&) {
        return; // out of memory: the message is lost, the latch holds
    }
    wake();
}

bool ViewerLink::graphicsFailed() const noexcept {
    return graphicsFailed_.load(std::memory_order_relaxed);
}

std::optional<QString> ViewerLink::takeGraphicsFailure() {
    const std::scoped_lock lock{mutex_};
    return std::exchange(graphicsFailure_, std::nullopt);
}

bool ViewerLink::setRenderedOnGuiThread(bool onGuiThread) noexcept {
    return renderedOnGui_.exchange(onGuiThread) != onGuiThread;
}

bool ViewerLink::renderedOnGuiThread() const noexcept {
    return renderedOnGui_.load();
}

void ViewerLink::noteRendererCreated() noexcept {
    ++renderers_;
}

void ViewerLink::noteFramebuffer(int width, int height) noexcept {
    framebufferWidth_.store(width);
    framebufferHeight_.store(height);
}

void ViewerLink::noteAttached(ContextKind kind) noexcept {
    int none = static_cast<int>(ContextKind::None);
    firstContext_.compare_exchange_strong(none, static_cast<int>(kind));
    lastContext_.store(static_cast<int>(kind));
}

void ViewerLink::noteFrame() noexcept {
    ++frames_;
}

void ViewerLink::noteRelease(bool contextCurrent, bool onGuiThread) noexcept {
    ++releases_;
    if (contextCurrent) {
        ++releasesWithContext_;
    }
    if (onGuiThread) {
        ++releasesOnGui_;
    }
}

RenderStatistics ViewerLink::statistics() const noexcept {
    RenderStatistics result;
    result.frames = frames_.load();
    result.renderers = renderers_.load();
    result.framebufferWidth = framebufferWidth_.load();
    result.framebufferHeight = framebufferHeight_.load();
    result.firstContext = static_cast<ContextKind>(firstContext_.load());
    result.lastContext = static_cast<ContextKind>(lastContext_.load());
    result.releases = releases_.load();
    result.releasesWithContext = releasesWithContext_.load();
    result.releasesOnGuiThread = releasesOnGui_.load();
    return result;
}

} // namespace solid::qt
