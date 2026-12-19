# Solid app: Qt & Kirigami GUI/Frontend

The KDE frontend of Solid. Logic is written in Python (PySide6) on top of the `libsolid` Python
binding. Every layout is QML, never Python source. The only C++ is the QML plugin `Solid.Viewer`
(the 3D view, and the client of the FileChooser desktop portal). The GTK frontend and the Qt frontend must offer the same features.

## Building and running

Building the app stages the Python package and the QML files in the build tree and generates the
launcher and the desktop file. The QML plugin is compiled. `cmake --install` installs it too
(component `Application`): the plugin (`libsolid_qt_viewer.so`, `qmldir` and the type information of
`Solid.Viewer`) in `<prefix>/lib/<app ID>/qml/Solid/Viewer`, with a run path that finds `libsolid.so`
for any prefix, and, with `SOLID_BUILD_PYTHON=ON`, the packages and their `_config.py` in
`<prefix>/share/<app ID>/python`, the QML files in `<prefix>/share/<app ID>/qml`,
`default-settings.json` in `<prefix>/share/<app ID>`, the launcher in `<prefix>/bin`, the desktop
file, the metainfo, the icons and one `solid.mo` per language. The launcher, `_config.py` (which
names the QML directory, the QML import path made of the plugin and QML directories, the icon and
the catalogs) and the desktop file are generated when installing, with the absolute paths of the
prefix chosen then. Without the Python binding only the plugin is built and installed.

```sh
uv sync --no-install-project
cmake --preset debug -DSOLID_BUILD_PYTHON=ON -DSOLID_FRONTEND=qt \
      -DPython_EXECUTABLE="$PWD/.venv/bin/python"
cmake --build build -j
build/bin/solid [MODEL...]
```

| Requirement | Notes |
| --- | --- |
| Qt 6.8+ | Core, Gui, Qml, Quick, QuickControls2, OpenGL, Widgets, Network, DBus. |
| PySide6, numpy, pydantic | For the interpreter that runs the app. The project `.venv` has no PySide6 (a system package), so CMake uses the first interpreter that has everything: `-DSOLID_QT_PYTHON`, then `Python_EXECUTABLE`, then `/usr/bin/python3`. An install always uses `SOLID_INSTALL_PYTHON` (`/usr/bin/python3` by default). |
| Kirigami, Kirigami Addons (FormCard), KI18n, KCoreAddons | QML modules, checked at configure time (Arch: `kirigami`, `kirigami-addons`, `ki18n`, `kcoreaddons`). |
| KWindowSystem 6.28+ | Linked by the QML plugin, to hand the window to the file dialog's portal (`kwindowsystem`). |
| `xdg-desktop-portal-kde` | Recommended on Plasma: the file dialogs are the desktop's own, asked of the `org.freedesktop.portal.FileChooser` portal (`FileChooserPortal`, whatever the Qt platform theme). Any other backend (GTK, GNOME) draws its own dialog. With no portal service, `Qt.labs.platform`'s `FileDialog` is the fallback (never `QtQuick.Dialogs`, whose own dialog prints the patterns of every filter): the platform theme's dialog, or else Qt Widgets' `QFileDialog` (hence the `QApplication`). Both show the name of a filter alone (`HideNameFilterDetails`) and match without regard to case. |
| `qqc2-desktop-style` | Recommended. It gives the Breeze look (`org.kde.desktop`). Without it the app runs with the Fusion style, and only the look differs. `QT_QUICK_CONTROLS_STYLE` overrides the choice. |
| `qmllint` (`qt6-tools`) | Only for the `qt.qmllint` check. |

