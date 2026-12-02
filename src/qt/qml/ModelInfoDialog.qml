// The model information: the file, its folder and what the model holds. The texts come from
// Backend.modelInfo (the numbers have the digit grouping of the locale).
import QtQuick
import QtQuick.Controls as Controls
import QtQuick.Layouts
import org.kde.kirigami as Kirigami
import Solid.Backend
import "."

Kirigami.Dialog {
    id: dialog

    // The `modelLoaded` map of the view; empty until a model was loaded.
    property var info: ({})
    readonly property var texts: Backend.modelInfo(dialog.info)

    title: Tr.i18n("Model Information")
    standardButtons: Kirigami.Dialog.Close
    preferredWidth: Kirigami.Units.gridUnit * 24

    Kirigami.FormLayout {
        Kirigami.SelectableLabel {
            Kirigami.FormData.label: Tr.i18n("File")
            text: dialog.texts.name
            textFormat: Text.PlainText
            wrapMode: Text.WrapAnywhere
            Layout.maximumWidth: Kirigami.Units.gridUnit * 18
        }
        Kirigami.SelectableLabel {
            Kirigami.FormData.label: Tr.i18n("Folder")
            text: dialog.texts.folder
            textFormat: Text.PlainText
            wrapMode: Text.WrapAnywhere
            Layout.maximumWidth: Kirigami.Units.gridUnit * 18
        }
        Controls.Label {
            Kirigami.FormData.label: Tr.i18n("Points")
            text: dialog.texts.points
        }
        Controls.Label {
            Kirigami.FormData.label: Tr.i18n("Cells")
            text: dialog.texts.cells
        }
        Controls.Label {
            Kirigami.FormData.label: Tr.i18n("Objects")
            text: dialog.texts.objects
        }
        Controls.Label {
            Kirigami.FormData.label: Tr.i18n("Files")
            text: dialog.texts.files
        }
    }
}
