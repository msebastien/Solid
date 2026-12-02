// The translation context of the application: one KI18n context bound to the "solid" gettext
// catalog, which the GTK frontend shares. Use Tr.i18n("text"), Tr.i18nc("context", "text"),
// Tr.i18np("one", "%1 many", n). The text is the message id of translations/po/solid.pot.
//
// The GTK frontend writes mnemonics in its labels ("_Open"): the same message ids are used here,
// and Tr.plain() removes the mnemonic marker.
pragma Singleton

import QtQuick
import org.kde.ki18n

KI18nContext {
    translationDomain: "solid"

    // A label without the GTK mnemonic markers: Tr.plain(Tr.i18n("_Open")) is "Open". Only the
    // marker goes: an underscore and the letter it marks stay as one letter, a doubled "__" is a
    // literal underscore, and the CJK accelerator suffix "(_O)" is dropped with its parentheses
    // ("開く(_O)" is "開く"). An underscore at the very end marks nothing and is kept.
    function plain(text) {
        return text.replace(/\s*\(_[A-Za-z0-9]\)/g, "").replace(/_(.)/g, "$1");
    }
}
