// A window showing one model. Skeleton: the view only.
import QtQuick
import org.kde.kirigami as Kirigami
import Solid.Viewer
import Solid.Backend
import "."

Kirigami.ApplicationWindow {
    id: window

    property string initialPath: ""
    // Counts the polls of Main.qml while this window waits to be destroyed.
    property int closingTicks: 0
    readonly property var view: solidView

    title: "Solid"
    width: Backend.windowWidth
    height: Backend.windowHeight
    visible: false

    function openPath(path) {
        solidView.open(path);
    }

    pageStack.initialPage: Kirigami.Page {
        title: "Solid"
        padding: 0
        SolidView {
            id: solidView
            anchors.fill: parent
        }
    }

    Component.onCompleted: {
        Backend.configureWindow(window);
        window.visible = true;
        if (window.initialPath !== "") {
            window.openPath(window.initialPath);
        }
    }
}
