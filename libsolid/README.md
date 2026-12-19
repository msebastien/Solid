# libsolid: C++ 3D visualization engine powered by F3D library

libsolid is the core engine of Solid. It wraps libf3d 4.0 behind a small C++23 API, so that the
GTK4 and Qt6 frontends share one implementation of model loading, camera control, rendering
settings and navigation. The core does not depend on Qt or GTK. Python bindings (`libsolid`,
nanobind) are built from the same library. Its purpose is to integrate libf3d with these two
frontends: other programs can link against it (see [Installing](#installing-libsolid)), but its API
and ABI carry no stability promise yet.

## Contents

- [Architecture](#architecture)
- [Building](#building)
- [Installing](#installing-libsolid)
- [Running the tests](#running-the-tests)
- [Python import and GLIBC_TUNABLES](#python-import-and-glibc_tunables)
- [Integration notes](#integration-notes)
- [GTK recipe](#gtk-recipe)
- [Qt recipe](#qt-recipe)
- [Known limitations](#known-limitations)

## Architecture

The public headers live in `libsolid/include/solid/` and the sources in `libsolid/src/`. The
public API lives in the `solid` namespace. The private headers (`engine_core.hpp`,
`f3d_boundary.hpp`, `f3d_lock.hpp`, `render_thread.hpp`, `shared_gl_context.hpp`, `frame_ring.hpp`
and a few others) live in `libsolid/src/internal/`,
in the `solid::internal` namespace: they expose f3d types and are not installed. Only the types marked
`SOLID_EXPORT` are visible: the library is a shared object (`libsolid.so`, SONAME
`libsolid.so.<SOLID_SOVERSION>`, today 0) that the Python module and the Qt plugin load together, so
both share one copy of its state.

| Component | Header | Role |
| --- | --- | --- |
| `Runtime` | `runtime.hpp` | Process-wide, initialized once: loads f3d plugins, sets the log level, lists supported formats and library versions. |
| `Engine` | `engine.hpp` | Synchronous engine: `open`, `resize`, `render`, `snapshot`, `restore`. Owns a `CameraController` and a `RenderSettings`. Confined to the thread of its OpenGL context. |
| `CameraController` | `camera_controller.hpp`, `camera_math.hpp` | Turntable camera (orbit, pan, dolly, standard views). Sets position, focal point and view-up itself: it never calls f3d `azimuth` or `elevation`, which drift and flip. |
| `RenderSettings` | `render_settings.hpp` | Typed settings and a generic option bridge (`get`, `set`, `describe`, `names`), plus libsolid lights with stable `LightId`s. |
| `ModelNavigator` | `model_navigator.hpp` | Browses the supported files of a directory (natural sort, wrap-around). Filesystem only. |
| `Viewer` | `viewer.hpp` | Thread-safe facade used by the GUIs: runs the engine on its own render thread; queued requests, events, notifier, frames to present. |
| `SceneModel` | `scene_model.hpp` | Toolkit-independent description of a scene (model, options, camera, lights). Used to restore the scene after the GL context is lost. |

Errors derive from `solid::Error` (`ContextError`, `OptionError`). A model load failure is returned
as `Result<ModelInfo>`, a `std::expected` carrying a `LoadError{kind, message}`. Its kinds are
`NotFound`, `UnsupportedFormat` and `UnsupportedContent` (the scene is untouched), `ReaderFailed`
(the previous model is reloaded) and `ModelCleared` (the reload failed too).

### Thread model

Each attached `Viewer` runs its engine on a render thread of its own, so a model load blocks no
toolkit thread: the last frame stays on screen until the new one is ready.

| Caller | Functions | Constraint |
| --- | --- | --- |
| Any thread | `Viewer::request*`, gestures, option and light requests, `drainEvents`, `needsRedraw`, `hasGraphics`, `releaseRequested`, `isLoading`, `graphicsError`, `navigatorState`, `sceneModel`, `requestSnapshot`, `waitUntilIdle` | Mutex-protected. Open and navigation requests are coalesced: only the latest target loads. Only `waitUntilIdle`, and waiting for the future of `requestSnapshot` (as Python `snapshot()` does), wait for the render thread. |
| Toolkit GL thread, context current | `attachGraphics`, `presentFrame`, `releaseGraphics` | Required. None waits for the render thread. |
| Any thread | `attachEngine` | Headless engine, or a factory run on the render thread (offscreen engines). |
| Any thread (notifier) | `setNotifier` callback | Called when events are pending, a new frame is ready or a release is complete. It must only schedule work on the GUI thread, and must not call `waitUntilIdle` or wait for a snapshot. |

**Graphics.** `attachGraphics` creates an OpenGL context shared with the current one and returns. The
render thread draws into one of three textures and publishes it; `presentFrame` copies the newest
one into the bound draw framebuffer (which must not be multisampled), scaled to the last requested
size, and returns false while there is none. While a published frame has not been presented, no
further frame is drawn for input or resizes (the requests are still applied). `releaseGraphics`
frees the toolkit side objects, asks the thread to save the scene and destroy its engine, and
returns: `releaseRequested` is true at once, `hasGraphics` turns false when it is done. A new
attach meanwhile waits for the old thread on the new one. If the engine cannot be created, a
`GraphicsFailed` event arrives, `graphicsError` keeps the message and later attaches are refused.

**Loading state.** A `LoadStarted{path}` event is published, and the notifier called, before every
load: a request, a navigation, or the restore of the model after a new attach. `isLoading`
(`is_loading` in Python) is what a spinner shows: true from an accepted open or navigation (as soon
as the call returns, also while detached) until the outcome of the last pending load, with no gap
between consecutive loads. `releaseGraphics` makes it false, even though a load already running
finishes and queued requests are kept, until the next request or attach. It is false too after
`GraphicsFailed`, after `attachGraphics` threw for the lack of a context, and after
`joinRenderThreads`. The notifier does not report the changes made by your own `release` and
`attach` calls: read it again after them.

**Teardown.** The `Viewer` destructor never waits: it drops the queued requests and leaves the
thread to finish the load in progress. `Runtime::joinRenderThreads()` stops and joins every render
thread and refuses new ones. Call it before the toolkit application or its display is destroyed,
and before the process exits (the Python package also registers it with `atexit`). The `Viewer`
destructor must not run concurrently with other calls. `Engine` itself is not thread-safe.
After a join, `hasGraphics` is false although no release was asked for, and the toolkit side
objects still exist: call `releaseGraphics` with the context current without testing
`hasGraphics` first.

**Several viewers.** f3d shares state between all the engines of a process: the current Dear ImGui
context is a plain global of libf3d, which the creation and the destruction of an engine and its
frames create, bind or destroy. Two engines on two threads therefore abort in `ImGui::NewFrame`
(assertions of Dear ImGui) or corrupt each other. libsolid serializes the f3d work of all engines
with one process-wide recursive lock (`src/internal/f3d_lock.hpp`), taken by the calls that can
reach that state: creation, `resize`, `render`, snapshots, option and camera changes, model loading
and the destruction of the engine. A few reads of one engine's own state (camera coordinate
conversions, option queries) run without it; they are not known to touch anything shared between
engines.

- A frame is atomic with respect to the other engines. The lock is held for one f3d call, never
  across a toolkit call, a notifier call or a Viewer mutex, so it cannot take part in a deadlock.
- Only render threads (and users of `Engine`) take it: `presentFrame`, requests and queries do not,
  so a toolkit is never blocked behind a load or another window's frame.
- Cost: with several busy engines the f3d work does not run in parallel, and a long model load in
  one window delays the new frames of the other windows for its duration. They keep showing their
  last frame.
- Not covered: f3d overlay widgets (`ui.*` options, which libsolid does not enable) use one Dear ImGui
  context for the whole process; f3d offers no way to give each engine its own.

## Building

### Requirements

| Requirement | Notes |
| --- | --- |
| CMake 3.28+ | `cmake_minimum_required(VERSION 3.28)`. |
| clang++ | The presets set `CMAKE_CXX_COMPILER=clang++`. Code is C++23. |
| libf3d 4.0+ | **Install your distribution's `f3d` package first.** It provides the headers and the CMake config (`find_package(f3d 4.0 COMPONENTS library)`). Without it, configuration stops with `libf3d >= 4.0 was not found`. Verified with f3d 4.0.1. |
| EGL development files (`EGL/egl.h`, `EGL/eglext.h`) | **Required to build libsolid** (the context probe includes `<EGL/egl.h>`); libEGL itself is only loaded at run time. Configuration stops with a clear error if the headers are missing. |
| Qt 6.8+, KWindowSystem 6.28+ | Only for `SOLID_FRONTEND=qt` (Qt: Core, Gui, Qml, Quick, OpenGL, DBus; KWindowSystem for the portal's parent window). |
| PySide6, Kirigami, Kirigami Addons, KI18n, KCoreAddons | Only for the Qt application (`SOLID_FRONTEND=qt` with the Python binding; see [src/qt/README.md](../src/qt/README.md)). `qqc2-desktop-style` is recommended for the Breeze look. |
| GTK 4.19.4+, libadwaita 1.8+, PyGObject | Only for `SOLID_FRONTEND=gtk` (introspection data; see [src/gtk/README.md](../src/gtk/README.md)). |
| uv, Python 3.12+ | Only for the Python binding and its tests. The project develops on Python 3.14. |

### Presets

All presets use clang++ and `SOLID_WARNINGS_AS_ERRORS=ON`. All but `release` set
`SOLID_BUILD_TESTS=ON`; `release` sets it `OFF`.

| Preset | Build dir | Build type | Sanitizers |
| --- | --- | --- | --- |
| `debug` | `build/` | Debug | none |
| `release` | `build-release/` | Release | none |
| `asan-ubsan` | `build-san/` | Debug | `-fsanitize=address,undefined` |
| `tsan` | `build-tsan/` | Debug | `-fsanitize=thread` |

### Options

| Option | Default | Meaning |
| --- | --- | --- |
| `SOLID_BUILD_PYTHON` | `OFF` | Build the `libsolid._core` nanobind module and stage the package in `<build>/python/`. |
| `SOLID_BUILD_TESTS` | `OFF` | Build the test suites. |
| `SOLID_FRONTEND` | `none` | `gtk`, `qt` or `none`. `qt` builds the QML plugin in `src/qt/plugin/`. |
| `SOLID_WARNINGS_AS_ERRORS` | `OFF` | Adds `-Werror` to the project warnings. |
| `SOLID_SWITCHING_TESTS` | `OFF` | Registers the optional responsiveness tests of model switching (see [tests/README.md](../tests/README.md)). |
| `SOLID_F3D_PLUGIN_DIR` | from the f3d package | Directory searched for dynamic f3d plugins. |
| `Python_EXECUTABLE` | `SOLID_INSTALL_PYTHON` | Interpreter that builds the Python binding. For development, set it to `<project>/.venv/bin/python`: the flag is needed even with the environment activated. A tree built with a virtual environment cannot be installed. |
| `SOLID_INSTALL_PYTHON` | `/usr/bin/python3` | Interpreter that runs an installed Solid, with numpy and pydantic installed system-wide. It is not looked up on `PATH`. |
| `SOLID_INSTALL_PYTHONDIR` | its platlib | With `SOLID_FRONTEND=none`, directory of the installed `libsolid` Python package, relative to the prefix. |
| `SOLID_INSTALL_USER_SCOPE` | `ON` | Without root, `/usr/local` (the default prefix, or `--prefix /usr/local`) becomes `~/.local`. `OFF` keeps `/usr/local`. |

At run time, the `SOLID_PLUGIN_PATH` environment variable adds plugin directories (colon-separated).

### Commands

C++ library and tests:

```sh
cmake --preset debug
cmake --build build -j
```

Python binding (dependencies first, then configure with the project interpreter):

```sh
uv sync --no-install-project
cmake --preset debug -DSOLID_BUILD_PYTHON=ON -DPython_EXECUTABLE="$PWD/.venv/bin/python"
cmake --build build -j
```

Qt plugin, for the Qt frontend and the Qt window test:

```sh
cmake --preset debug -DSOLID_BUILD_PYTHON=ON -DSOLID_FRONTEND=qt \
      -DPython_EXECUTABLE="$PWD/.venv/bin/python"
cmake --build build -j
```

## Installing libsolid

`cmake --install` installs libsolid in three components, and the Python package in a fourth:

| Component | Contents |
| --- | --- |
| `Runtime` | `libsolid.so.0.0.1.0` (`<SOVERSION>.<project version>`) and its SONAME link `libsolid.so.0`. An install made before the SOVERSION was in the file name left `libsolid.so.0.1.0` next to it: remove it by hand, or `ldconfig` may prefer it. |
| `Development` | The headers in `include/solid/`, the link name `libsolid.so`, the CMake package (`lib/cmake/Solid/`) and `lib/pkgconfig/solid.pc`. Only for a program that embeds libsolid. |
| `Python` | The `libsolid` Python package (`_core.abi3.so` and the Python sources). |

The frontends do not need the `Development` component: they use the library through the Python
binding and the Qt plugin, and the Arch packages do not ship it. Install the library alone with
`cmake --install build-install --component Runtime`. The scopes,
the prefixes and the Python interpreter of an install are described in the root
[README](../README.md#install). The Python package needs the same `GLIBC_TUNABLES` as the build
tree (see [Python import and GLIBC_TUNABLES](#python-import-and-glibc_tunables)).

```sh
cmake -B build-install -DCMAKE_BUILD_TYPE=Release -DSOLID_BUILD_PYTHON=ON
cmake --build build-install -j
cmake --install build-install      # ~/.local without root, /usr/local with sudo
```

### CMake

```cmake
find_package(Solid 0.1 CONFIG REQUIRED)
target_link_libraries(my_app PRIVATE Solid::solid)
```

The package is compatible within its minor version (`SameMinorVersion`). After a local install,
set `CMAKE_PREFIX_PATH=$HOME/.local`. `Solid::solid` requires C++23.

### pkg-config

```sh
PKG_CONFIG_PATH="$HOME/.local/lib/pkgconfig" \
    c++ -std=c++23 main.cpp $(pkg-config --cflags --libs solid) -o my_app
```

The `.pc` file does not add `-std=c++23`: the consumer passes it. The library needs libf3d 4.0 at
run time, from the system.

### Run path

The dynamic linker does not search `~/.local/lib`. A CMake program records the library directory
in its run path, so it finds `libsolid.so.<SOVERSION>` where it was installed. A pkg-config program records
nothing: add `-Wl,-rpath,$HOME/.local/lib` to its link line, or set
`LD_LIBRARY_PATH=$HOME/.local/lib` when running it.

## Running the tests

Tests are registered with ctest labels:

| Label | Suite | Needs |
| --- | --- | --- |
| `unit` | `solid_unit_tests` (camera math, navigator, settings, runtime, engine open, locale) | Nothing graphical. |
| `viewer` | `solid_viewer_tests` (viewer requests, events, two-thread test) | Headless engines only. This is the suite run under TSan. |
| `gpu` | `solid_gpu_tests` (offscreen engine; external context; engines on several threads) | EGL. |
| `qt` | `solid_qt_tests` (conversions, `SolidView` headless, `FileChooserPortal` against a mock portal on a private `dbus-daemon`) | `SOLID_FRONTEND=qt`, offscreen Qt platform. |
| `python` | pytest suites in `tests/python/` | `SOLID_BUILD_PYTHON=ON`, `Python_EXECUTABLE` in a virtual environment with numpy and pytest. Not registered under sanitizers. |
| `window` | GTK4 and Qt Quick window tests in `tests/window/` | A graphical session (see below). |
| `gtk` | Static checks of the GTK frontend's data files (`tests/gtk/`) | `SOLID_FRONTEND=gtk`. |
| `i18n` | `pot.uptodate` (the committed `translations/solid.pot` follows the sources) and `translations.status` (`translations/STATUS.md` follows the `.po` files), in `tests/i18n/` | `SOLID_FRONTEND=gtk` or `qt`, and `xgettext`, `msgcat`, `msgmerge` and `msgfmt`. |

```sh
ctest --test-dir build --no-tests=error --output-on-failure            # everything registered
ctest --test-dir build -L unit --no-tests=error --output-on-failure
ctest --test-dir build -L viewer --no-tests=error --output-on-failure
ctest --test-dir build -L gpu --no-tests=error --output-on-failure
ctest --test-dir build -L qt --no-tests=error --output-on-failure
ctest --test-dir build -L window --no-tests=error --output-on-failure
```

Sanitizers:

```sh
cmake --preset asan-ubsan && cmake --build build-san -j
ctest --test-dir build-san --no-tests=error --output-on-failure

cmake --preset tsan && cmake --build build-tsan -j
ctest --test-dir build-tsan -R viewer --no-tests=error
```

### Window tests

- They open real windows: run them in a Wayland or X11 session. Each app runs in its own
  subprocess, with a timeout.
- GTK cells need PyGObject (GTK 4). Qt cells need PySide6 and `SOLID_FRONTEND=qt`. Without the
  plugin, the Qt cells report `SKIPPED` with the reason.
- No test runs the system interpreter. pytest runs in the virtual environment of the build, and
  the apps in `<build>/test-venv`, which CMake creates at configure time from `SOLID_INSTALL_PYTHON`
  (`python -m venv --system-site-packages --without-pip`: nothing is downloaded or installed, and
  the system PyGObject, PySide6, numpy and pydantic are visible). The apps run with
  `PYTHONNOUSERSITE=1`, so `~/.local` is not. CMake passes the interpreter as
  `SOLID_WINDOW_PYTHON`; the tests reject any other one. When that environment cannot be created or
  cannot import a toolkit, CMake warns and does not register the cells of that toolkit.
- Not registered under sanitizer presets.
- **A skip is not a pass.** ctest still exits with 0 when tests are skipped. Check that the summary
  lists no skipped window test before you accept a `window` run.

| ctest name | Toolkit | Environment | Scale |
| --- | --- | --- | --- |
| `window.gtk.wayland` | GTK | `GDK_BACKEND=wayland` | 1 |
| `window.gtk.x11` | GTK | `GDK_BACKEND=x11` | 1 |
| `window.gtk.x11-scale2` | GTK | `GDK_BACKEND=x11`, `GDK_SCALE=2` | 2 |
| `window.gtk_app.wayland`, `.x11`, `.x11-scale2` | GTK | The real GTK frontend (`SOLID_FRONTEND=gtk`), same environments | 1, 1, 2 |
| `window.gtk_app_renderer.*`, `window.gtk_app_user_disable.*`, `window.gtk_app_no_gl.*`, `window.gtk_app_prime.*` | GTK | The real GTK frontend with `GSK_RENDERER`, `GDK_DISABLE` or PRIME offload set (see [tests/README.md](../tests/README.md)) | 1 |
| `window.gtk_app_switching.*`, `window.qt_app_switching.*` (optional: `SOLID_SWITCHING_TESTS`) | GTK, Qt | Responsiveness of the real frontends while browsing very large OBJ and glTF models (see [tests/README.md](../tests/README.md)) | 1 |
| `window.qt.wayland` | Qt | `QT_QPA_PLATFORM=wayland` | 1 |
| `window.qt.xcb` | Qt | `QT_QPA_PLATFORM=xcb` | 1 |
| `window.qt.wayland-scale2` | Qt | `QT_QPA_PLATFORM=wayland`, `QT_SCALE_FACTOR=2` | 2 |
| `window.qt.xcb-scale2` | Qt | `QT_QPA_PLATFORM=xcb`, `QT_SCALE_FACTOR=2` | 2 |

The `window.pixel_checks` test runs anywhere (synthetic images).

## Python import and GLIBC_TUNABLES

Importing `libsolid` requires this environment variable, set **before the interpreter starts**:

```sh
GLIBC_TUNABLES=glibc.rtld.optional_static_tls=4096 python3 -c "import libsolid; print(libsolid.__version__)"
```

Why: libf3d loads OpenUSD (`libusd_ms.so`), which needs jemalloc (`libjemalloc.so.2`). jemalloc needs
more static TLS than glibc reserves by default. Without the tunable, the import fails with
`cannot allocate memory in static TLS block`. `libsolid` re-raises that error with this explanation.

- Setting `os.environ` from Python is too late: glibc reads the tunable at startup.
- `LD_PRELOAD` of jemalloc is rejected: it would replace the allocator of the whole process.
- ctest sets the variable for the Python and window tests. The C++ test environment does not set it.
- The frontends have a launcher that sets it, in the build tree (`build/bin/solid`) and after an
  install (`<prefix>/bin/solid`); see [src/gtk/README.md](../src/gtk/README.md) and
  [src/qt/README.md](../src/qt/README.md). Any other application that imports the installed
  `libsolid` package must set the variable itself.

## Integration notes

Facts verified with f3d 4.0.1, VTK 9.7.2 and Mesa 26.2, by the embedding experiments and the window tests.

### Context and graphics

- **Shared context.** The render thread of a `Viewer` makes an external engine on a context of its
  own, shared with the toolkit's. External engines have no interactor, so libsolid implements the
  camera input (`CameraController`).
- **Desktop OpenGL 3.2 core only.** GLES is not supported. GTK: `set_required_version(3, 2)`,
  `allowed-apis` set to GL, depth buffer enabled, and `GDK_DISABLE=gles-api` in the environment
  before `Gtk` is imported (see the GTK recipe). Qt: `SolidGraphics.configure()` (see the Qt
  recipe).
- **Backend per toolkit.** `GlBackend.AUTO` probes EGL first, then GLX, by looking for the current
  context of each library (`dlopen` with `RTLD_NOLOAD`).

| Toolkit | Wayland | X11 |
| --- | --- | --- |
| GTK 4 `GtkGLArea` | EGL | EGL |
| Qt 6 `QQuickFramebufferObject` | EGL | GLX (`xcb`) |

- **Render target.** f3d renders into a framebuffer of libsolid, never into framebuffer 0 and
  never into one of the toolkit. `presentFrame` only blits into the bound draw framebuffer.
- **Toolkit state.** `presentFrame` restores the read framebuffer binding, the scissor test and
  `GL_FRAMEBUFFER_SRGB`. The Qt plugin still calls `QQuickOpenGLUtils::resetOpenGLState()`.
- **Context loss.** Attaching again restores the scene: the new render thread replays the
  `SceneModel` (model, options, camera, lights) into its engine.
- **X11 connections.** The shared GLX context uses an X connection of its own, pooled and never
  closed (closing one crashes radeonsi).

### Coordinates and images

- **Input.** Gestures use device pixels, origin at the top left. The GUI converts logical pixels
  to device pixels (Qt: the item multiplies by the window's device pixel ratio).
- **Display origin.** f3d's window display origin is bottom-left. libsolid converts from the top-left
  GUI origin, and the pan works in perspective and orthographic projection.
- **Snapshots.** f3d's `renderToImage` returns rows bottom-up. `Engine::snapshot()` returns top-down
  RGBA. `resize` and `requestResize` take device pixels: on GTK, the `resize` signal reports them
  with the scale factor included.
- **Qt FBO.** The Qt framebuffer is bottom-up in OpenGL: `SolidView` sets `mirrorVertically` (true
  by default in its constructor).
- **Alpha.** f3d clears the background with alpha 0 (the colors are right). A `GtkGLArea` ignores
  alpha (no `has-alpha`), but Qt Quick composites the FBO texture as premultiplied alpha, so
  libsolid writes alpha 1 over every frame it publishes. `Engine::snapshot()` and
  `Viewer::requestSnapshot()` are not affected.

### Options, locale and lights

- **Locale.** Under a comma-decimal `LC_NUMERIC` (for example `fr_BE.UTF-8`), f3d refuses numbers
  parsed from strings (`options::setAsString("render.light.intensity", "1.5")` throws
  `parsing_exception`). libsolid runs the f3d calls that load, render, parse or format values under a
  thread-local `C` numeric locale (`uselocale`), so the application's locale is left alone. Frontends
  need no locale handling of their own. `RenderSettings::setString` parses independently of the locale.
- **Presets.** libsolid turns on tone mapping and sets FXAA as the antialiasing mode. It only sets
  the options that differ from the f3d defaults.
- **Lights.** A fresh engine reports 5 lights (the VTK default light kit). libsolid lights get
  stable `LightId`s (never 0, never a scene index). Their intensity is scaled by
  `render.light.intensity`.

### Headless and plugins

- **Headless.** `Engine::createHeadless()` has no window and no camera. `camera()`, `render()`,
  `snapshot()` and `saveSnapshot()` throw `Error`. Options, format checks, metadata and
  `scene::add` work. `createOffscreen(w, h)` gives an EGL engine with a camera, for tests and thumbnails.
- **Plugins.** In this build, all f3d plugins are static (native, assimp, usd, occt, alembic, draco,
  hdf, vdb). `Runtime::initialize` calls `autoloadPlugins()`, then looks for dynamic plugins in the
  compiled `SOLID_F3D_PLUGIN_DIR`, in `RuntimeConfig::pluginDirectories` and in `SOLID_PLUGIN_PATH`.
  Missing directories are skipped. Each plugin has its own `try`. Failures are logged and listed in
  `Runtime::failedPlugins()`.

### Loading

- **Unsupported files** (`NotFound`, `UnsupportedFormat`, `UnsupportedContent`) are rejected before
  f3d is called. The scene is untouched.
- **Reader failures.** f3d's `scene::add` clears the scene when it fails. `open` reloads the previous
  model and reports `ReaderFailed`. If that also fails, it reports `ModelCleared`.
- **Not blocking.** A `Viewer` loads on its render thread. A load cannot be interrupted: a
  release, a destruction or `joinRenderThreads` takes effect once it ends. `Engine::open` itself
  is synchronous.

### Teardown

- Release graphics with the toolkit context current: `Viewer::releaseGraphics()`, or
  `Viewer::close()` in Python (release and drop the notifier; idempotent). Neither waits.
  Without the context, a few toolkit side objects are leaked, with a warning.
- Before the toolkit application or its display goes: `Runtime::joinRenderThreads()`
  (`libsolid.Runtime.join_render_threads()`).
- An external `Engine` used directly and destroyed while its context is not current is
  **deliberately leaked**, with a warning on stderr: `libsolid: warning: engine destroyed without
  its OpenGL context current; leaking it (release graphics on the GL thread first)`. Releasing GL resources without their context is
  undefined behavior.

### Display

- **HiDPI** is verified only with a simulated scale of 2 (`GDK_SCALE=2` on X11, `QT_SCALE_FACTOR=2`).
  Real HiDPI hardware was not tested.

## GTK recipe

Based on `tests/window/gtk_window.py` and `gtk_window.ui`, which the window tests run. The GTK
frontend in `src/gtk/` links to this section.

The GL area owns the lifetime of graphics: attach in `realize`, present in `render`, release in
`unrealize`, always with the context current. libsolid draws on its own thread; the notifier asks
for a repaint when a frame is ready.

Set `GDK_DISABLE=gles-api` before `Gtk` is imported. Otherwise GTK's display context is OpenGL ES,
and on NVIDIA the desktop OpenGL area gets no context. GTK 4.16 and later read this variable. GTK
4.14 does not: it takes `GDK_DEBUG=gl-disable-gles` instead.

```python
from __future__ import annotations

import os

# Before the import of Gtk, which initializes GTK.
os.environ["GDK_DISABLE"] = "gles-api"

import libsolid
from gi.repository import Gdk, GLib, Gtk


class SolidGLArea(Gtk.GLArea):
    __gtype_name__ = "SolidGLArea"

    def __init__(self, viewer: libsolid.Viewer) -> None:
        super().__init__()
        self.viewer = viewer
        self.set_allowed_apis(Gdk.GLAPI.GL)      # desktop GL only
        self.set_required_version(3, 2)
        self.set_has_depth_buffer(True)
        self.set_hexpand(True)
        self.set_vexpand(True)
        self.connect("realize", self._on_realize)
        self.connect("resize", self._on_resize)
        self.connect("render", self._on_render)
        self.connect("unrealize", self._on_unrealize)

    def _on_realize(self, area: Gtk.GLArea) -> None:
        area.make_current()
        if area.get_error() is not None:
            raise RuntimeError("GL context error")
        self.viewer.attach_graphics(libsolid.GlBackend.AUTO)

    def _on_resize(self, area: Gtk.GLArea, width: int, height: int) -> None:
        # Device pixels, scale factor included.
        self.viewer.request_resize(width, height)

    def _on_render(self, area: Gtk.GLArea, context: Gdk.GLContext) -> bool:
        if not self.viewer.present_frame():
            # No frame yet: leave nothing undefined on screen.
            ...  # clear the area with the background color of the page
        if self.viewer.needs_redraw:
            area.queue_render()
        return True

    def _on_unrealize(self, area: Gtk.GLArea) -> None:
        # GTK destroys the GL context after this handler: make it current first.
        area.make_current()
        self.viewer.release_graphics()  # does not wait; harmless when nothing is attached
```

Notifier and events. The notifier runs on any thread (mostly the render thread of libsolid), so it
only schedules the drain on the GUI thread:

```python
def _on_notify() -> None:
    GLib.idle_add(_drain_events, viewer)   # thread-safe scheduling; also queue_render if needed

def _drain_events(viewer: libsolid.Viewer) -> bool:
    events = viewer.drain_events()
    spinner.set_visible(viewer.is_loading)  # read after draining, applied before the handlers
    for event in events:
        if isinstance(event, libsolid.LoadStarted):
            ...  # event.path is about to be loaded
        elif isinstance(event, libsolid.ModelLoaded):
            ...  # update the title, the navigator, ...
        elif isinstance(event, libsolid.LoadFailed):
            ...  # show event.error.message
        elif isinstance(event, libsolid.NavigatorChanged):
            ...
        elif isinstance(event, libsolid.OperationFailed):
            ...
        elif isinstance(event, libsolid.GraphicsFailed):
            ...  # show an error page: no later attach is accepted
    if viewer.needs_redraw:
        area.queue_render()
    return GLib.SOURCE_REMOVE

viewer = libsolid.Viewer()
viewer.set_notifier(_on_notify)
viewer.request_open("/path/to/model.glb")   # placeholder path
```

Shutdown. `unrealize` releases the graphics. Then clear the notifier and drop the viewer, so
that no event is scheduled for a dead window. When the application quits, destroy the windows,
flush the display (`Gdk.Display.get_default().flush()`) and call
`libsolid.Runtime.join_render_threads()` before the display goes:

```python
viewer.set_notifier(None)
del viewer
```

Consistent with the window tests, the `Viewer` must not be dropped while a `SolidGLArea` still
refers to it. The application (`src/gtk/solid_gtk/view.py`) does not take the viewer in the
constructor, because a widget built from a `.ui` template cannot receive arguments: it sets
`area.viewer` before the first `realize`.

## Qt recipe

Qt uses the C++ item `SolidView` of the QML module `Solid.Viewer` (`src/qt/plugin/`), not a PySide6
subclass of `QQuickFramebufferObject`. The item owns the `Viewer`, and its renderer attaches,
presents and releases graphics on the render thread of Qt Quick. The item is opaque once it has a
frame (alpha 1 everywhere, see "Alpha" above), so it shows its own background over any page. Call
`libsolid.Runtime.join_render_threads()` after the event loop returns, before the application
object is destroyed.

**Why a C++ item.** A PySide6 `QQuickFramebufferObject` returns a framebuffer object that both
Python and Qt try to free, so every wrapper must be kept alive forever. Qt also tears the renderer
down on the render thread, which needs the GIL: `hide()` or `close()` can deadlock unless the
call is queued. The C++ item has neither problem, and it releases graphics in the renderer
destructor with the context current. A closed window may be destroyed once `releaseRequested` is
true (or `hasGraphics` false); with the basic render loop the release happens only then.

### Setup

1. Build the plugin with `SOLID_FRONTEND=qt` (see [Building](#building)). The QML module is staged
   under `<build>/qml`, which is the value of the CMake cache variable `SOLID_QML_IMPORT_PATH`.
2. **Before any window exists**, select desktop OpenGL. `SolidGraphics.configure()` sets OpenGL,
   a 3.2 core profile, 24-bit depth and 8-bit stencil. It returns `false` (and changes nothing) if a
   window already exists.
3. Add the import path, get the singleton, then load the QML file. Calling `configure()` from
   inside the QML file is too late.

```python
from __future__ import annotations

import os
from pathlib import Path

from PySide6.QtCore import QObject, QUrl
from PySide6.QtGui import QGuiApplication
from PySide6.QtQml import QQmlApplicationEngine

app = QGuiApplication([])
engine = QQmlApplicationEngine()
engine.addImportPath(os.environ["SOLID_QML_IMPORT_PATH"])     # <build>/qml
graphics = engine.singletonInstance("Solid.Viewer", "SolidGraphics")
assert graphics is not None and graphics.configure()
engine.load(QUrl.fromLocalFile(str(Path("main.qml").resolve())))
window = engine.rootObjects()[0]
view = window.findChild(QObject, "view")                      # objectName set in QML
```

### QML

```qml
import QtQuick
import QtQuick.Window
import Solid.Viewer

Window {
    width: 800
    height: 600
    visible: true

    SolidView {
        objectName: "view"
        anchors.fill: parent
        // mirrorVertically is already true in the C++ constructor.
    }
}
```

### Properties, signals and invokables

PySide6 does not expose QML-declared properties as attributes on a `QObject` found in Python:
read them with `view.property(name)`. Use `view.setOption(...)` for options.

```python
view.modelLoaded.connect(lambda info: print(info["path"], info["numberOfCells"]))
view.loadFailed.connect(lambda path, kind, message: print(path, kind, message))
view.operationFailed.connect(print)
view.graphicsFailed.connect(lambda message: print("no graphics:", message))

if not view.open("/path/to/model.glb"):          # placeholder path; False: queueing failed
    print("open was not queued")                 # operationFailed(message) was emitted
view.setOption("render.effect.tone_mapping", False)
print(view.property("hasModel"), view.property("navigatorCount"))
```

Enumerations cross the boundary as `int` (PySide6 cannot pass C++ enum class values to invokables):

| Enum | Values, in order |
| --- | --- |
| `GestureKind` | `0` Orbit, `1` Pan, `2` Dolly |
| `StandardView` | `0` Front, `1` Back, `2` Left, `3` Right, `4` Top, `5` Bottom, `6` Isometric |
| `LoadErrorKind` | `0` NotFound, `1` UnsupportedFormat, `2` UnsupportedContent, `3` ReaderFailed, `4` ModelCleared |
| `LightType` | `0` Headlight, `1` CameraLight, `2` SceneLight |

In QML, use the scoped names (`SolidView.StandardView.Top`).

| Kind | Members |
| --- | --- |
| Read-only properties | `navigatorIndex`, `navigatorCount`, `currentPath`, `hasModel`, `hasGraphics`, `releaseRequested`, `loading` (see "Loading state" above), `graphicsError` (empty unless the graphics could not be attached), `renderOnGuiThread` (diagnostics: must be `false`) |
| Signals | `loadStarted(path)`, `modelLoaded(info)`, `loadFailed(path, kind, message)`, `navigatorChanged(index, count, current)`, `operationFailed(message)`, `graphicsFailed(message)` (once per item; `graphicsError` is already set, and `operationFailed` is not emitted for it) |
| Models | `open(path)` returns `true` if the request was queued (the load result comes later as `modelLoaded` or `loadFailed`) and `false` if queueing threw (`operationFailed` is emitted), `next()` and `previous()` return `false` if there is no other model |
| Camera | `beginGesture(kind, x, y)`, `updateGesture(x, y)`, `endGesture()`, `scroll(steps)`, `pinch(scale, x, y)`, `rotate(degrees)`, `resetView()`, `setStandardView(view)`, `setOrthographic(enabled)` |
| Options and lights | `setOption(name, value)` (`null` unsets), `setOptionString(name, value)`, `addLight(map)`, `updateLight(id, map)`, `removeLight(id)`, `removeAllLights()` |
| Diagnostics | `diagnostics()` returns a map: `frames`, `renderers`, `framebufferWidth`, `framebufferHeight`, `firstContext`, `lastContext` (`egl`, `glx`, `other` or `none`), `releases`, `releasesWithContext`, `releasesOnGuiThread` (must be 0) |

A failure to attach the graphics is a typed event, not an `operationFailed`: `graphicsFailed(message)`
is emitted once and `graphicsError` keeps the message. The failure is latched for the item, so
hiding and showing the window does not retry; show an error page instead of a toast.

Use `renderOnGuiThread` (must stay `false`) and the `releasesOnGuiThread` counter to check that
rendering and release stay off the GUI thread.

## Known limitations

- **HiDPI:** only a simulated scale of 2 was tested. Real HiDPI screens and fractional scales are
  not verified.
- **GTK renderers:** the `GSK_RENDERER` variants only get a short run (open one model, check the
  picture). The `vulkan` and `cairo` cells are skipped where GTK cannot use their renderer.
- **Models with many parts:** with f3d 4.0.1, each load of such a model in the same engine is slower
  than the one before, also in plain f3d (`scene.clear()`, then `scene.add()`). In a headless
  engine, loading 15,876-part glTF files in turn took 4, 15, 48, 115 and 213 s; with 3,969 parts,
  0.7, 1.1, 1.8 and 2.6 s. A new engine for each load does not slow down. Single-part OBJ files of
  60 MB kept the same load time.
- **TSan on Qt:** the `tsan` preset runs only the `viewer` suite. The Qt plugin is not run under TSan.
- **Sanitizers and Python:** the Python and window tests are not registered under ASan or TSan.
- **Plugin install:** `cmake --install` puts the plugin (`libsolid_qt_viewer.so`, `qmldir` and the
  type information) in `<prefix>/lib/<app ID>/qml/Solid/Viewer`, with a run path that finds
  `libsolid.so` (see [Installing libsolid](#installing-libsolid)). The installed Qt application
  adds `<prefix>/lib/<app ID>/qml` to its QML import path. From the build tree, use
  `SOLID_QML_IMPORT_PATH`.
- **Qt window cells:** they are registered only when the build has what they run. The bare view
  cells (`window.qt.*`) need `TARGET solid_qt_viewer` (`SOLID_FRONTEND=qt`); the cells of the real
  application (`window.qt_app.*`) also need `TARGET solid_qt_package` (the Python binding:
  `-DSOLID_BUILD_PYTHON=ON`). A build without them lists no Qt cell at all; a registered cell that
  finds no display or no PySide6 is skipped with the reason. Check the summary.
- **Loads:** a load cannot be interrupted, and the NVIDIA driver may stall the toolkit once, for
  50 to 130 ms, while a large model is uploaded.
- **Tested versions:** f3d 4.0.1, VTK 9.7.2, Mesa 26.2 only.
- **Several windows:** the f3d work of the windows is serialized by a process-wide lock, so they do
  not render in parallel and a long load in one delays the new frames of the others (see Thread
  model).
- **Moving a view:** moving a `SolidView` to another window while both windows render is not
  supported (two render threads would use the graphics at once).
