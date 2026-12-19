# Solid app: GTK4 & libadwaita GUI/Frontend

The GNOME frontend of Solid. It is written in Python (PyGObject) on top of the `libsolid` Python
binding. Layouts are defined in `.ui` files, never in Python source. The GTK frontend and the Qt
frontend must offer the same features.

## Building and running

The frontend is Python only: building it stages the packages, compiles the GResource bundle and
generates the launcher and the desktop files in the build tree. `cmake --install` installs it too
(component `Application`): the packages and their `_config.py` in `<prefix>/share/<app ID>/python`,
`solid.gresource` and `default-settings.json` in `<prefix>/share/<app ID>`, the launcher in
`<prefix>/bin`, the desktop file, the metainfo, the icons and one `solid.mo` per language. The
launcher, `_config.py` and the desktop file are generated when installing, with the absolute paths
of the prefix chosen then.

```sh
uv sync --no-install-project
cmake --preset debug -DSOLID_BUILD_PYTHON=ON -DSOLID_FRONTEND=gtk \
      -DPython_EXECUTABLE="$PWD/.venv/bin/python"
cmake --build build -j
build/bin/solid [MODEL]
```

| Requirement | Notes |
| --- | --- |
| GTK >= 4.19.4, libadwaita >= 1.8 | `AdwShortcutsDialog` needs libadwaita 1.8, which needs GTK 4.19.4. Only the introspection data (`gir`) is needed, not the `-dev` packages. |
| PyGObject, numpy, pydantic | For the interpreter that runs the app. The project `.venv` has no PyGObject (a system package), so CMake uses the first interpreter that has it: `-DSOLID_GTK_PYTHON`, then `Python_EXECUTABLE`, then `/usr/bin/python3`. An install always uses `SOLID_INSTALL_PYTHON` (`/usr/bin/python3` by default). |
| `SOLID_APP_ID` | Reverse-DNS ID, `io.github.msebastien.Solid` by default. It names the resource prefix, the icon, the desktop file, the D-Bus service and the configuration and state directories. |

