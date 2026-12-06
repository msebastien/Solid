# Solid

Solid is a native 3D model viewer powered by libf3d 4.0. It loads and renders meshes in real
time, and lets you orbit around a model with the mouse or touch. It is designed to blend into
GNOME (GTK4 and libadwaita) and KDE (Qt6 and Kirigami).

Status: the `libsolid` core engine, its Python binding, and both application frontends are
implemented. There are no install rules yet: the applications run from the build tree. The next
steps (animations, thumbnailer) are in [ROADMAP.md](ROADMAP.md).

## Features

Both frontends offer the same features:

- Open a model (file dialog, command line, drag and drop) and browse the other models of its
  folder with arrow buttons or the keyboard, like an image viewer.
- Models load in the background: the window stays usable, the previous model stays on screen
  under a spinner.
- Orbit, pan and zoom with the mouse, the wheel or touch; double click resets the view. Standard
  views, orthographic projection, grid, edges and fullscreen.
- PBR rendering, HDRI environments, scene lighting, anti-aliasing and ambient occlusion, set in
  the preferences and applied at once.
- Model information, keyboard shortcuts and About pages.
- Several windows. Preferences and window state are kept between sessions, and are shared by the
  two frontends.
- Translations through one gettext catalog, `translations/po/solid.pot` (no language is shipped
  yet).

## Repository layout

| Path | Contents |
| --- | --- |
| `libsolid/` | Core engine (C++23, on libf3d) and its Python binding. See [libsolid/README.md](libsolid/README.md). |
| `src/gtk/` | GTK4 and libadwaita frontend (Python). See [src/gtk/README.md](src/gtk/README.md). |
| `src/qt/` | Qt6 and Kirigami frontend (Python and QML), with the C++ QML plugin `src/qt/plugin/`. See [src/qt/README.md](src/qt/README.md). |
| `src/common/` | Toolkit-free Python code shared by both frontends: settings files, application state, file filters, load error messages, i18n, icons and the metainfo. |
| `tests/` | C++, Python and window test suites (`cpp/`, `qt/`, `gtk/`, `python/`, `window/`) and test models (`data/`). |
| `translations/` | The shared gettext catalog and the language list. |
| `cmake/` | CMake helper modules and sanitizer suppressions. |
| `docs/` | Doxygen output directories. |

## Requirements

| Requirement | Needed for |
| --- | --- |
| CMake 3.28+, clang++ | Everything (the code is C++23). |
| libf3d 4.0+ | Everything. **Install your distribution's `f3d` package first**: it provides the headers and the CMake config. |
| EGL development files (`EGL/egl.h`) | Building libsolid. |
| uv, Python 3.12+ | The Python binding and the frontends (the project develops on Python 3.14). |
| GTK 4.19.4+, libadwaita 1.8+, PyGObject | The GTK frontend (introspection data only, no `-dev` packages). |
| Qt 6.8+, PySide6, Kirigami, Kirigami Addons, KI18n, KCoreAddons | The Qt frontend. `qqc2-desktop-style` is recommended for the Breeze look. |

