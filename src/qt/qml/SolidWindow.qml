// A window showing one model, with the other models of its folder one step away.
//
// Layout and view state are here; every other decision (key sequences, preferences, file
// names, texts of load failures) is asked of Backend. Rules shared by all actions:
//  - `blocked`: while a dialog is open, no action and no shortcut works (as in the GTK frontend);
//  - model actions wait for a model, and stop after a model was cleared or graphics failed;
//  - check states of grid, edges and orthographic are assigned from code, never bound: a click
//    replaces a binding, and the other windows would then go stale.
import QtQuick
import QtQuick.Controls as Controls
import QtQuick.Layouts
import org.kde.kirigami as Kirigami
import Qt.labs.platform as Platform
import Solid.Viewer
import Solid.Backend
import "."

Kirigami.ApplicationWindow {
    id: window

    property string initialPath: ""
    // The command line gave a file that is not on this computer: say so once the window is up.
    property bool initialNotLocal: false
    // Counts the polls of Main.qml while this window waits to be destroyed.
    property int closingTicks: 0
    readonly property var view: viewArea.view
    // Whether the previous/next buttons are shown (they hide 2.5 s after the pointer stopped).
    readonly property bool controlsShown: viewArea.controlsShown

    // True while one of the pages below is open: it is a window of its own (a dialog layer), which
    // `pageStack.layers.depth` does not count, and the view behind keeps rendering.
    property bool modalOpen: false

    // The entries of the main menu.
    signal preferencesRequested
    signal shortcutsRequested
    signal aboutRequested

    property bool showView: false
    // A model is being loaded or waits to be. The view knows: no flag of the window's own.
    readonly property bool loading: window.view.loading
    property bool hasModel: false
    property bool closed: false
    property string modelName: ""
    property bool wasMaximized: false

    readonly property bool graphicsFailed: window.view.graphicsError !== ""
    readonly property bool modelActionsEnabled: window.hasModel && !window.graphicsFailed
    readonly property bool fullscreen: window.visibility === Window.FullScreen
    readonly property bool blocked: window.modalOpen || filePortal.busy || fileDialog.visible || infoDialog.opened || pageStack.layers.depth > 1
    readonly property bool several: window.view.navigatorCount > 1
    readonly property string subtitle: {
        if (window.loading) {
            return Tr.i18n("Loading…");
        }
        if (window.several && window.hasModel) {
            return (window.view.navigatorIndex + 1) + " / " + window.view.navigatorCount;
        }
        return "";
    }

    title: window.hasModel ? window.modelName + " — Solid" : "Solid"
    width: Backend.windowWidth
    height: Backend.windowHeight
    minimumWidth: Kirigami.Units.gridUnit * 20
    minimumHeight: Kirigami.Units.gridUnit * 20

    // -- opening --------------------------------------------------------------------------

    // Shows a model. The view is shown BEFORE the request, as the GTK frontend does (a GTK area
    // that is not shown never renders; a hidden SolidView keeps its renderer, which was measured).
    // The folder is remembered only if the request was accepted.
    function openPath(path) {
        if (window.closed || window.graphicsFailed) {
            return;
        }
        window.showView = true;
        if (window.view.open(path)) {
            Backend.rememberOpen(path);
        } else if (!window.hasModel && !window.loading) {
            window.showView = false;
        }
    }

    // Shows a page in a window of its own (a Kirigami dialog layer), over this one. The view
    // behind stays visible and keeps rendering, so the effect of a preference can be watched.
    function showDialogPage(component, title, width, height) {
        if (window.modalOpen || window.closed) {
            return;
        }
        window.modalOpen = true;
        // The page is created in the window first: Kirigami would create it without a parent,
        // and Qt then warns about an item that was not placed in the scene.
        const page = component.createObject(window.pageStack, {});
        let pushed = false;
        let done = false;
        page.released.connect(() => {
            // Pushing moves the page from this window to its dialog window, and a window being
            // destroyed takes its pages with it: only the closing of the dialog counts.
            if (pushed && !done && !window.closed) {
                done = true;
                window.modalOpen = false;
                page.destroy();
            }
        });
        window.pageStack.pushDialogLayer(page, {}, {
                "title": title,
                "width": width,
                "height": height
            });
        pushed = true;
    }

    function showNotLocal() {
        window.showToast(Tr.i18n("Only files on this computer can be opened."));
    }

    function openUrl(url) {
        const path = Backend.localPath(url);
        if (path === "") {
            window.showNotLocal();
        } else {
            window.openPath(path);
        }
    }

    function chooseFile() {
        const folder = Backend.startFolder();
        if (folder.toString() !== "") {
            filePortal.currentFolder = folder;
            fileDialog.folder = folder;
        }
        filePortal.open(window);
    }

    function navigate(forward) {
        if (window.closed || window.graphicsFailed) {
            return;
        }
        window.showView = true; // a hidden view never renders
        if (forward) {
            window.view.next();
        } else {
            window.view.previous();
        }
    }

    // A short message over the window. `text` is plain text (file names are not markup), but the
    // label of a toast detects rich text by itself: Backend.toastText makes it literal.
    function showToast(text) {
        window.showPassiveNotification(Backend.toastText(text), "long");
    }

    function setFullscreen(on) {
        if (on) {
            window.wasMaximized = window.visibility === Window.Maximized;
            window.showFullScreen();
        } else if (window.wasMaximized) {
            window.showMaximized();
        } else {
            window.showNormal();
        }
    }

    // The check states come from the shared preferences; the handlers below only react to the
    // user, so a state set here does not loop back.
    function syncChecks() {
        gridAction.checked = Backend.gridEnabled;
        edgesAction.checked = Backend.edgesEnabled;
    }

    function primary(id) {
        return Backend.sequences(id)[0];
    }

    function alternates(id) {
        return Backend.sequences(id).slice(1);
    }

    // -- model events ---------------------------------------------------------------------

    Connections {
        target: window.view

        // Also after a new attach, which loads the model again: nothing here may be done twice
        // (the folder is remembered, and toasts are shown, elsewhere).
        function onModelLoaded(info) {
            window.hasModel = true;
            window.showView = true; // an earlier failure may have hidden the view
            window.modelName = Backend.modelInfo(info).name;
            infoDialog.info = info;
        }

        function onLoadFailed(path, kind, message) {
            window.showToast(Backend.describeLoadFailure(path, kind));
            if (kind === SolidView.LoadErrorKind.ModelCleared) {
                window.hasModel = false;
            }
            if (!window.hasModel) {
                // While another load is pending, the view stays, with its spinner.
                window.showView = window.loading;
                window.modelName = "";
            }
        }

        function onOperationFailed(message) {
            window.showToast(message);
        }
    }

    Connections {
        target: Backend

        function onSettingsChanged() {
            window.syncChecks();
        }
    }

    // -- actions --------------------------------------------------------------------------

    // Kirigami.ApplicationWindow has a quit action of its own (Ctrl+Q) that closes the application
    // whatever `blocked` says, also from a dialog. It is turned off: solidQuitAction below is the
    // one declaration of the key, and it is under the guard.
    Binding {
        target: window.quitAction
        property: "enabled"
        value: false
    }

    Kirigami.Action {
        id: openAction
        text: Tr.plain(Tr.i18n("_Open"))
        tooltip: Tr.i18n("Open a 3D model")
        icon.name: "document-open"
        shortcut: window.primary("open")
        enabled: !window.blocked && !window.graphicsFailed
        onTriggered: window.chooseFile()
    }

    Kirigami.Action {
        id: openEmptyAction
        text: Tr.plain(Tr.i18n("_Open…"))
        icon.name: "document-open"
        enabled: !window.blocked && !window.graphicsFailed
        onTriggered: window.chooseFile()
    }

    Kirigami.Action {
        id: infoAction
        text: Tr.i18n("Model Information")
        icon.name: "documentinfo"
        displayHint: Kirigami.DisplayHint.IconOnly | Kirigami.DisplayHint.KeepVisible
        shortcut: window.primary("info")
        enabled: !window.blocked && window.modelActionsEnabled
        onTriggered: infoDialog.open()
    }

    Kirigami.Action {
        id: previousAction
        text: Tr.i18n("Previous Model")
        icon.name: "go-previous"
        shortcut: window.primary("previous")
        alternateShortcut.sequences: window.alternates("previous")
        enabled: !window.blocked && window.several && !window.graphicsFailed
        onTriggered: window.navigate(false)
    }

    Kirigami.Action {
        id: nextAction
        text: Tr.i18n("Next Model")
        icon.name: "go-next"
        shortcut: window.primary("next")
        alternateShortcut.sequences: window.alternates("next")
        enabled: !window.blocked && window.several && !window.graphicsFailed
        onTriggered: window.navigate(true)
    }

    component StandardViewAction: Kirigami.Action {
        property string entry
        property int kind
        shortcut: window.primary(entry)
        enabled: !window.blocked && window.modelActionsEnabled
        onTriggered: window.view.setStandardView(kind)
    }

    StandardViewAction {
        id: frontAction
        text: Tr.plain(Tr.i18n("_Front"))
        entry: "view-front"
        kind: SolidView.StandardView.Front
    }
    StandardViewAction {
        id: backAction
        text: Tr.plain(Tr.i18n("_Back"))
        entry: "view-back"
        kind: SolidView.StandardView.Back
    }
    StandardViewAction {
        id: leftAction
        text: Tr.plain(Tr.i18n("_Left"))
        entry: "view-left"
        kind: SolidView.StandardView.Left
    }
    StandardViewAction {
        id: rightAction
        text: Tr.plain(Tr.i18n("_Right"))
        entry: "view-right"
        kind: SolidView.StandardView.Right
    }
    StandardViewAction {
        id: topAction
        text: Tr.plain(Tr.i18n("_Top"))
        entry: "view-top"
        kind: SolidView.StandardView.Top
    }
    StandardViewAction {
        id: bottomAction
        text: Tr.plain(Tr.i18n("_Bottom"))
        entry: "view-bottom"
        kind: SolidView.StandardView.Bottom
    }
    StandardViewAction {
        id: isometricAction
        text: Tr.plain(Tr.i18n("_Isometric"))
        entry: "view-isometric"
        kind: SolidView.StandardView.Isometric
    }

    Kirigami.Action {
        id: standardViewsAction
        text: Tr.plain(Tr.i18n("Standard _Views"))
        enabled: !window.blocked && window.modelActionsEnabled
        children: [frontAction, backAction, leftAction, rightAction, topAction, bottomAction, isometricAction]
    }

    Kirigami.Action {
        id: resetAction
        text: Tr.plain(Tr.i18n("_Reset View"))
        icon.name: "view-restore"
        shortcut: window.primary("reset-view")
        alternateShortcut.sequences: window.alternates("reset-view")
        enabled: !window.blocked && window.modelActionsEnabled
        onTriggered: window.view.resetView()
    }

    Kirigami.Action {
        id: orthographicAction
        text: Tr.plain(Tr.i18n("_Orthographic Projection"))
        checkable: true
        shortcut: window.primary("orthographic")
        enabled: !window.blocked && window.modelActionsEnabled
        onToggled: {
            if (window.blocked) {
                orthographicAction.checked = !orthographicAction.checked;
            } else {
                window.view.setOrthographic(orthographicAction.checked);
            }
        }
    }

    Kirigami.Action {
        id: gridAction
        text: Tr.plain(Tr.i18n("Show _Grid"))
        checkable: true
        shortcut: window.primary("grid")
        enabled: !window.blocked
        onToggled: {
            if (window.blocked) {
                window.syncChecks();
            } else if (gridAction.checked !== Backend.gridEnabled) {
                Backend.setGrid(gridAction.checked);
            }
        }
    }

    Kirigami.Action {
        id: edgesAction
        text: Tr.plain(Tr.i18n("Show _Edges"))
        checkable: true
        shortcut: window.primary("edges")
        enabled: !window.blocked
        onToggled: {
            if (window.blocked) {
                window.syncChecks();
            } else if (edgesAction.checked !== Backend.edgesEnabled) {
                Backend.setEdges(edgesAction.checked);
            }
        }
    }

    Kirigami.Action {
        id: fullscreenAction
        text: Tr.plain(Tr.i18n("_Fullscreen"))
        icon.name: "view-fullscreen"
        checkable: true
        shortcut: window.primary("fullscreen")
        enabled: !window.blocked
        onToggled: window.setFullscreen(fullscreenAction.checked)
    }

    // One separator serves every menu: it has no state.
    Kirigami.Action {
        id: separatorAction
        separator: true
    }

    Kirigami.Action {
        id: viewMenuAction
        text: Tr.i18n("View Options")
        icon.name: "view-visible"
        displayHint: Kirigami.DisplayHint.IconOnly | Kirigami.DisplayHint.KeepVisible
        children: [
            standardViewsAction,
            resetAction,
            separatorAction,
            orthographicAction,
            gridAction,
            edgesAction,
            separatorAction,
            fullscreenAction
        ]
    }

    // Application actions (the main menu).
    Kirigami.Action {
        id: newWindowAction
        text: Tr.plain(Tr.i18n("_New Window"))
        icon.name: "window-new"
        shortcut: window.primary("new-window")
        enabled: !window.blocked
        onTriggered: Backend.requestNewWindow()
    }
    Kirigami.Action {
        id: preferencesAction
        text: Tr.plain(Tr.i18n("_Preferences"))
        icon.name: "configure"
        shortcut: window.primary("preferences")
        enabled: !window.blocked
        onTriggered: window.preferencesRequested()
    }
    Kirigami.Action {
        id: shortcutsAction
        text: Tr.plain(Tr.i18n("_Keyboard Shortcuts"))
        icon.name: "help-keyboard-shortcuts"
        shortcut: window.primary("shortcuts")
        alternateShortcut.sequences: window.alternates("shortcuts")
        enabled: !window.blocked
        onTriggered: window.shortcutsRequested()
    }
    Kirigami.Action {
        id: aboutAction
        text: Tr.plain(Tr.i18n("_About Solid"))
        icon.name: "help-about"
        enabled: !window.blocked
        onTriggered: window.aboutRequested()
    }
    Kirigami.Action {
        id: solidQuitAction
        text: Tr.i18n("Quit")
        icon.name: "application-exit"
        shortcut: window.primary("quit")
        enabled: !window.blocked
        onTriggered: Backend.requestQuit()
    }

    // Keys that are not in a menu. Esc leaves fullscreen only while it is fullscreen: always
    // enabled, it would take the Esc of the dialogs and of the layers.
    Shortcut {
        sequences: Backend.sequences("close")
        enabled: !window.blocked
        onActivated: window.close()
    }
    Shortcut {
        sequences: Backend.sequences("leave-fullscreen")
        enabled: window.fullscreen && !window.blocked
        onActivated: window.setFullscreen(false)
    }

    // -- dialogs --------------------------------------------------------------------------

    // The desktop's own dialog (KDE's with xdg-desktop-portal-kde), through the FileChooser portal.
    FileChooserPortal {
        id: filePortal
        objectName: "filePortal"
        title: Tr.i18n("Open 3D Model")
        filters: Backend.filePortalFilters
        onAccepted: url => window.openUrl(url)
        // No portal service: the platform theme's dialog, or else Qt Widgets' QFileDialog.
        onUnavailable: fileDialog.open()
    }

    // The fallback. Not QtQuick.Dialogs: its own dialog shows every filter string as it is, patterns
    // included. This one is the theme's native dialog if there is one, else QFileDialog, which with
    // HideNameFilterDetails shows the name alone and matches names without regard to case.
    Platform.FileDialog {
        id: fileDialog
        objectName: "fileDialog"
        title: Tr.i18n("Open 3D Model")
        fileMode: Platform.FileDialog.OpenFile
        options: Platform.FileDialog.HideNameFilterDetails
        nameFilters: Backend.fileNameFilters
        onAccepted: window.openUrl(fileDialog.file)
    }

    ModelInfoDialog {
        id: infoDialog
    }

    Component {
        id: preferencesPage
        PreferencesPage {}
    }
    Component {
        id: shortcutsPage
        ShortcutsPage {}
    }
    Component {
        id: aboutPage
        AboutSolidPage {}
    }
    onPreferencesRequested: window.showDialogPage(preferencesPage, Tr.i18n("Preferences"), Kirigami.Units.gridUnit * 34, Kirigami.Units.gridUnit * 36)
    onShortcutsRequested: window.showDialogPage(shortcutsPage, Tr.i18n("Keyboard Shortcuts"), Kirigami.Units.gridUnit * 30, Kirigami.Units.gridUnit * 36)
    onAboutRequested: window.showDialogPage(aboutPage, Tr.i18n("About Solid"), Kirigami.Units.gridUnit * 30, Kirigami.Units.gridUnit * 36)

    DropArea {
        anchors.fill: parent
        onEntered: drag => {
            drag.accepted = drag.hasUrls && !window.blocked;
        }
        onDropped: drop => {
            if (drop.hasUrls && !window.blocked) {
                drop.acceptProposedAction();
                window.openUrl(drop.urls[0]);
            }
        }
    }

    // -- layout ---------------------------------------------------------------------------

    globalDrawer: Kirigami.GlobalDrawer {
        isMenu: true
        actions: [
            newWindowAction,
            separatorAction,
            preferencesAction,
            shortcutsAction,
            aboutAction,
            separatorAction,
            solidQuitAction
        ]
    }

    pageStack.globalToolBar.style: window.fullscreen ? Kirigami.ApplicationHeaderStyle.None : Kirigami.ApplicationHeaderStyle.ToolBar

    pageStack.initialPage: Kirigami.Page {
        title: window.hasModel ? window.modelName : "Solid"
        padding: 0
        actions: [openAction, infoAction, viewMenuAction]

        titleDelegate: ColumnLayout {
            spacing: 0
            Kirigami.Heading {
                level: 3
                text: window.hasModel ? window.modelName : "Solid"
                elide: Text.ElideMiddle
                textFormat: Text.PlainText
                Layout.fillWidth: true
            }
            Controls.Label {
                visible: window.subtitle !== ""
                text: window.subtitle
                font: Kirigami.Theme.smallFont
                opacity: 0.7
                Layout.fillWidth: true
            }
        }

        ViewArea {
            id: viewArea
            anchors.fill: parent
            showView: window.showView
            failed: window.graphicsFailed
            interactive: !window.blocked
            navigationIndex: window.view.navigatorIndex
            navigationCount: window.view.navigatorCount
            onPreviousRequested: window.navigate(false)
            onNextRequested: window.navigate(true)
        }

        Kirigami.PlaceholderMessage {
            anchors.centerIn: parent
            width: parent.width - Kirigami.Units.gridUnit * 4
            visible: !window.showView && !window.graphicsFailed
            icon.name: "view-visible"
            text: Tr.i18n("Open a 3D Model")
            explanation: Tr.i18n("Drop a file here or choose one to view it.")
            helpfulAction: openEmptyAction
        }

        Kirigami.PlaceholderMessage {
            anchors.centerIn: parent
            width: parent.width - Kirigami.Units.gridUnit * 4
            visible: window.graphicsFailed
            icon.name: "dialog-error"
            text: Tr.i18n("OpenGL 3.2 Is Required")
            explanation: window.view.graphicsError
        }
    }

    // -- window life ----------------------------------------------------------------------

    onClosing: {
        window.closed = true;
        Backend.rememberWindow(window.width, window.height, window.visibility === Window.Maximized, window.fullscreen);
    }

    onVisibilityChanged: fullscreenAction.checked = window.fullscreen

    Component.onCompleted: {
        Backend.configureWindow(window);
        Backend.registerView(window.view);
        window.syncChecks();
        window.visibility = Backend.windowMaximized ? Window.Maximized : Window.Windowed;
        const startupError = Backend.takeStartupError();
        if (startupError !== "") {
            window.showToast(startupError);
        }
        if (window.initialNotLocal) {
            window.showNotLocal();
        }
        if (window.initialPath !== "") {
            window.openPath(window.initialPath);
        }
    }
}
