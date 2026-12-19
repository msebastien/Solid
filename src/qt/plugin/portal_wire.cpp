#include "portal_wire.hpp"

#include <QtCore/QByteArray>
#include <QtCore/QFile>
#include <QtDBus/QDBusMetaType>
#include <mutex>

namespace solid::qt {

QDBusArgument& operator<<(QDBusArgument& argument, const PortalCondition& condition) {
    argument.beginStructure();
    argument << condition.type << condition.pattern;
    argument.endStructure();
    return argument; // NOLINT(bugprone-return-const-ref-from-parameter): the QtDBus idiom
}

const QDBusArgument& operator>>(const QDBusArgument& argument, PortalCondition& condition) {
    argument.beginStructure();
    argument >> condition.type >> condition.pattern;
    argument.endStructure();
    return argument; // NOLINT(bugprone-return-const-ref-from-parameter): the QtDBus idiom
}

QDBusArgument& operator<<(QDBusArgument& argument, const PortalFilter& filter) {
    argument.beginStructure();
    argument << filter.name << filter.conditions;
    argument.endStructure();
    return argument; // NOLINT(bugprone-return-const-ref-from-parameter): the QtDBus idiom
}

const QDBusArgument& operator>>(const QDBusArgument& argument, PortalFilter& filter) {
    argument.beginStructure();
    argument >> filter.name >> filter.conditions;
    argument.endStructure();
    return argument; // NOLINT(bugprone-return-const-ref-from-parameter): the QtDBus idiom
}

void registerPortalMetaTypes() {
    static std::once_flag once;
    std::call_once(once, [] {
        qDBusRegisterMetaType<PortalCondition>();
        qDBusRegisterMetaType<QList<PortalCondition>>();
        qDBusRegisterMetaType<PortalFilter>();
        qDBusRegisterMetaType<QList<PortalFilter>>();
    });
}

QList<PortalFilter> portalFiltersFromVariant(const QVariantList& filters) {
    QList<PortalFilter> result;
    result.reserve(filters.size());
    for (const QVariant& entry : filters) {
        const QVariantMap map = entry.toMap();
        const QString name = map.value(QStringLiteral("name")).toString();
        const QStringList patterns = map.value(QStringLiteral("patterns")).toStringList();
        if (name.isEmpty() || patterns.isEmpty()) {
            continue;
        }
        PortalFilter filter;
        filter.name = name;
        for (const QString& pattern : patterns) {
            filter.conditions.append({PortalCondition::kGlob, pattern});
        }
        result.append(filter);
    }
    return result;
}

QString portalRequestPath(const QString& uniqueName, const QString& token) {
    QString sender = uniqueName;
    if (sender.startsWith(QLatin1Char(':'))) {
        sender.remove(0, 1);
    }
    sender.replace(QLatin1Char('.'), QLatin1Char('_'));
    return QStringLiteral("/org/freedesktop/portal/desktop/request/%1/%2").arg(sender, token);
}

QString x11ParentIdentifier(quintptr window) {
    return QStringLiteral("x11:%1").arg(window, 0, 16);
}

QString waylandParentIdentifier(const QString& handle) {
    return handle.isEmpty() ? QString() : QStringLiteral("wayland:") + handle;
}

QByteArray portalFolderBytes(const QUrl& folder) {
    if (!folder.isLocalFile()) {
        return {};
    }
    QByteArray bytes = QFile::encodeName(folder.toLocalFile());
    if (bytes.isEmpty()) {
        return {};
    }
    bytes.append('\0');
    return bytes;
}

PortalResponse parsePortalResponse(uint code, const QVariantMap& results) {
    if (code != 0) {
        return {};
    }
    const QStringList uris = results.value(QStringLiteral("uris")).toStringList();
    if (uris.isEmpty()) {
        return {};
    }
    return {PortalResponse::Outcome::Accepted, QUrl(uris.first())};
}

} // namespace solid::qt