The project `.venv` holds the build and test dependencies (`uv sync --no-install-project`). It
has neither PyGObject nor PySide6: they are system packages, and CMake picks the first
interpreter that provides them (see each frontend's README).

## Build

The presets are `debug` (in `build/`), `release`, `asan-ubsan` and `tsan`. A frontend is chosen at
configure time with `SOLID_FRONTEND`, and it is the only one that is configured: the GTK
frontend does not depend on Qt, and the Qt frontend does not depend on GTK.

### Core library only

```sh
cmake --preset debug
cmake --build build -j
ctest --test-dir build --no-tests=error --output-on-failure
```

### GTK4 + libadwaita frontend

```sh
uv sync --no-install-project
cmake --preset debug -DSOLID_BUILD_PYTHON=ON -DSOLID_FRONTEND=gtk \
      -DPython_EXECUTABLE="$PWD/.venv/bin/python"
cmake --build build -j
build/bin/solid [MODEL...]
```

### Qt6 + Kirigami frontend

```sh
uv sync --no-install-project
cmake --preset debug -DSOLID_BUILD_PYTHON=ON -DSOLID_FRONTEND=qt \
      -DPython_EXECUTABLE="$PWD/.venv/bin/python"
cmake --build build -j
build/bin/solid [MODEL...]
```

Use a different build directory for each frontend (`-B build-gtk`, `-B build-qt`) if you want
both at once. Configuration stops with the list of missing packages when the interpreter or the
QML modules of a frontend are not found.

### Options

| Option | Default | Meaning |
| --- | --- | --- |
| `SOLID_FRONTEND` | `none` | `gtk`, `qt` or `none`. |
| `SOLID_BUILD_PYTHON` | `OFF` | Build the `libsolid` Python module. Required to build a frontend application (with `qt` alone, only the QML plugin is built). |
| `SOLID_BUILD_TESTS` | `OFF` (`ON` in the presets except `release`) | Build the test suites. |
| `SOLID_WARNINGS_AS_ERRORS` | `OFF` (`ON` in the presets) | Adds `-Werror`. |
| `SOLID_APP_ID` | `io.github.msebastien.Solid` | Reverse-DNS application ID: desktop file, icon, resources, single-instance socket, and the names of the application directories. |
| `SOLID_GTK_PYTHON`, `SOLID_QT_PYTHON` | auto | Interpreter that provides PyGObject, or PySide6 with the Kirigami modules. |
| `SOLID_F3D_PLUGIN_DIR` | from the f3d package | Directory searched for dynamic f3d plugins. |

All the options are described in [libsolid/README.md](libsolid/README.md#building).

## Running

`build/bin/solid` is a launcher that sets the environment the application needs, in particular
`GLIBC_TUNABLES` (see below). Do not start `python -m solid_gtk` or `python -m solid_qt` by hand.
A second launch of the Qt frontend hands its files to the running instance.

## Tests

```sh
ctest --test-dir build --no-tests=error --output-on-failure             # everything registered
ctest --test-dir build -L window --no-tests=error --output-on-failure   # real windows (needs a graphical session)
```

The labels are `unit`, `viewer`, `gpu`, `qt`, `gtk`, `python` and `window`, and the sanitizer
presets are run with `cmake --preset asan-ubsan` and `cmake --preset tsan`. The window tests need
a graphical session and, for the Qt application, the display to themselves: a skip is not a pass.
What each test checks, and what it does not prove, is in [tests/README.md](tests/README.md).
The full table and the environment are in
[libsolid/README.md](libsolid/README.md#running-the-tests).

Code is checked with `uv run mypy --strict .`, `uv run black --check .`, `uv run flake8`,
`clang-format` and `clang-tidy`; the exact commands are in [AGENTS.md](AGENTS.md).

## Translations

`translations/po/POTFILES.in` lists the files with translatable strings, and
`cmake --build build --target solid-pot` regenerates `translations/po/solid.pot` from the Python,
GtkBuilder and QML sources. A language is added with `translations/po/<lang>.po` and one line in
`translations/po/LINGUAS`; the build compiles it into `build/share/locale`.

## Python and GLIBC_TUNABLES

`import libsolid` needs this environment variable, set **before the Python interpreter starts**:

```sh
GLIBC_TUNABLES=glibc.rtld.optional_static_tls=4096 python3 -c "import libsolid"
```

libf3d loads OpenUSD, which needs jemalloc. Without this tunable, the import fails with
`cannot allocate memory in static TLS block`. Setting it from Python is too late. Do not use
`LD_PRELOAD` for this: it would replace the allocator of the whole process. The launcher and the
tests set it for you. The details are in
[libsolid/README.md](libsolid/README.md#python-import-and-glibc_tunables).

## Contributing

[AGENTS.md](AGENTS.md) holds the rules for the code, the workflow and the AI tools.
[TODO.md](TODO.md) lists ideas and known limitations, and [ROADMAP.md](ROADMAP.md) the order of the
next steps.

## License

MIT. See [LICENSE](LICENSE).
