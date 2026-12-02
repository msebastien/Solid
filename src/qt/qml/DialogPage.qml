// The base of the pages shown in a dialog layer (preferences, shortcuts, About): a form page
// that tells its window when its dialog is gone, whichever way the dialog was closed. The window
// that shows the page then destroys it.
import QtQuick
import org.kde.kirigamiaddons.formcard as FormCard

FormCard.FormCardPage {
    id: root

    // Emitted when the page has no window: while it moves into its dialog window (the window
    // that shows it ignores that one), when the dialog window closed, and on destruction.
    signal released

    Window.onWindowChanged: {
        if (Window.window === null) {
            root.released();
        }
    }

    Component.onDestruction: root.released()
}
