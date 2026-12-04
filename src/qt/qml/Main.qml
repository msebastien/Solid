// The window manager. It makes the windows on request of Backend, remembers in which order they
// were active, and destroys each window once its 3D view released its graphics: a closed window
// is only hidden, its scene graph and its renderer stay alive until it is destroyed.
import QtQuick
import Solid.Backend

QtObject {
    id: root

    // Every window that exists: shown, or closed and waiting to be destroyed.
    property var windows: []
    // The closed ones, polled until their view released its graphics.
    property var closing: []
    // The open windows, the one that was active last at the end. A window that is closed leaves
    // the list at once (it is only hidden until the reaper destroys it), so that the one before it
    // takes over, as the active window of the GTK frontend does.
    property var recent: []
    // The window that requests of Backend (a file, a toast) go to: null if none is open.
    property var lastActive: null
    // Python writes a toast to the standard error unless a visible window can show it.
    onLastActiveChanged: Backend.setToastAvailable(root.lastActive !== null)
    property bool shuttingDown: false

    readonly property Component windowComponent: Component {
        SolidWindow {}
    }

    function createWindow(path, notLocal) {
        const window = windowComponent.createObject(null, {
                "initialPath": path,
                "initialNotLocal": notLocal === true
            });
        if (window === null) {
            console.error("Main: the window could not be created");
            root.finishIfEmpty();
            return null;
        }
        root.windows = root.windows.concat([window]);
        root.touch(window);
        window.activeChanged.connect(() => {
            if (window.active && !window.closed) {
                root.touch(window);
            }
        });
        window.closing.connect(() => {
            root.forget(window);
            root.closing = root.closing.concat([window]);
        });
        return window;
    }

    // The window is the most recently used one.
    function touch(window) {
        root.recent = root.recent.filter(other => other !== window).concat([window]);
        root.lastActive = window;
    }

    // The window is closed: the one that was active before it is the active one again.
    function forget(window) {
        root.recent = root.recent.filter(other => other !== window);
        root.lastActive = root.recent.length > 0 ? root.recent[root.recent.length - 1] : null;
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
    // to the front; notLocal: it tells that the file asked for cannot be opened). There is always
    // one unless the application is quitting.
    function openInActive(path, notLocal) {
        const target = root.lastActive;
        if (target !== null && target.visible) {
            root.raise(target);
            if (notLocal) {
                target.showNotLocal();
            } else if (path !== "") {
                target.openPath(path);
            }
        } else if (!root.shuttingDown) {
            root.createWindow(path, notLocal);
        }
    }

    function finishIfEmpty() {
        if (root.windows.length === 0) {
            Backend.windowsClosed();
        }
    }

    // The closed windows wait until the render thread asked for the release of the graphics (it
    // tells the GUI thread a moment after the window was hidden); the release itself, which may
    // wait for a load, does not need the window. A window that never attached graphics has
    // nothing to wait for. With the basic render loop, the renderer goes only when the window is
    // destroyed. After 2 s the window is destroyed anyway: a hang is worse.
    readonly property Timer reaper: Timer {
        interval: 20
        repeat: true
        running: root.closing.length > 0
        onTriggered: {
            const waiting = [];
            for (const window of root.closing) {
                const view = window.view;
                const released = view === null || !view.hasGraphics || view.releaseRequested || view.renderOnGuiThread;
                if (released || window.closingTicks > 100) {
                    root.forget(window);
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
            root.openInActive(path, false);
        }
        function onNotLocalRequested() {
            root.openInActive("", true);
        }
        function onActivateRequested() {
            root.openInActive("", false);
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

    Component.onCompleted: root.createWindow(Backend.initialFile, Backend.initialNotLocal)
}
