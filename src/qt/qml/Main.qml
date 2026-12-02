// The window manager. It makes the windows on request of Backend, remembers which one was
// active last, and destroys each window once its 3D view released its graphics: a closed window
// is only hidden, its scene graph and its renderer stay alive until it is destroyed.
import QtQuick
import Solid.Backend

QtObject {
    id: root

    // Every window that exists: shown, or closed and waiting to be destroyed.
    property var windows: []
    // The closed ones, polled until their view released its graphics.
    property var closing: []
    property var lastActive: null
    // Python writes a toast to the standard error unless a visible window can show it.
    onLastActiveChanged: Backend.setToastAvailable(root.lastActive !== null)
    property bool shuttingDown: false

    readonly property Component windowComponent: Component {
        SolidWindow {}
    }

    function createWindow(path) {
        const window = windowComponent.createObject(null, { "initialPath": path });
        if (window === null) {
            console.error("Main: the window could not be created");
            root.finishIfEmpty();
            return null;
        }
        root.windows = root.windows.concat([window]);
        root.lastActive = window;
        window.activeChanged.connect(() => {
            if (window.active) {
                root.lastActive = window;
            }
        });
        window.closing.connect(() => root.closing = root.closing.concat([window]));
        return window;
    }

    // Brings a window to the front, also when it was minimized.
    function raise(target) {
        if (target.visibility === Window.Minimized) {
            target.showNormal();
        }
        target.raise();
        target.requestActivate();
    }

    // An existing window shows the model, as an image viewer does (no path: it is only brought
    // to the front). There is always one unless the application is quitting.
    function openInActive(path) {
        const target = root.lastActive;
        if (target !== null && target.visible) {
            root.raise(target);
            if (path !== "") {
                target.openPath(path);
            }
        } else if (!root.shuttingDown) {
            root.createWindow(path);
        }
    }

    function finishIfEmpty() {
        if (root.windows.length === 0) {
            Backend.windowsClosed();
        }
    }

    // The closed windows wait until the render thread released the graphics (it tells the GUI
    // thread a moment after the window was hidden). A window that never attached graphics has
    // nothing to wait for. After 2 s the window is destroyed anyway: a hang is worse.
    readonly property Timer reaper: Timer {
        interval: 20
        repeat: true
        running: root.closing.length > 0
        onTriggered: {
            const waiting = [];
            for (const window of root.closing) {
                const view = window.view;
                const released = view === null || !view.hasGraphics;
                if (released || window.closingTicks > 100) {
                    if (root.lastActive === window) {
                        root.lastActive = null;
                    }
                    root.windows = root.windows.filter(other => other !== window);
                    window.destroy();
                } else {
                    window.closingTicks += 1;
                    waiting.push(window);
                }
            }
            root.closing = waiting;
            root.finishIfEmpty();
        }
    }

    readonly property Connections backend: Connections {
        target: Backend
        function onOpenRequested(path) {
            root.openInActive(path);
        }
        function onActivateRequested() {
            root.openInActive("");
        }
        function onNewWindowRequested() {
            if (!root.shuttingDown) {
                root.createWindow("");
            }
        }
        function onToast(text) {
            const target = root.lastActive;
            if (target !== null && target.visible) {
                target.showToast(text);
            } else {
                console.warn("solid: " + text);
            }
        }
        function onQuitRequested() {
            root.shuttingDown = true;
            for (const window of root.windows) {
                if (window.visible) {
                    window.close();
                }
            }
            root.finishIfEmpty();
        }
    }

    Component.onCompleted: root.createWindow(Backend.initialFile)
}