The launcher `build/bin/solid` sets `GLIBC_TUNABLES=glibc.rtld.optional_static_tls=4096` before the
interpreter starts (see [libsolid/README.md](../../libsolid/README.md#python-import-and-glibc_tunables))
and the `PYTHONPATH` of the build tree. Do not run `python -m solid_gtk` by hand without them.

### Installing

An install uses the system Python only (`SOLID_INSTALL_PYTHON`, `/usr/bin/python3` by default),
and the packages of the table above must be installed for it. The commands and the prefixes are
in the root [README](../../README.md#install):

```sh
cmake -B build-install-gtk -DCMAKE_BUILD_TYPE=Release -DSOLID_BUILD_PYTHON=ON -DSOLID_FRONTEND=gtk
cmake --build build-install-gtk -j
sudo cmake --install build-install-gtk    # /usr/local/bin/solid, and the files below
solid
```

Without root, `cmake --install build-install-gtk` installs under `~/.local` (`~/.local/bin/solid`).
The GTK frontend installs, in component `Application`: the packages `solid_common` and
`solid_gtk` with their `_config.py`, `solid.gresource` and `default-settings.json` under
`share/<app ID>`, the launcher `bin/solid`, the desktop entry, the metainfo, the icons and the
translations. The `libsolid` Python package goes to `lib/<app ID>/python` (component `Python`). The
launcher starts `SOLID_INSTALL_PYTHON` with both Python directories; it does not use a virtual
environment.

## Features

- Open a model: file dialog (Ctrl+O), command line, drag and drop. "Open With" is handled
  (`HANDLES_OPEN`) but needs the installed desktop entry (see [Installing](#installing)). The file filter
  lists the navigable formats of libsolid (raster images are left out). The dialogs are
  `Gtk.FileDialog`: GTK sends them to the FileChooser portal whenever one runs (and always in a
  sandbox), so a KDE desktop shows KDE's own dialog, with the filter names and case-insensitive
  globs (`add_suffix`). `GDK_DEBUG=no-portals` forces GTK's own dialog. The links of the About
  dialog and the dropped files go through their portals the same way: no portal code in Solid.
- Previous and next model of the same folder (arrow buttons over the view, Left/Right, Page
  Up/Down), with the position `3 / 12` in the header bar.
- Mouse: left drag orbits, middle drag or Shift+left pans, right drag or Ctrl+left dollies, wheel
  zooms, double click resets the view. Touch: one finger orbits, pinch zooms, twist turns around
  the vertical axis.
- View menu: standard views, orthographic projection, reset view, grid, edges, fullscreen.
- A spinner over the view while a model loads; the previous model stays on screen.
- Model information popover (path, points, cells, objects, files).
- Preferences, applied at once and kept in `$XDG_CONFIG_HOME/<app ID>/settings.json` (the app
  ID is `SOLID_APP_ID`, `io.github.msebastien.Solid` by default) as
  `libsolid.ViewerSettings`: background color, HDRI file, HDRI background (hidden, visible,
  blurred), HDRI lighting, light intensity, tone mapping, anti-aliasing, ambient occlusion, up axis.
  **Grid and edges are preferences too**: they live in `ViewerSettings`, so the View menu changes
  them for every window, and they are saved. "Edges off" lets the model decide (it does not force
  edges off).
- Window size, maximized state and the last folder are kept in
  `$XDG_STATE_HOME/<app ID>/state.json`.
- The defaults ("Restore Defaults" and the first start) are the file `default-settings.json`
  of the application data (`<build>/share/<app ID>/` in a build tree), generated at build time from
  `ViewerSettings()` and read once at startup. It is application data, not a configuration file:
  a reinstall overwrites any edit. Without it (a source tree, or a missing file) the defaults of
  the code apply. Restore Defaults keeps the grid and the edges. `settings.json` only holds what
  differs from these defaults, and is read over them: a default that a newer version changes
  reaches the users who did not change that preference.
- A damaged or invalid preferences file gives the defaults and a toast. It is replaced at the next
  change. An invalid `default-settings.json` also gives a toast, and the defaults of the code.
- Keyboard shortcuts dialog (Ctrl+?), About dialog with the libsolid, f3d and VTK versions.

libsolid loads and draws on one thread per view, so a long load freezes no window: the GL area only
shows the newest finished frame, and a spinner covers the view until the load ends. libsolid
serializes the f3d calls with a process-wide lock (see
[libsolid/README.md](../../libsolid/README.md)), so a load in one window delays the new frames of
the others, which keep showing their last one.

## Layout of the code

| Path | Role |
| --- | --- |
| `solid_gtk/__main__.py`, `bootstrap.py` | Entry point. `bootstrap.prepare()` binds the translations and registers the GResource **before** any template module is imported. |
| `solid_gtk/opengl.py` | Disables OpenGL ES before GTK is imported (see [Desktop OpenGL](#desktop-opengl)). No GTK, unit-tested. |
| `solid_gtk/application.py` | `Adw.Application`: shared preferences, windows, app actions, saving (debounced). |
| `solid_gtk/window.py` | `SolidWindow`: owns one `Viewer`, actions, event routing, drag and drop. |
| `solid_gtk/view.py` | `SolidGLArea`: the GL lifecycle and the input controllers. |
| `solid_gtk/gestures.py` | Input arithmetic (device pixels, scroll steps, pinch and twist increments). No GTK, unit-tested. |
| `solid_gtk/preferences.py` | `SolidPreferencesDialog`. |
| `data/ui/*.ui` | Every layout: window, preferences, shortcuts. |
| `data/` | Icons, desktop and metainfo templates, launcher template, GResource manifest. |
| `../common/solid_common/` | Toolkit-free code shared with the Qt frontend: preferences files, file filters, load error messages. |

Lifecycle rules (they come from the GL recipe in
[libsolid/README.md](../../libsolid/README.md#gtk-recipe)): graphics are attached in `realize`,
drawn in `render` and released in `unrealize` with the context current; the notifier only schedules
the event drain with `GLib.idle_add`. Two more rules learned here:

- A hidden `GtkStack` page is never realized, so the window switches to the view page **before** it
  requests a model.
- The window closes its viewer with `connect_after("unrealize")`, after the GL area released its
  graphics. `app.quit` destroys the windows first, otherwise `Gio.Application.quit()` would leave
  every engine to be leaked.

## Desktop OpenGL

The entry point sets `GDK_DISABLE=gles-api` before GTK initializes, keeping any value already set.
Every GL context shares with the display's context, which is OpenGL ES by default since GTK 4.14,
and NVIDIA refuses to share it with the desktop OpenGL context of the 3D view. GTK has no API for
this choice and does not guarantee that its environment variables stay stable; the window tests
check the API of the display context.

## Translations

`translations/POTFILES.in` lists the files with translatable strings. `cmake --build build
--target solid-pot` updates `translations/solid.pot`. A language is added with its
`translations/<lang>.po` and one line in `translations/LINGUAS`; the build then compiles it
into `build/share/locale`. French is shipped. Strings of `.ui` files use the `solid`
domain, which `i18n.py` binds in the C library as well as in Python.

## Tests

- `ctest --test-dir build -L gtk`: the desktop file, the metainfo, the resource bundle and the
  translation file list.
- `ctest --test-dir build -R python.test_gestures`, `python.test_gtk_opengl` and
  `python.test_solid_common`: input arithmetic, the OpenGL ES setting and preferences files, no
  display needed.
- `ctest --test-dir build -R window.gtk`: `gtk_window` (the GL recipe) and `gtk_app` (the real
  application, driven through its actions) on Wayland, X11 and X11 at scale 2. They need a graphical
  session, and a skip is not a pass. The app test keeps its preferences in a temporary directory.
  Other `gtk_app_*` cells run the application with other GSK renderers and with a `GDK_DISABLE` set
  by the user, and [tests/README.md](../../tests/README.md) has a manual checklist for other GPUs
  and GTK versions.
  See [Running the tests](../../libsolid/README.md#running-the-tests).

`gtk4-builder-tool` cannot validate the `.ui` files because it does not know the libadwaita types:
the window test builds every template for real.

## Known limitations

- The desktop file of the build tree points at the launcher of the build tree; only the installed
  one names the installed launcher.
- The twist direction and the touch gestures are not verified on real touch hardware.
- Quitting during a load hides the windows, then waits for the load to finish.
  The application keeps its D-Bus name meanwhile, so a launch made during that wait may not
  open its files.
- NVIDIA driver: the first frame of a large new model can stall the interface for about a tenth
  of a second.