The launcher `build/bin/solid` sets `GLIBC_TUNABLES=glibc.rtld.optional_static_tls=4096` before the
interpreter starts (see [libsolid/README.md](../../libsolid/README.md#python-import-and-glibc_tunables)),
the `PYTHONPATH` of the build tree, and `XDG_DATA_DIRS` so that KI18n finds the compiled
translations. Do not run `python -m solid_qt` by hand without them.

### Installing

An install uses the system Python only (`SOLID_INSTALL_PYTHON`, `/usr/bin/python3` by default),
and the packages of the table above must be installed for it. The commands and the prefixes are
in the root [README](../../README.md#install):

```sh
cmake -B build-install-qt -DCMAKE_BUILD_TYPE=Release -DSOLID_BUILD_PYTHON=ON -DSOLID_FRONTEND=qt
cmake --build build-install-qt -j
sudo cmake --install build-install-qt    # /usr/local/bin/solid, and the files below
solid
```

Without root, `cmake --install build-install-qt` installs under `~/.local` (`~/.local/bin/solid`).
The Qt frontend installs, in component `Application`: the QML plugin `Solid.Viewer` under
`lib/<app ID>/qml/Solid/Viewer` (with a run path that finds `libsolid.so` for any prefix); the
packages `solid_common` and `solid_qt` with their `_config.py`, the QML files under
`share/<app ID>/qml`, `default-settings.json` under `share/<app ID>`, the launcher `bin/solid`, the
desktop entry, the metainfo, the icons and the translations. The `libsolid` Python package goes to
`lib/<app ID>/python` (component `Python`). The launcher starts `SOLID_INSTALL_PYTHON` and does not
use a virtual environment.

The plugin is also built and installed without the Python binding (`SOLID_BUILD_PYTHON=OFF`);
then there is no application.

## Features

The same as the GTK frontend:

- Open a model: file dialog (Ctrl+O), command line, drag and drop. The dialog is the desktop's own,
  asked of the FileChooser portal (see the requirements), and its file filter lists the navigable
  formats of libsolid under the name "3D Models" (raster images are left out: they are textures and
  HDRIs); "All Files" is the other one. The HDRI picker of the preferences works the same way.
- Previous and next model of the same folder (buttons over the view, Left/Right, Page Up/Down),
  with the position `3 / 12`.
- Mouse: left drag orbits, middle drag or Shift+left pans, right drag or Ctrl+left dollies, wheel
  zooms, double click resets the view. Touch: one finger orbits, pinch zooms, twist turns around
  the vertical axis.
- View menu: standard views, orthographic projection, reset view, grid, edges, fullscreen (F11).
- A spinner over the view while a model loads; the previous model stays on screen.
- Model information dialog.
- Preferences page (Kirigami Addons FormCard), applied at once to every window and kept in
  `$XDG_CONFIG_HOME/<app ID>/settings.json`; window size, maximized state and last folder in
  `$XDG_STATE_HOME/<app ID>/state.json` (the app ID is `SOLID_APP_ID`,
  `io.github.msebastien.Solid` by default). Both files are the ones of the GTK frontend, so the two
  frontends share the user's settings. The defaults (first start, "Restore Defaults", which keeps
  the grid and the edges) are `default-settings.json` of the application data
  (`<build>/share/<app ID>/` in a build tree), generated at build time from `ViewerSettings()`:
  a reinstall overwrites any edit, and without the file the defaults of the code apply.
  `settings.json` only holds what differs from them, and is read over them, so a default that a
  newer version changes reaches the users who did not change that preference. The Qt
  application name is the app ID too, so what Qt and KDE keep for the application (for instance
  the QML cache) is named after it. Screen readers get that name too, so they announce the ID
  rather than "Solid".
- Keyboard shortcuts page and About page (with the libsolid, f3d, VTK and plugin versions).
- Several windows. A second launch hands its files to the running instance (a local socket in
  `$XDG_RUNTIME_DIR`) and exits; `--no-single-instance` disables this (tests). The running
  instance acts on a request only after the second launch confirmed that it got the
  acknowledgement, so a launch that gave up waiting for an instance that was still starting runs
  on its own and nothing is opened twice. The socket is closed as soon as the application starts
  to quit: a launch after that becomes the new running instance. Files are read as GLib reads a
  command line argument (relative to the working directory, symbolic links kept, `file:` URIs
  accepted; a URI of another computer gives the message "Only files on this computer can be
  opened."). A file or toast goes to the window that was active last among the open ones.
- Translations: the catalog `translations/solid.pot` is shared with the GTK frontend. QML
  strings use `Tr.i18n(...)` (KI18n), Python strings use gettext.

## Layout of the code

| Path | Role |
| --- | --- |
| `solid_qt/__main__.py`, `bootstrap.py` | Entry point. `QApplication` (the KDE desktop style draws through `QStyle`), translations, style. |
| `solid_qt/application.py` | The QML engine, the shared state, the life cycle, SIGINT. |
| `solid_qt/backend.py` | `Backend`, the object QML talks to (QML module `Solid.Backend`). |
| `solid_qt/single_instance.py`, `instance_message.py` | The local socket and the message format (parsing and validation have no Qt). |
| `solid_qt/shortcuts.py`, `shortcut_labels.py` | The one table of keys and gestures; native key text. |
| `solid_qt/options.py`, `preferences.py`, `files.py`, `input.py`, `about.py` | Toolkit-free logic, unit-tested without Qt: engine options, preference edits, file filters, drag and wheel arithmetic, About texts. |
| `qml/*.qml` | Every layout: `Main` (window manager), `SolidWindow`, `ViewArea`, preferences, shortcuts, About, model information. |
| `plugin/` | The C++ QML plugin `Solid.Viewer`: `SolidView`, `SolidGraphics`, and `FileChooserPortal` (the portal client; `portal_wire.*` holds its data formats and pure functions). |
| `../common/solid_common/` | Code shared with the GTK frontend: settings files, app state with delayed saving, file filters, load error messages, i18n. |

Each key sequence is declared once, in `shortcuts.py`; the actions and the shortcuts page read it
through the backend. The modules that import Qt are imported explicitly, so the toolkit-free ones
run under the project `.venv`, which has no PySide6.

### Integration with the 3D view

The 3D view is the C++ item `SolidView`. Python does not subclass `QQuickFramebufferObject`:
PySide6 cannot host it safely (framebuffer ownership and GIL deadlocks at render-thread teardown).

- Call `SolidGraphics.configure()` **before the first window is created**: it selects desktop
  OpenGL 3.2 core with depth and stencil buffers. Desktop OpenGL is asked for explicitly: left
  unset, Qt creates an OpenGL ES context on NVIDIA Wayland.
- Drive the view through its properties, signals and invokables. Pass enumerations as `int`.
- A failure to attach the graphics is reported by `SolidView.graphicsFailed(message)` once per
  view, and the window shows an error page.

The full recipe, the API tables and the design rationale are in
[libsolid/README.md](../../libsolid/README.md#qt-recipe).

Lifecycle rules (learned the hard way):

- Closing a window is not destroying it: the window is hidden, the app waits until the view
  asked for the release of its graphics (`releaseRequested` is true or `hasGraphics` false), then
  destroys it. With the basic render loop (`renderOnGuiThread`) it does not wait: the release
  happens only when the window is destroyed. At the last window the QML
  engine is deleted and the app quits. `quitOnLastWindowClosed` stays false.
- Qt keeps the scene graph of a hidden window by default, so the backend turns that off
  (`setPersistentGraphics(false)`, `setPersistentSceneGraph(false)`).
- Dialogs open with `pageStack.pushDialogLayer` (a separate window, so the view keeps rendering).
  It does not count in `layers.depth`: a dialog sets `modalOpen` to block the actions and keys.
- libsolid loads and draws on one thread per view, so a long load freezes no window. It
  serializes the f3d calls with a process-wide lock (see libsolid/README.md), so a load in one
  window delays the new frames of the others, which keep showing their last one.

## Tests

- `ctest --test-dir build -L qt`: the plugin tests (headless) and the static checks of the app (the
  desktop file, the metainfo, the translation file list, `qmllint`).
- `ctest --test-dir build -R python.test_qt`: the toolkit-free logic, no display needed.
- `ctest --test-dir build -R window.qt`: `qt_window` (the bare view) and `qt_app` (the real
  application) on Wayland and X11, at scale 1 and 2. They need a graphical session, and a skip is
  not a pass. See [Running the tests](../../libsolid/README.md#running-the-tests).

## Known limitations

- The desktop file of the build tree points at the launcher of the build tree; only the installed
  one names the installed launcher.
- The touch gestures and the sign of the twist are not verified on real touch hardware.
- A second launch passes `XDG_ACTIVATION_TOKEN`, but Qt has no public API to use it on an already
  shown window, so the compositor may not raise the window.
- Without a portal service and without a native dialog from the platform theme, the open dialogs are Qt Widgets' `QFileDialog` (through `Qt.labs.platform`): it shows the name of each filter alone, but it looks like a Qt Widgets dialog rather than a Kirigami one.
- The Wayland and X11 paths that attach the portal's dialog to the window are not covered by automated tests.
- Kirigami prints "Calling closeDialog is deprecated" when Esc closes a dialog, and the About page
  prints an empty line from `libformcardplugin`; neither can be silenced from here.
- Quitting during a load hides the windows, then waits for the load to finish.
- NVIDIA driver: the first frame of a large new model can stall the interface for about a tenth
  of a second.
