// The 3D view, the spinner of a load, the pointer input that moves the camera, and the
// previous/next buttons that float over it. SolidWindow decides when the view is shown and what
// the buttons do.
import QtQuick
import QtQuick.Controls as Controls
import org.kde.kirigami as Kirigami
import Solid.Viewer
import Solid.Backend
import "."

Item {
    id: root

    readonly property alias view: solidView
    // Whether the view is shown (there is a model, or one is being loaded). It is set BEFORE a
    // model is requested.
    property bool showView: false
    // The graphics failed: the view stays hidden for good.
    property bool failed: false
    // False while a dialog is open: the buttons must not react behind it.
    property bool interactive: true
    property int navigationIndex: 0
    property int navigationCount: 0

    signal previousRequested
    signal nextRequested

    readonly property bool several: navigationCount > 1
    property bool controlsShown: false

    function showControls() {
        // `several` is not evaluated yet when the count handler runs: read the count itself.
        if (root.navigationCount > 1) {
            root.controlsShown = true;
            hideTimer.restart();
        }
    }

    onNavigationCountChanged: {
        if (root.navigationCount > 1) {
            root.showControls();
        } else {
            root.controlsShown = false;
            hideTimer.stop();
        }
    }
    onNavigationIndexChanged: root.showControls()

    SolidView {
        id: solidView
        anchors.fill: parent
        visible: root.showView && !root.failed
    }

    // Shown while a model loads, over the previous one or over an empty view. The backdrop keeps
    // the spinner readable on any background. It comes before the input item, which stays above:
    // the spinner never takes the pointer.
    Rectangle {
        id: loadingBox
        objectName: "loadingBox"
        anchors.centerIn: parent
        visible: solidView.visible && solidView.loading
        Kirigami.Theme.inherit: false
        Kirigami.Theme.colorSet: Kirigami.Theme.Complementary
        width: busyIndicator.width + Kirigami.Units.largeSpacing * 2
        height: busyIndicator.height + Kirigami.Units.largeSpacing * 2
        radius: Kirigami.Units.largeSpacing
        color: Qt.alpha(Kirigami.Theme.backgroundColor, 0.8)

        Controls.BusyIndicator {
            id: busyIndicator
            objectName: "busyIndicator"
            anchors.centerIn: parent
            running: loadingBox.visible
            Accessible.name: Tr.i18n("Loading…")
        }
    }

    // The pointer handlers are on their own item, below the buttons: a handler on the parent
    // of a button could take over a drag that starts on the button.
    Item {
        id: input
        anchors.fill: parent
        enabled: solidView.visible

        // One handler for every button and every modifier: Backend.dragKind chooses what the
        // drag does (a button wins over a modifier, Shift wins over Control).
        DragHandler {
            id: drag
            property bool began: false
            target: null
            acceptedButtons: Qt.AllButtons
            acceptedModifiers: Qt.KeyboardModifierMask
            maximumPointCount: 1
            onActiveChanged: {
                if (drag.active) {
                    const kind = Backend.dragKind(drag.centroid.pressedButtons, drag.centroid.modifiers);
                    solidView.beginGesture(kind, drag.centroid.pressPosition.x, drag.centroid.pressPosition.y);
                    drag.began = true;
                } else if (drag.began) {
                    drag.began = false;
                    solidView.endGesture();
                }
            }
            onCentroidChanged: {
                if (drag.active && drag.began) {
                    solidView.updateGesture(drag.centroid.position.x, drag.centroid.position.y);
                }
            }
        }

        // The system already applied the user's natural scrolling: `inverted` is not consulted.
        WheelHandler {
            target: null
            acceptedDevices: PointerDevice.Mouse | PointerDevice.TouchPad
            onWheel: event => {
                const steps = Backend.wheelSteps(event.angleDelta.y, event.pixelDelta.y);
                if (steps !== 0) {
                    solidView.scroll(steps);
                }
            }
        }

        // scaleChanged and rotationChanged carry the change since the previous event.
        PinchHandler {
            target: null
            minimumPointCount: 2
            maximumPointCount: 2
            minimumScale: 1e-6
            maximumScale: 1e6
            minimumRotation: -1e6
            maximumRotation: 1e6
            onScaleChanged: delta => solidView.pinch(delta, centroid.position.x, centroid.position.y)
            onRotationChanged: delta => solidView.rotate(delta)
        }

        TapHandler {
            target: null
            acceptedButtons: Qt.LeftButton
            onDoubleTapped: solidView.resetView()
        }

        // Qt re-delivers the last hover when the items under the pointer change (the buttons
        // appear, then vanish): only a real move shows the buttons, or they would never hide.
        HoverHandler {
            id: hover
            property real lastX: -1
            property real lastY: -1
            onPointChanged: {
                const position = hover.point.scenePosition;
                if (position.x !== hover.lastX || position.y !== hover.lastY) {
                    hover.lastX = position.x;
                    hover.lastY = position.y;
                    root.showControls();
                }
            }
        }
    }

    Timer {
        id: hideTimer
        interval: 2500
        running: false
        // Stay while the pointer is on a button.
        onTriggered: {
            if (previousButton.hovered || nextButton.hovered) {
                hideTimer.restart();
            } else {
                root.controlsShown = false;
            }
        }
    }

    component OsdButton: Controls.RoundButton {
        Kirigami.Theme.inherit: false
        Kirigami.Theme.colorSet: Kirigami.Theme.Complementary
        anchors.verticalCenter: parent.verticalCenter
        enabled: root.several && root.interactive
        opacity: root.controlsShown ? 1 : 0
        visible: opacity > 0
        icon.color: Kirigami.Theme.textColor
        display: Controls.AbstractButton.IconOnly
        Controls.ToolTip.visible: hovered
        Controls.ToolTip.delay: Kirigami.Units.toolTipDelay
        background: Rectangle {
            radius: width / 2
            color: Qt.alpha(Kirigami.Theme.backgroundColor, 0.8)
        }
        Behavior on opacity {
            NumberAnimation {
                duration: Kirigami.Units.longDuration
            }
        }
    }

    OsdButton {
        id: previousButton
        anchors.left: parent.left
        anchors.leftMargin: Kirigami.Units.largeSpacing
        icon.name: "go-previous"
        Controls.ToolTip.text: Tr.i18n("Previous Model")
        onClicked: root.previousRequested()
    }

    OsdButton {
        id: nextButton
        anchors.right: parent.right
        anchors.rightMargin: Kirigami.Units.largeSpacing
        icon.name: "go-next"
        Controls.ToolTip.text: Tr.i18n("Next Model")
        onClicked: root.nextRequested()
    }

    // The position in the folder, where the title may be hidden (fullscreen).
    Rectangle {
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottom: parent.bottom
        anchors.bottomMargin: Kirigami.Units.largeSpacing
        Kirigami.Theme.inherit: false
        Kirigami.Theme.colorSet: Kirigami.Theme.Complementary
        width: counter.implicitWidth + Kirigami.Units.gridUnit
        height: counter.implicitHeight + Kirigami.Units.smallSpacing * 2
        radius: height / 2
        color: Qt.alpha(Kirigami.Theme.backgroundColor, 0.8)
        opacity: root.controlsShown ? 1 : 0
        visible: opacity > 0
        Behavior on opacity {
            NumberAnimation {
                duration: Kirigami.Units.longDuration
            }
        }

        Controls.Label {
            id: counter
            anchors.centerIn: parent
            color: Kirigami.Theme.textColor
            text: (root.navigationIndex + 1) + " / " + root.navigationCount
        }
    }
}
