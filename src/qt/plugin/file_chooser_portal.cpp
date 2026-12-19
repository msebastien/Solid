#include "file_chooser_portal.hpp"

#include "portal_wire.hpp"

#include <KWaylandExtras>
#include <KWindowSystem>
#include <QtCore/QFutureWatcher>
#include <QtCore/QLoggingCategory>
#include <QtCore/QRandomGenerator>
#include <QtDBus/QDBusMessage>
#include <QtDBus/QDBusObjectPath>
#include <QtDBus/QDBusPendingCall>
#include <QtDBus/QDBusPendingCallWatcher>
#include <QtDBus/QDBusPendingReply>
#include <QtGui/QWindow>

namespace solid::qt {

static Q_LOGGING_CATEGORY(lcPortal, "solid.qt.portal")

    static constexpr QLatin1StringView kService{"org.freedesktop.portal.Desktop"};
static constexpr QLatin1StringView kObjectPath{"/org/freedesktop/portal/desktop"};
static constexpr QLatin1StringView kFileChooser{"org.freedesktop.portal.FileChooser"};
static constexpr QLatin1StringView kRequest{"org.freedesktop.portal.Request"};

FileChooserPortal::FileChooserPortal(QObject* parent) : QObject(parent) {}

FileChooserPortal::~FileChooserPortal() {
    if (busy_) {
        closeRequest();
        finish(false);
    }
}

void FileChooserPortal::setTitle(const QString& title) {
    if (title_ == title) {
        return;
    }
    title_ = title;
    Q_EMIT titleChanged();
}

void FileChooserPortal::setFilters(const QVariantList& filters) {
    if (filters_ == filters) {
        return;
    }
    filters_ = filters;
    Q_EMIT filtersChanged();
}

void FileChooserPortal::setCurrentFolder(const QUrl& folder) {
    if (currentFolder_ == folder) {
        return;
    }
    currentFolder_ = folder;
    Q_EMIT currentFolderChanged();
}

void FileChooserPortal::setBus(const QDBusConnection& bus) {
    bus_ = bus;
}

QDBusConnection FileChooserPortal::bus() const {
    return bus_.value_or(QDBusConnection::sessionBus());
}

void FileChooserPortal::setBusy(bool busy) {
    if (busy_ == busy) {
        return;
    }
    busy_ = busy;
    Q_EMIT busyChanged();
}

void FileChooserPortal::open(QWindow* parent) {
    if (busy_) {
        return;
    }
    setBusy(true);
    const std::uint64_t generation = ++generation_;
    exportedWindow_.clear();

    if (parent != nullptr && KWindowSystem::isPlatformWayland()) {
        // The compositor answers later: the request waits for the handle.
        exportedWindow_ = parent;
        // NOLINTNEXTLINE(cppcoreguidelines-owning-memory): owned by its QObject parent
        auto* watcher = new QFutureWatcher<QString>(this);
        connect(watcher, &QFutureWatcher<QString>::finished, this, [this, watcher, generation] {
            const QFuture<QString> future = watcher->future();
            const QString handle = future.resultCount() > 0 ? future.result() : QString();
            watcher->deleteLater();
            if (generation != generation_) {
                return; // cancelled meanwhile; finish() already unexported the window
            }
            if (handle.isEmpty()) {
                qCWarning(lcPortal) << "xdg-foreign export failed: the dialog has no parent";
            }
            sendRequest(waylandParentIdentifier(handle), generation);
        });
        watcher->setFuture(KWaylandExtras::exportToplevel(parent));
        return;
    }

    const QString identifier = parent != nullptr && KWindowSystem::isPlatformX11()
                                   ? x11ParentIdentifier(parent->winId())
                                   : QString();
    // Asynchronous like the other path: the caller never sees a signal before open() returns.
    QMetaObject::invokeMethod(
        this, [this, identifier, generation] { sendRequest(identifier, generation); },
        Qt::QueuedConnection);
}

void FileChooserPortal::sendRequest(const QString& parentIdentifier, std::uint64_t generation) {
    if (generation != generation_ || !busy_) {
        return;
    }
    registerPortalMetaTypes();
    QDBusConnection connection = bus();

    const QString token =
        QStringLiteral("solid%1").arg(QRandomGenerator::global()->generate(), 0, 16);
    requestPath_ = portalRequestPath(connection.baseService(), token);

    QList<PortalFilter> filters = portalFiltersFromVariant(filters_);
    QVariantMap options;
    options.insert(QStringLiteral("handle_token"), token);
    options.insert(QStringLiteral("modal"), true);
    options.insert(QStringLiteral("multiple"), false);
    if (!filters.isEmpty()) {
        // The default filter is a copy of the first one: Nautilus compares whole values and
        // xdg-desktop-portal-gtk compares names.
        options.insert(QStringLiteral("current_filter"), QVariant::fromValue(filters.first()));
        options.insert(QStringLiteral("filters"), QVariant::fromValue(filters));
    }
    const QByteArray folder = portalFolderBytes(currentFolder_);
    if (!folder.isEmpty()) {
        options.insert(QStringLiteral("current_folder"), folder);
    }

    // If the portal goes away while its dialog is up, no Response will ever come: the window would
    // stay blocked for good.
    // NOLINTNEXTLINE(cppcoreguidelines-owning-memory): owned by its QObject parent
    serviceWatcher_ = new QDBusServiceWatcher(QString(kService), connection,
                                              QDBusServiceWatcher::WatchForUnregistration, this);
    connect(serviceWatcher_, &QDBusServiceWatcher::serviceUnregistered, this, [this, generation] {
        if (generation != generation_) {
            return;
        }
        qCWarning(lcPortal) << "the FileChooser portal went away while its dialog was open";
        finish();
        Q_EMIT unavailable();
    });

    // Subscribe before the call: the answer may come before the reply to the call.
    connection.connect(QString(), requestPath_, kRequest, QStringLiteral("Response"), this,
                       SLOT(onResponse(uint, QVariantMap)));

    QDBusMessage message = QDBusMessage::createMethodCall(kService, kObjectPath, kFileChooser,
                                                          QLatin1StringView{"OpenFile"});
    message << parentIdentifier << title_ << options;

    // NOLINTNEXTLINE(cppcoreguidelines-owning-memory): owned by its QObject parent
    auto* watcher = new QDBusPendingCallWatcher(connection.asyncCall(message), this);
    connect(
        watcher, &QDBusPendingCallWatcher::finished, this,
        [this, generation](QDBusPendingCallWatcher* call) {
            const QDBusPendingReply<QDBusObjectPath> reply = *call;
            call->deleteLater();
            if (generation != generation_) {
                return;
            }
            if (reply.isError()) {
                qCWarning(lcPortal) << "FileChooser portal unavailable:" << reply.error();
                finish();
                Q_EMIT unavailable();
                return;
            }
            // A portal older than version 0.9 may use another path than the expected one.
            const QString actual = reply.value().path();
            if (actual != requestPath_) {
                QDBusConnection connection = bus();
                connection.disconnect(QString(), requestPath_, kRequest, QStringLiteral("Response"),
                                      this, SLOT(onResponse(uint, QVariantMap)));
                requestPath_ = actual;
                connection.connect(QString(), requestPath_, kRequest, QStringLiteral("Response"),
                                   this, SLOT(onResponse(uint, QVariantMap)));
            }
        });
} // NOLINT(clang-analyzer-cplusplus.NewDeleteLeaks): the watcher belongs to `this`

void FileChooserPortal::onResponse(uint code, const QVariantMap& results) {
    if (!busy_) {
        return;
    }
    if (code > 1) {
        // 2 is "ended some other way": the backend failed, which is not the user's doing.
        qCWarning(lcPortal) << "the FileChooser portal ended the request with code" << code;
    }
    const PortalResponse response = parsePortalResponse(code, results);
    finish();
    if (response.outcome == PortalResponse::Outcome::Accepted) {
        Q_EMIT accepted(response.url);
    } else {
        Q_EMIT rejected();
    }
}

void FileChooserPortal::cancel() {
    if (!busy_) {
        return;
    }
    closeRequest();
    finish();
}

void FileChooserPortal::closeRequest() {
    if (requestPath_.isEmpty()) {
        return;
    }
    const QDBusMessage message = QDBusMessage::createMethodCall(kService, requestPath_, kRequest,
                                                                QLatin1StringView{"Close"});
    bus().asyncCall(message); // a request that already ended answers with an error: ignored
}

void FileChooserPortal::finish(bool notify) {
    ++generation_; // whatever is still on its way (reply, export) belongs to the past
    if (!requestPath_.isEmpty()) {
        bus().disconnect(QString(), requestPath_, kRequest, QStringLiteral("Response"), this,
                         SLOT(onResponse(uint, QVariantMap)));
        requestPath_.clear();
    }
    if (exportedWindow_ != nullptr) {
        KWaylandExtras::unexportToplevel(exportedWindow_);
        exportedWindow_.clear();
    }
    if (serviceWatcher_ != nullptr) {
        serviceWatcher_->deleteLater(); // it may be the sender of the signal being handled
        serviceWatcher_.clear();
    }
    if (notify) {
        setBusy(false);
    } else {
        busy_ = false;
    }
}

} // namespace solid::qt
