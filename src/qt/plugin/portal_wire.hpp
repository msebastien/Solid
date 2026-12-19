#pragma once

/// @file portal_wire.hpp
/// @brief The data of the `org.freedesktop.portal.FileChooser` protocol, and the pure functions
///        that build or read it.
/// @internal Used by FileChooserPortal and its tests; not part of the QML module's interface.

#include <QtCore/QList>
#include <QtCore/QMetaType>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtCore/QUrl>
#include <QtCore/QVariant>
#include <QtDBus/QDBusArgument>
#include <cstdint>

namespace solid::qt {

/// @cond INTERNAL

/// @brief One `(us)` of a filter: a glob (type 0) or a MIME type (type 1).
struct PortalCondition {
    static constexpr uint kGlob = 0;
    static constexpr uint kMimeType = 1;

    uint type = kGlob;
    QString pattern;

    [[nodiscard]] bool operator==(const PortalCondition&) const = default;
};

/// @brief One `(sa(us))` of the portal: the name the user sees, and what it lets through.
///
/// The portal backends show @ref name alone. A backend that is given the default filter
/// compares it with the list either by name (xdg-desktop-portal-gtk) or as a whole value
/// (Nautilus), so the default filter must be sent as a copy of an element of the list.
struct PortalFilter {
    QString name;
    QList<PortalCondition> conditions;

    [[nodiscard]] bool operator==(const PortalFilter&) const = default;
};

/// @brief What the user answered.
struct PortalResponse {
    enum class Outcome : std::uint8_t { Accepted, Cancelled };

    Outcome outcome = Outcome::Cancelled;
    QUrl url; ///< The chosen file; only for Outcome::Accepted.

    [[nodiscard]] bool operator==(const PortalResponse&) const = default;
};

QDBusArgument& operator<<(QDBusArgument& argument, const PortalCondition& condition);
const QDBusArgument& operator>>(const QDBusArgument& argument, PortalCondition& condition);
QDBusArgument& operator<<(QDBusArgument& argument, const PortalFilter& filter);
const QDBusArgument& operator>>(const QDBusArgument& argument, PortalFilter& filter);

/// @brief Makes QtDBus able to (de)marshal the types above. Idempotent; call it before the first
///        use of the operators.
void registerPortalMetaTypes();

/// @brief Reads the filters QML hands over.
/// @param[in] filters A list of `{name: string, patterns: [string, ...]}` objects.
/// @return One PortalFilter of glob conditions per well-formed entry, in order. An entry without
///         a name or without a pattern is dropped (a portal ignores or rejects it).
[[nodiscard]] QList<PortalFilter> portalFiltersFromVariant(const QVariantList& filters);

/// @brief The object path at which the portal will publish the answer of a request.
/// @param[in] uniqueName The unique bus name of this process (`:1.42`).
/// @param[in] token The `handle_token` sent with the request.
/// @return `/org/freedesktop/portal/desktop/request/1_42/<token>`.
[[nodiscard]] QString portalRequestPath(const QString& uniqueName, const QString& token);

/// @brief The parent window identifier of an X11 window.
/// @return `x11:<hexadecimal XID>`.
[[nodiscard]] QString x11ParentIdentifier(quintptr window);

/// @brief The parent window identifier of an exported Wayland toplevel.
/// @param[in] handle The xdg-foreign handle; empty if the export failed.
/// @return `wayland:<handle>`, or an empty string (no parent) if @p handle is empty.
[[nodiscard]] QString waylandParentIdentifier(const QString& handle);

/// @brief The `current_folder` option: the path as bytes, with the terminating NUL.
/// @return An empty array if @p folder is not a local file.
[[nodiscard]] QByteArray portalFolderBytes(const QUrl& folder);

/// @brief Reads the `Response(u, a{sv})` signal of a request.
/// @param[in] code 0 on success, 1 if the user cancelled, 2 for any other end.
/// @param[in] results The `a{sv}`; `uris` holds the chosen files.
/// @return Outcome::Accepted with the first URI of `uris`, otherwise Outcome::Cancelled.
[[nodiscard]] PortalResponse parsePortalResponse(uint code, const QVariantMap& results);

/// @endcond

} // namespace solid::qt

Q_DECLARE_METATYPE(solid::qt::PortalCondition)
Q_DECLARE_METATYPE(solid::qt::PortalFilter)
