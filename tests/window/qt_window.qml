// Layout of the Qt Quick window test: the 3D view with a native overlay item on top of it.
// SolidView comes from the Solid.Viewer plugin (src/qt/plugin), imported from the build tree.
import QtQuick
import QtQuick.Window
import Solid.Viewer

Window {
    id: window
    objectName: "window"
    title: "Solid window test (Qt Quick)"
    width: 400
    height: 300
    visible: true
    color: "black"

    // The loader lets the test destroy and recreate the view while the window is shown.
    Loader {
        id: viewLoader
        objectName: "loader"
        anchors.fill: parent
        active: true

        sourceComponent: SolidView {
            objectName: "view"
            // The FBO texture is bottom-up in OpenGL: Qt flips it back.
            mirrorVertically: true
        }
    }

    Rectangle {
        objectName: "marker"
        x: 10
        y: 10
        width: 64
        height: 40
        color: "#ff00ff"
    }
}
