// The render preferences, applied at once. Shown in a dialog layer of the window, which is a
// window of its own: the 3D view behind it stays visible and keeps rendering, so every change
// can be watched.
//
// No logic here: each control tells Backend what the user did, Backend builds the new
// preferences (the same code as the GTK frontend's tests cover) and sends them to every window.
// The controls are loaded from code, never bound: reload() runs when the page opens, after
// Restore Defaults and whenever another window changes the preferences. While it runs, `loading`
// keeps the handlers of a control from reporting a change that came from Backend.
import QtQuick
import QtQuick.Controls as Controls
import QtQuick.Layouts
import org.kde.kirigami as Kirigami
import org.kde.kirigamiaddons.formcard as FormCard
import Qt.labs.platform as Platform
import Solid.Backend
import Solid.Viewer
import "."

DialogPage {
    id: page

    // True while reload() assigns the controls.
    property bool loading: false
    property string hdriPath: ""

    title: Tr.i18n("Preferences")

    function reload() {
        const state = Backend.preferencesState();
        page.loading = true;
        try {
            if (!Qt.colorEqual(backgroundColor.color, state.background)) {
                backgroundColor.color = state.background;
            }
            skyboxCombo.currentIndex = state.skybox;
            hdriRow.description = state.hdriName !== ""
                ? state.hdriName : Tr.i18nc("HDRI image", "None");
            page.hdriPath = state.hdriPath;
            hdriAmbient.checked = state.hdriAmbient;
            // A stored intensity above the slider keeps its value until the slider is moved.
            const shown = Math.min(state.lightIntensity, lightIntensity.to);
            if (Math.abs(lightIntensity.value - shown) > 1e-9) {
                lightIntensity.value = shown;
            }
            toneMapping.checked = state.toneMapping;
            antialiasingCombo.currentIndex = state.antialiasing;
            ambientOcclusion.checked = state.ambientOcclusion;
            upAxisCombo.currentIndex = state.upAxis;
        } finally {
            page.loading = false;
        }
    }

    Component.onCompleted: page.reload()

    Connections {
        target: Backend

        function onSettingsChanged() {
            page.reload();
        }
    }

    // The desktop's own dialog through the FileChooser portal; hdriDialog is the fallback.
    FileChooserPortal {
        id: hdriPortal
        objectName: "hdriPortal"
        title: Tr.i18n("Choose an HDRI Image")
        filters: Backend.hdriPortalFilters
        onAccepted: url => Backend.setHdri(url)
        onUnavailable: hdriDialog.open()
    }

    // The fallback, as in SolidWindow.qml: it shows the name of the filter alone.
    Platform.FileDialog {
        id: hdriDialog
        objectName: "hdriDialog"
        title: Tr.i18n("Choose an HDRI Image")
        fileMode: Platform.FileDialog.OpenFile
        options: Platform.FileDialog.HideNameFilterDetails
        nameFilters: Backend.hdriNameFilters
        onAccepted: Backend.setHdri(hdriDialog.file)
    }

    FormCard.FormHeader {
        title: Tr.i18n("Background")
    }

    FormCard.FormCard {
        FormCard.FormColorDelegate {
            id: backgroundColor
            objectName: "backgroundColor"
            text: Tr.i18n("Color")
            onColorChanged: {
                if (!page.loading) {
                    Backend.setBackgroundColor(backgroundColor.color);
                }
            }
        }

        // FormColorDelegate has no description: its text goes on its own line.
        FormCard.FormSectionText {
            text: Tr.i18n("Shown behind the model when no HDRI is drawn")
        }

        FormCard.FormComboBoxDelegate {
            id: skyboxCombo
            objectName: "skyboxCombo"
            text: Tr.i18n("HDRI Background")
            description: Tr.i18n("How the HDRI image is drawn behind the model")
            model: [Tr.i18n("Hidden"), Tr.i18n("Visible"), Tr.i18n("Blurred")]
            onActivated: index => Backend.setSkybox(index)
        }
    }

    FormCard.FormHeader {
        title: Tr.i18n("Environment")
    }

    FormCard.FormCard {
        FormCard.FormButtonDelegate {
            id: hdriRow
            objectName: "hdriRow"
            text: Tr.i18n("HDRI Image")
            icon.name: "document-open"
            onClicked: hdriPortal.open(Window.window)

            Controls.ToolTip.text: page.hdriPath
            Controls.ToolTip.visible: hdriRow.hovered && page.hdriPath !== ""
            Controls.ToolTip.delay: Kirigami.Units.toolTipDelay
        }

        FormCard.FormButtonDelegate {
            id: hdriClear
            objectName: "hdriClear"
            text: Tr.i18n("Remove the HDRI image")
            icon.name: "edit-clear"
            enabled: page.hdriPath !== ""
            onClicked: Backend.clearHdri()
        }

        FormCard.FormSwitchDelegate {
            id: hdriAmbient
            objectName: "hdriAmbient"
            text: Tr.i18n("Light the Model")
            description: Tr.i18n("Use the HDRI image as ambient light")
            onToggled: Backend.setFlag("hdri_ambient", hdriAmbient.checked)
        }
    }

    FormCard.FormHeader {
        title: Tr.i18n("Quality")
    }

    FormCard.FormCard {
        FormCard.FormSliderDelegate {
            id: lightIntensity
            objectName: "lightIntensity"
            label: Tr.i18n("Light Intensity")
            valueText: lightIntensity.value.toFixed(1)
            from: 0
            to: 5
            stepSize: 0.1
            onMoved: Backend.setLightIntensity(lightIntensity.value)
        }

        FormCard.FormSwitchDelegate {
            id: toneMapping
            objectName: "toneMapping"
            text: Tr.i18n("Tone Mapping")
            onToggled: Backend.setFlag("tone_mapping", toneMapping.checked)
        }

        FormCard.FormComboBoxDelegate {
            id: antialiasingCombo
            objectName: "antialiasingCombo"
            text: Tr.i18n("Anti-aliasing")
            model: [Tr.i18nc("Anti-aliasing", "None"), "FXAA", "SSAA", "TAA"]
            onActivated: index => Backend.setAntialiasing(index)
        }

        FormCard.FormSwitchDelegate {
            id: ambientOcclusion
            objectName: "ambientOcclusion"
            text: Tr.i18n("Ambient Occlusion")
            description: Tr.i18n("Darkens creases and contact areas")
            onToggled: Backend.setFlag("ambient_occlusion", ambientOcclusion.checked)
        }
    }

    FormCard.FormHeader {
        title: Tr.i18n("Scene")
    }

    FormCard.FormCard {
        FormCard.FormComboBoxDelegate {
            id: upAxisCombo
            objectName: "upAxisCombo"
            text: Tr.i18n("Up Axis")
            description: Tr.i18n("The direction that points up in the model")
            model: ["+Y", "+Z", "−Y", "−Z", "+X", "−X"]
            onActivated: index => Backend.setUpAxis(index)
        }
    }

    FormCard.FormCard {
        Layout.topMargin: Kirigami.Units.largeSpacing

        FormCard.FormButtonDelegate {
            objectName: "restoreDefaults"
            text: Tr.i18n("Restore Defaults")
            icon.name: "edit-undo"
            onClicked: Backend.restoreDefaults()
        }
    }
}
