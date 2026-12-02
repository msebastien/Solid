// The keyboard shortcuts and mouse gestures. Built from the table that the actions of the
// window take their keys from (Backend.shortcutGroups), so a key shown here always works.
import QtQuick
import QtQuick.Controls as Controls
import QtQuick.Layouts
import org.kde.kirigami as Kirigami
import org.kde.kirigamiaddons.formcard as FormCard
import Solid.Backend
import "."

DialogPage {
    id: page

    readonly property var groups: Backend.shortcutGroups()

    title: Tr.i18n("Keyboard Shortcuts")

    Repeater {
        model: page.groups

        delegate: ColumnLayout {
            id: section

            required property var modelData

            Layout.fillWidth: true
            spacing: 0

            FormCard.FormHeader {
                title: section.modelData.title
            }

            FormCard.FormCard {
                Repeater {
                    model: section.modelData.rows

                    delegate: FormCard.FormTextDelegate {
                        required property var modelData

                        text: modelData.title
                        description: modelData.description
                        trailing: Controls.Label {
                            visible: modelData.keys.length > 0
                            text: modelData.keys.join(" / ")
                            color: Kirigami.Theme.disabledTextColor
                        }
                    }
                }
            }
        }
    }
}
