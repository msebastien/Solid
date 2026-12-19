#pragma once

/// @file file_chooser_portal.hpp
/// @brief FileChooserPortal, the client of the `org.freedesktop.portal.FileChooser` portal.

#include <QtCore/QObject>
#include <QtCore/QPointer>
#include <QtCore/QString>
#include <QtCore/QUrl>
#include <QtCore/QVariant>
#include <QtDBus/QDBusConnection>
#include <QtDBus/QDBusServiceWatcher>
#include <QtGui/QWindow>
#include <QtQml/qqmlregistration.h>
#include <cstdint>
#include <optional>

namespace solid::qt {

/// @brief QML element (`FileChooserPortal`, import `Solid.Viewer`): asks the desktop for one
///        existing file through the XDG FileChooser portal.
///
/// The desktop draws the dialog (KDE's with xdg-desktop-portal-kde, GTK's elsewhere), in or out
/// of a sandbox, whatever the Qt platform theme: that is the point of using the portal rather
/// than `QtQuick.Dialogs.FileDialog`, which is native only if the theme provides a helper.
///
/// Why C++: the portal's `filters` (`a(sa(us))`) cannot be marshalled from PySide6, whose
/// `QDBusArgument` cannot append basic values. What to offer and what to do with the answer stay
/// in Python and QML.
///
/// Threading: GUI thread only. open() returns at once; the answer arrives as one of the
/// signals accepted(), rejected() or unavailable(), never before open() returned.
///
/// Typical use:
/// @code{.qml}
/// FileChooserPortal {
///     id: portal
///     title: "Open"
///     filters: [{name: "Images", patterns: ["*.png", "*.[jJ][pP][gG]"]}]
///     onAccepted: url => openUrl(url)
///     onUnavailable: fallbackDialog.open()
/// }
/// // ...
/// portal.open(window)
/// @endcode
class FileChooserPortal : public QObject {
    Q_OBJECT
    QML_ELEMENT
    Q_DISABLE_COPY_MOVE(FileChooserPortal)

    /// Title of the dialog.
    Q_PROPERTY(QString title READ title WRITE setTitle NOTIFY titleChanged)
    /// What the file type list offers: a list of `{name, patterns}` objects. The first one is
    /// the default. The patterns are globs and are matched by the portal's backend: write
    /// `*.[gG][lL][bB]` to match without regard to case, which every backend understands.
    /// With no (valid) filter, every file is offered.
    Q_PROPERTY(QVariantList filters READ filters WRITE setFilters NOTIFY filtersChanged)
    /// The folder shown first; ignored if it is not a local directory.
    Q_PROPERTY(
        QUrl currentFolder READ currentFolder WRITE setCurrentFolder NOTIFY currentFolderChanged)
    /// True from open() until the answer: the dialog is on screen (or being asked for).
    Q_PROPERTY(bool busy READ busy NOTIFY busyChanged)

public:
    /// @brief Creates the element.
    /// @param[in] parent Owner.
    explicit FileChooserPortal(QObject* parent = nullptr);

    /// @brief Closes the request still open, if any.
    ~FileChooserPortal() override;

    [[nodiscard]] QString title() const {
        return title_;
    }
    void setTitle(const QString& title);

    [[nodiscard]] QVariantList filters() const {
        return filters_;
    }
    void setFilters(const QVariantList& filters);

    [[nodiscard]] QUrl currentFolder() const {
        return currentFolder_;
    }
    void setCurrentFolder(const QUrl& folder);

    [[nodiscard]] bool busy() const {
        return busy_;
    }

    /// @brief Shows the dialog, modal to @p parent.
    ///
    /// The window is given to the portal so that the dialog stays on top of it: on X11 by its
    /// identifier, on Wayland by exporting it (xdg-foreign, through KWindowSystem). If that is
    /// not possible the dialog is not attached to any window.
    /// Does nothing if a dialog is already open.
    /// @param[in] parent The window the dialog belongs to; may be null (no parent).
    Q_INVOKABLE void open(QWindow* parent);

    /// @brief Closes the dialog. Neither accepted() nor rejected() is emitted.
    Q_INVOKABLE void cancel();

    /// @brief Uses another bus than the session bus (tests).
    /// @param[in] bus A connected connection that outlives this object.
    void setBus(const QDBusConnection& bus);

Q_SIGNALS:
    void titleChanged();
    void filtersChanged();
    void currentFolderChanged();
    void busyChanged();

    /// @brief The user chose a file.
    /// @param[in] url A `file:` URL.
    void accepted(const QUrl& url);

    /// @brief The user dismissed the dialog (or the portal ended the request without a file).
    void rejected();

    /// @brief The portal could not be asked (no portal service, or it refused the request): show
    ///        another dialog instead. busy is false again.
    void unavailable();

private Q_SLOTS:
    void onResponse(uint code, const QVariantMap& results);

private:
    /// Sends OpenFile for the request of @p generation, unless that request was cancelled.
    void sendRequest(const QString& parentIdentifier, std::uint64_t generation);
    /// Ends the current request: unsubscribes, unexports the window, clears busy.
    /// @param[in] notify Emit busyChanged (false in the destructor: the QML tree is going away).
    void finish(bool notify = true);
    /// Asks the portal to close the request in flight.
    void closeRequest();
    void setBusy(bool busy);
    [[nodiscard]] QDBusConnection bus() const;

    QString title_;
    QVariantList filters_;
    QUrl currentFolder_;
    bool busy_ = false;
    std::optional<QDBusConnection> bus_; ///< Unset: the session bus.
    /// Identifies the request in flight, so that a late reply of a cancelled one is ignored.
    std::uint64_t generation_ = 0;
    QString requestPath_;              ///< Where Response is subscribed; empty if not.
    QPointer<QWindow> exportedWindow_; ///< Exported through xdg-foreign, to unexport.
    /// Watches the portal service while a dialog is open: if it goes away no Response will come.
    QPointer<QDBusServiceWatcher> serviceWatcher_;
};

} // namespace solid::qt
