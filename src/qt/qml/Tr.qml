// The translation context of the application: one KI18n context bound to the "solid" gettext
// catalog, which the GTK frontend shares. Use Tr.i18n("text"), Tr.i18nc("context", "text"),
// Tr.i18np("one", "%1 many", n). The text is the message id of translations/po/solid.pot.
pragma Singleton

import QtQuick
import org.kde.ki18n

KI18nContext {
    translationDomain: "solid"
}
