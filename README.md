<p align="center">
  <img src="src/common/data/icons/solid.svg" alt="Solid logo" width="128" height="128">
</p>

<h1 align="center">Solid</h1>

<p align="center">
  <strong>A native 3D model viewer for GNOME and KDE</strong>
</p>

<p align="center">
  <a href="https://github.com/msebastien/Solid/actions/workflows/ci.yml"><img alt="CI status" src="https://github.com/msebastien/Solid/actions/workflows/ci.yml/badge.svg?branch=main"></a>
  <a href="https://github.com/msebastien/Solid/actions/workflows/nightly.yml"><img alt="Nightly build status" src="https://github.com/msebastien/Solid/actions/workflows/nightly.yml/badge.svg?branch=main"></a>
  <a href="https://github.com/msebastien/Solid/blob/main/pyproject.toml"><img alt="Version in development" src="https://img.shields.io/badge/dynamic/toml?url=https%3A%2F%2Fraw.githubusercontent.com%2Fmsebastien%2FSolid%2Fmain%2Fpyproject.toml&amp;query=%24.project.version&amp;prefix=v&amp;label=in%20development&amp;color=orange"></a>
  <a href="https://github.com/msebastien/Solid/releases"><img alt="Latest release" src="https://img.shields.io/github/v/release/msebastien/Solid?include_prereleases&amp;sort=semver&amp;label=latest%20release"></a>
</p>

<p align="center">
  <a href="LICENSE"><img alt="License: MIT" src="https://img.shields.io/github/license/msebastien/Solid"></a>
  <img alt="Platform: Linux" src="https://img.shields.io/badge/platform-Linux-informational?logo=linux&amp;logoColor=white">
  <img alt="C++23" src="https://img.shields.io/badge/C%2B%2B-23-00599C?logo=cplusplus&amp;logoColor=white">
  <img alt="Python 3.12+" src="https://img.shields.io/badge/Python-3.12%2B-3776AB?logo=python&amp;logoColor=white">
  <a href="https://f3d.app"><img alt="Powered by libf3d 4" src="https://img.shields.io/badge/libf3d-4.0%2B-8A2BE2"></a>
  <img alt="GTK4 and libadwaita" src="https://img.shields.io/badge/GTK4-libadwaita-4A86CF?logo=gnome&amp;logoColor=white">
  <img alt="Qt6 and Kirigami" src="https://img.shields.io/badge/Qt6-Kirigami-1D99F3?logo=kde&amp;logoColor=white">
</p>

Solid is a native 3D model viewer powered by libf3d 4.0. It loads and renders meshes in real
time, and lets you orbit around a model with the mouse or touch. It is designed to blend into
GNOME (GTK4 and libadwaita) and KDE (Qt6 and Kirigami).

Status: the `libsolid` core engine, its Python binding, and both application frontends are
implemented, and `cmake --install` installs them (see [Install](#install)). The next steps
(animations, thumbnailer) are in [ROADMAP.md](ROADMAP.md).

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
- Translations through one gettext catalog, `translations/solid.pot`. French is the first
  language shipped.

## Supported model formats

Solid opens what libf3d 4 reads. The list is read from libf3d when Solid starts, so it follows the
plugins of the installed f3d: this is what an f3d with all its plugins gives, which is the case of
the Flatpaks and of Arch Linux's `f3d` package. Extensions are matched without regard to case. Raster
images (PNG, JPEG, BMP, TGA, TIFF, HDR, EXR) are read by f3d too, but they are textures and HDRI
environments here, and are not offered as models.

**3D scenes and meshes**

| Format | Extensions |
| --- | --- |
| glTF 2.0, also Draco-compressed | `.gltf` `.glb` |
| Wavefront OBJ | `.obj` |
| STL | `.stl` |
| Polygon File Format (PLY) | `.ply` |
| Autodesk FBX | `.fbx` |
| COLLADA | `.dae` |
| Autodesk 3D Studio | `.3ds` |
| 3D Manufacturing Format (3MF) | `.3mf` |
| Additive Manufacturing Format (AMF) | `.amf` |
| Object File Format (OFF) | `.off` |
| DirectX | `.x` |
| AutoCAD DXF | `.dxf` |
| VRML | `.wrl` `.vrml` |
| Quake 1 MDL | `.mdl` |
| Universal Scene Description (USD) | `.usd` `.usdc` `.usda` `.usdz` |
| Alembic | `.abc` |
| Draco | `.drc` |
| CityGML | `.gml` |
| Point cloud | `.pts` |
| 3D Gaussian splats | `.splat` `.spz` |

**CAD**

| Format | Extensions |
| --- | --- |
| STEP | `.stp` `.step` `.stpnc` `.p21` `.210` |
| IGES | `.igs` `.iges` |
| Open CASCADE BRep | `.brep` |
| Open CASCADE XBF | `.xbf` |
| FreeCAD | `.fcstd` |

**Scientific and volumetric data**

| Format | Extensions |
| --- | --- |
| VTK legacy | `.vtk` |
| VTK XML (unstructured grid, polygonal data, image data, rectilinear grid, structured grid, multiblock) | `.vtu` `.vtp` `.vti` `.vtr` `.vts` `.vtm` |
| VTKHDF | `.vtkhdf` |
| Exodus II | `.exo` `.ex2` `.e` `.g` |
| NetCDF | `.nc` `.cdf` `.ncdf` |
| DICOM | `.dcm` |
| MetaImage | `.mha` `.mhd` |
| Nrrd | `.nrrd` `.nhdr` |
| OpenVDB | `.vdb` |

A file whose content does not match its extension is refused with a message, and the model on screen
stays. `f3d --list-readers` shows the readers of your installation (with the images).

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
| `packaging/` | Distribution packages. Arch Linux (AUR): [packaging/arch/README.md](packaging/arch/README.md). |
| `docs/` | Doxygen output directories. |

## Requirements

| Requirement | Needed for |
| --- | --- |
| CMake 3.28+, a C++23 compiler | Everything. The presets use clang++. |
| libf3d 4.0+ | Everything. **Install your distribution's `f3d` package first**: it provides the headers and the CMake config. |
| EGL development files (`EGL/egl.h`) | Building libsolid. |
| Python 3.12+ development files, nanobind 3.1+ | The Python binding. Use the distribution's nanobind package (on Arch Linux, `nanobind`), which provides its CMake config. |
| uv | Development only: it creates the project `.venv` (`uv sync --no-install-project`). |
| GTK 4.19.4+, libadwaita 1.8+, PyGObject | The GTK frontend (introspection data only, no `-dev` packages). |
| Qt 6.8+ (with QtDBus), PySide6, Kirigami, Kirigami Addons, KI18n, KCoreAddons, KWindowSystem 6.28+ | The Qt frontend. `qqc2-desktop-style` is recommended for the Breeze look, and `xdg-desktop-portal-kde` for KDE's own file dialog (the dialogs go through the FileChooser portal). |

The project `.venv` has neither PyGObject nor PySide6: they are system packages. Without
`Python_EXECUTABLE`, CMake picks the first interpreter that provides what a frontend needs:
`SOLID_GTK_PYTHON` (or `SOLID_QT_PYTHON`), then `Python_EXECUTABLE`, then `/usr/bin/python3`
(see each frontend's README).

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
both at once. Configuration stops when libf3d, the interpreter of a frontend or its QML modules are
not found, and says which.

### Options

| Option | Default | Meaning |
| --- | --- | --- |
| `SOLID_FRONTEND` | `none` | `gtk`, `qt` or `none`. |
| `SOLID_BUILD_PYTHON` | `OFF` | Build the `libsolid` Python module. Required to build a frontend application (with `qt` alone, only the QML plugin is built). |
| `SOLID_BUILD_TESTS` | `OFF` (`ON` in the presets except `release`) | Build the test suites. Tests are never installed. |
| `SOLID_WARNINGS_AS_ERRORS` | `OFF` (`ON` in the presets) | Adds `-Werror`. |
| `SOLID_APP_ID` | `io.github.msebastien.Solid` | Reverse-DNS application ID: desktop file, icon, resources, single-instance socket, and the names of the application directories. |
| `SOLID_GTK_PYTHON`, `SOLID_QT_PYTHON` | first that passes the probe | Interpreter that provides PyGObject, or PySide6 with the Kirigami modules. The candidates are this variable, then `Python_EXECUTABLE`, then `/usr/bin/python3`. |
| `SOLID_INSTALL_PYTHON` | `/usr/bin/python3` | Interpreter that runs an installed Solid, and builds it when `Python_EXECUTABLE` is not given. It is not looked up on `PATH`. |
| `SOLID_INSTALL_PYTHONDIR` | empty | With `SOLID_FRONTEND=none`: directory of the installed `libsolid` package, relative to the prefix. Empty: the platlib of `SOLID_INSTALL_PYTHON`. |
| `SOLID_INSTALL_USER_SCOPE` | `ON` | Without root, `/usr/local` means no prefix and becomes `~/.local`. `OFF` keeps `/usr/local`. See [Install](#install). |
| `SOLID_F3D_PLUGIN_DIR` | from the f3d package | Directory searched for dynamic f3d plugins. |

All the options are described in [libsolid/README.md](libsolid/README.md#building).

## Running

`build/bin/solid` is a launcher that sets the environment the application needs, in particular
`GLIBC_TUNABLES` (see below). Do not start `python -m solid_gtk` or `python -m solid_qt` by hand.
A second launch of the Qt frontend hands its files to the running instance.

An installed application has the same launcher, `<prefix>/bin/solid` (see [Install](#install)).
The desktop entry starts it by its absolute path. With a local install, add `~/.local/bin` to
`PATH` to run `solid` from a shell.

## Install

`cmake --install` copies the library, the Python packages and the frontend to a prefix, and also
the headers and CMake package of libsolid, which only a program that embeds libsolid needs (the
frontends do not). Without root it installs under `~/.local`, with `sudo` under `/usr/local`.
The applications also run from the build tree without it (see [Build](#build)).

### Arch Linux: packages

On Arch Linux, a package is better than `cmake --install`: pacman tracks the files and removes
them. There are two, built from the latest `main` (there is no release yet): `solid-viewer-gtk-git`
(GNOME) and `solid-viewer-qt-git` (KDE). Install **one**: they conflict with each other, because
they install the same `bin/solid`. Each contains libsolid (its runtime library), so an update
replaces the application and the library together. Only the runtime library is packaged, with no
headers: to build a program against libsolid, install it from source (see [Using libsolid from
another program](#using-libsolid-from-another-program)).

They are **not on the AUR yet**. Build one from `packaging/arch/`:

```sh
cd packaging/arch/solid-viewer-gtk-git && makepkg -s          # or solid-viewer-qt-git
sudo pacman -U solid-viewer-gtk-git-[0-9]*-x86_64.pkg.tar.zst
```

Remove it with `sudo pacman -Rns solid-viewer-gtk-git`. Remove a hand
install first (step 5 below): `/usr/local/bin/solid` comes before `/usr/bin/solid` in `PATH`. See
[packaging/arch/README.md](packaging/arch/README.md) for the details. Other distributions: the
packages for `.deb` and `.rpm` come later (see [ROADMAP.md](ROADMAP.md)); until then, use the install below.

### Flatpak

Two Flatpaks, one per frontend: `io.github.msebastien.Solid` (GTK4 + libadwaita, for GNOME) and
`io.github.msebastien.Solid.Qt` (Qt6 + Kirigami, for KDE). They are separate applications, so both
can be installed, and both appear as "Solid" in a software centre. They are not on Flathub, which
refuses one application built with two toolkits: they come from a Flatpak repository of this
project, signed and served by GitHub Pages, and update with `flatpak update`.

The repository goes online when `v0.1.0` is published; until then, build the Flatpaks yourself
(see [packaging/flatpak/README.md](packaging/flatpak/README.md)). Then, once:

```sh
flatpak remote-add --user --if-not-exists flathub https://dl.flathub.org/repo/flathub.flatpakrepo
flatpak remote-add --user --if-not-exists solid https://msebastien.github.io/Solid/solid.flatpakrepo
flatpak install --user solid io.github.msebastien.Solid       # or io.github.msebastien.Solid.Qt
```

Flathub is only the source of the runtime (GNOME or KDE): a `.flatpakrepo` file cannot name it. A
`.flatpakref` file does, so `flatpak install --user --from
https://msebastien.github.io/Solid/io.github.msebastien.Solid.flatpakref` works without the first
line.

Each release also carries the two `.flatpak` bundles, which install with `flatpak install --user
FILE.flatpak`; `flatpak-SHA256SUMS` lists their checksums.

The applications ask for read access to your files (`--filesystem=host:ro`), so that the arrow keys
move between the models of a folder and a model finds its textures and `.mtl` file: the file
chooser of the sandbox gives one file only, and no portal gives the others. They write nothing
outside their own settings, and have no network access.

### Quick install

Pick **one** frontend, GTK (GNOME) or Qt (KDE). Run the commands from the root of the repository.

**1. Install the dependencies** with your distribution's package manager. They are system
packages: an install never uses a virtual environment or `uv`. On Arch Linux (other distributions
name the packages differently; see [Requirements](#requirements)):

```sh
# Build tools, libf3d, EGL headers, nanobind and the Python packages the binding imports
sudo pacman -S --needed cmake base-devel f3d libglvnd nanobind python-numpy python-pydantic
# GTK frontend
sudo pacman -S --needed python-gobject libadwaita
# Qt frontend (instead of the GTK packages)
sudo pacman -S --needed qt6-base qt6-declarative pyside6 kirigami kirigami-addons ki18n kcoreaddons kwindowsystem qqc2-desktop-style
```

> **Warning: the distributions do not ship new enough versions yet.** Solid needs libf3d 4.0+ and
> nanobind 3.1+. Ubuntu (up to 26.10), Debian and Fedora (up to 45) ship libf3d 3.x and nanobind
> 2.x, so the build stops at configure time on a fresh install of those distributions. See the
> first note below the table for what to do. Arch Linux is the only distribution known to be new
> enough (f3d 4.0 may still be in `extra-testing`).

On **Ubuntu or Debian**, and on **Fedora**, the packages are named as follows (see the notes below
the table for what is not available there yet):

| Needed | Ubuntu / Debian | Fedora |
| --- | --- | --- |
| Build tools | `cmake g++` | `cmake gcc-c++` |
| Python headers | `python3-dev` | `python3-devel` |
| EGL, OpenGL, GLX and X11 headers | `libegl-dev libgl-dev libglx-dev libx11-dev` | `mesa-libEGL-devel libglvnd-devel libX11-devel` |
| libf3d 4.0+ | `f3d` (development files: see the notes) | `f3d f3d-devel` |
| nanobind 3.1+ | `python3-nanobind` | `python3-nanobind` |
| numpy, pydantic | `python3-numpy python3-pydantic` | `python3-numpy python3-pydantic` |
| GTK frontend | `python3-gi gir1.2-gtk-4.0 gir1.2-adw-1` | `python3-gobject gtk4 libadwaita` |
| Qt frontend: Qt development files | `qt6-base-dev qt6-declarative-dev` | `qt6-qtbase-devel qt6-qtdeclarative-devel` |
| Qt frontend: KWindowSystem development files | `libkf6windowsystem-dev` (the exact name was not confirmed) | `kf6-kwindowsystem-devel` (the exact name was not confirmed) |
| Qt frontend: PySide6 | `python3-pyside6.*` (the exact names were not confirmed) | `python3-pyside6` |
| Qt frontend: KDE modules | `qml6-module-org-kde-kirigami qml6-module-org-kde-kirigamiaddons-formcard qml6-module-org-kde-kirigamiaddons-components` and the KI18n and KCoreAddons QML modules | `kf6-kirigami kf6-kirigami-addons kf6-ki18n kf6-kcoreaddons` |

Notes on that table:

- **Versions are the catch.** Solid needs libf3d 4.0+ and nanobind 3.1+. When this was checked,
  the newest packages were nanobind 2.11 and f3d 3.4 on Ubuntu 26.10 (26.04 has the same nanobind),
  nanobind 2.12 and f3d 3.5 on Fedora 45, and nanobind 2.12 and f3d 3.4 on Debian unstable. Those
  are too old, and no distribution but Arch Linux had f3d 4.0 or nanobind 3.1. Check
  `apt policy` or `dnf info` first: newer versions will arrive, Fedora probably first. Until
  then, pick one of these:
  1. **A third-party repository**, if one provides both packages at the required versions: a
     [PPA](https://documentation.ubuntu.com/launchpad/user/reference/packaging/ppas/ppa/) on
     Ubuntu (`sudo add-apt-repository ppa:<owner>/<name>`, then `sudo apt update`) or a COPR on
     Fedora (`sudo dnf copr enable <owner>/<project>`). **None was found when this was written**, so
     the project cannot recommend a particular one. Add only a repository you trust: its packages
     replace system packages and are installed as root.
  2. **Build them from source** into a prefix: `~/.local` for an install of Solid without
     `sudo`, and `/usr/local` (installed as root) for a system-wide one, which refuses a libf3d in
     your home. libf3d 4.0 (see [its installation
     guide](https://github.com/f3d-app/f3d/blob/master/doc/user/INSTALLATION.md)) and nanobind 3.1.
     Point CMake at them with `-DCMAKE_PREFIX_PATH=$HOME/.local` (or `/usr/local`; nanobind: also
     `-Dnanobind_DIR=<its cmake directory>`). Do not put them under the Solid source or build
     directory, and not in a virtual environment: the install refuses those.
- GTK and libadwaita are recent enough on Ubuntu 26.04 (GTK 4.22, libadwaita 1.9) and Fedora 43
  (libadwaita 1.8). Older releases, such as Ubuntu 24.04 (GTK 4.14), do not qualify.
- The package names were found in the distributions' package indexes, but only Arch Linux was
  tried on a machine. The names of the f3d development files on Ubuntu or Debian, the PySide6
  packages on Ubuntu, and the KI18n and KCoreAddons QML modules on Ubuntu were not confirmed. Find
  them with `apt-file search qml6/org/kde/ki18n` or `dnf provides '*/qml/org/kde/ki18n/qmldir'`
  (and `coreaddons` in place of `ki18n`).

**2. Configure and build**, in a build directory of its own and **without** `-DPython_EXECUTABLE`
(the build then uses `/usr/bin/python3` and the system nanobind):

```sh
# GTK
cmake -B build-install-gtk -DCMAKE_BUILD_TYPE=Release -DSOLID_BUILD_PYTHON=ON -DSOLID_FRONTEND=gtk
cmake --build build-install-gtk -j

# Qt
cmake -B build-install-qt -DCMAKE_BUILD_TYPE=Release -DSOLID_BUILD_PYTHON=ON -DSOLID_FRONTEND=qt
cmake --build build-install-qt -j
```

Configuration stops at the first missing build dependency (libf3d, the Python headers, nanobind).
The Python packages that the installed application imports are checked too: a warning at
configure time names what is missing, and `cmake --install` refuses before copying any file.
The tests are not built
(`SOLID_BUILD_TESTS` is `OFF` by default) and are never installed.

**3. Install**, either for your user only (no root, nothing outside `~/.local`) or for every user
(under `/usr/local`):

```sh
# For you only: ~/.local/bin/solid, ~/.local/share/..., ~/.local/lib/...
cmake --install build-install-gtk          # or build-install-qt

# For every user: /usr/local/bin/solid, /usr/local/share/..., /usr/local/lib/...
sudo cmake --install build-install-gtk     # or build-install-qt
```

Use `sudo` only for `/usr/local` (or another directory of root): with a prefix in your home, such as
`--prefix ~/.local`, the install refuses to run as root, which would leave root-owned files there.
The install prints each file it copies and, except with `DESTDIR`, the prefix it chose. It never writes to `~/.config`:
your preferences are only created by the application, when you change them.

**4. Refresh the caches and run.** The install does not run these commands. For a local install:

```sh
update-desktop-database ~/.local/share/applications
gtk-update-icon-cache -f -t ~/.local/share/icons/hicolor
```

`gtk-update-icon-cache` and `update-desktop-database` come with the GTK tools (a package named
`gtk-update-icon-cache` on some distributions) and `desktop-file-utils`; skip a command your system
does not have. After a system-wide
install, run the same two commands on `/usr/local/share` with `sudo`. `ldconfig` is not needed
to run Solid, only for other programs that link `libsolid`. Then start Solid from your application menu (log out and in if the entry does not
show up), or from a terminal:

```sh
solid [MODEL...]        # with a local install, ~/.local/bin must be in PATH
~/.local/bin/solid      # otherwise
```

**5. Remove it** with the list of installed files and the private directories (see [Removing an
install](#removing-an-install) for the system-wide case and what is kept):

```sh
xargs -d '\n' rm -f < build-install-gtk/install_manifest_local.txt
rm -rf ~/.local/lib/io.github.msebastien.Solid ~/.local/share/io.github.msebastien.Solid
update-desktop-database ~/.local/share/applications
gtk-update-icon-cache -f -t ~/.local/share/icons/hicolor
```

**One frontend per prefix.** Both frontends install the same launcher `bin/solid`, desktop entry,
icons, `default-settings.json`, `solid_common` and libsolid. Installing the second over the first
replaces the menu entry and leaves the first one's own files behind. Remove the installed frontend
before installing the other, and keep one build directory per frontend: a build directory has one
list of installed files per scope, which a later install of that directory overwrites. To update
Solid, pull the sources, build again and run the same install command. A reinstall overwrites the
list of installed files, so files that a newer version no longer installs stay behind: remove
the old install first (step 5) if you want a clean tree.

### Build for an install

An install uses the **system Python only**, to build and to run, so the build directory must not
come from the development workflow: the development `build/` tree uses `.venv` and is refused by
`cmake --install`. Without `SOLID_FRONTEND`, only libsolid is built (the C++ library, its headers
and CMake package, and, with `SOLID_BUILD_PYTHON=ON`, the Python binding). Omit
`-DSOLID_BUILD_PYTHON=ON` to build the C++ library alone.

The build needs the system packages of [Requirements](#requirements): libf3d, EGL headers, Python
development files and nanobind 3.1+. CMake finds nanobind in the system prefixes when the chosen
interpreter has none. With `-DSOLID_BUILD_PYTHON=ON`, the build interpreter is
`SOLID_INSTALL_PYTHON` (`/usr/bin/python3` by default); to use another system interpreter, pass
`-DSOLID_INSTALL_PYTHON=<interpreter>` at configure time.

Packages that the installed application imports must be installed for that interpreter, with
its system package manager. They are checked when the tree is configured (configure again after
installing a missing package), and the install stops before copying any file if one is missing,
naming it:

| Installed | Needed for `SOLID_INSTALL_PYTHON` |
| --- | --- |
| Python binding (any frontend) | Python 3.12+, numpy, pydantic |
| GTK frontend | PyGObject with GTK 4.19.4+ and libadwaita 1.8+ (Arch Linux: `python-gobject`, `libadwaita`) |
| Qt frontend | PySide6 with the Kirigami modules: Kirigami, Kirigami Addons, KI18n, KCoreAddons (Arch Linux: `pyside6`, `kirigami`, `kirigami-addons`); `qqc2-desktop-style` is recommended |

A tree configured with a virtual environment cannot be installed: `cmake --install` refuses it
before copying anything. This covers `Python_EXECUTABLE`, `SOLID_GTK_PYTHON`, `SOLID_QT_PYTHON`
and a `nanobind_DIR` inside a virtual environment. Configure the tree again with `--fresh`, without
those variables, or use another build directory.

### Scopes and prefixes

The prefix is decided when `cmake --install` runs, not at configure time:

| Who runs it | Prefix |
| --- | --- |
| root | `/usr/local` |
| anyone else | `~/.local` |
| anyone, with `--prefix P` | `P` |
| anyone, with `DESTDIR` set | the prefix of the configuration (or `--prefix P`) |

- Without root, `/usr/local` means "no prefix given". So `--prefix /usr/local` without root also
  installs under `~/.local`, and the install prints it. To keep `/usr/local` for a normal user
  (for builds that install without `DESTDIR`, such as Flatpak, Nix or conda), configure with
  `-DSOLID_INSTALL_USER_SCOPE=OFF`.
- The directories of the distribution's package manager are refused, unless `DESTDIR` is set. A
  prefix of `/` or `/usr`, and any install directory below `/bin`, `/sbin`, `/lib`, `/lib64`,
  `/etc` or `/usr/{bin,sbin,lib,lib64,share,include}`, stops the install with an error. Nothing is
  copied. A symbolic link is followed (also one that leads nowhere yet, and a `..` after a link),
  so a prefix that is a link to `/usr` is refused too. A `DESTDIR` that is a link to `/` counts as
  unset.
- **Do not use `sudo` for a prefix in your home.** As root, the install refuses to create files in
  a directory that belongs to another user (the prefix, or any install directory, or its closest
  existing parent; a symbolic link is followed). `sudo cmake --install build --prefix ~/.local`
  would leave root-owned files in your home, which you could not change or remove without
  `sudo`. Run it without `sudo`, or use a directory that belongs to root. To install there anyway
  (a container that runs as root, for example), pass the variable on the command line, because
  `sudo` does not keep the variables of its caller:
  `sudo SOLID_INSTALL_ALLOW_USER_OWNED_PREFIX=1 cmake --install build --prefix <directory>`.
  `DESTDIR` is not checked: packaging writes into a staging root. A prefix that holds a `;` or,
  for an application, a `:` is refused.
- **libf3d must be in a directory of root for a system-wide install.** When libf3d is not in a
  system library directory (built by hand, for example), the installed libraries find it, and its
  plugins, through their run path. If a user owns that directory **or any directory above it**
  (libf3d built into `~/.local`, or `sudo`-installed into `~/f3d/lib`), the user could replace the
  library there, or rename the directory and put their own in its place, and it would run as every
  user of Solid; the other users may not be able to read it either. A directory that anyone can
  write to is refused too, unless it is sticky like `/tmp`. So the install as root refuses it
  (nothing is copied), and configuring warns about it. Install libf3d under `/usr/local` as root,
  with nothing of a user above it, and configure again, or install Solid without `sudo`. The same
  variable lifts this refusal.
- `DESTDIR` is for packaging. Configure with the package prefix, install into a staging root:

  ```sh
  cmake -B build-pkg -DCMAKE_INSTALL_PREFIX=/usr -DCMAKE_BUILD_TYPE=Release \
        -DSOLID_BUILD_PYTHON=ON -DSOLID_FRONTEND=gtk
  cmake --build build-pkg -j
  DESTDIR="$PWD/pkgroot" cmake --install build-pkg
  ```

  The libraries go to the libdir of CMake's `GNUInstallDirs` for that prefix (`lib` on Arch
  Linux). `--prefix /usr` given at install time does not change it: set the prefix at configure
  time. A tree that was configured before and already holds `lib64` needs `--fresh` to use `lib`.

### Components

`cmake --install` installs every component. One component alone:
`cmake --install build-install-gtk --component Python`.

| Component | Contents |
| --- | --- |
| `Runtime` | The library `libsolid.so.0.0.1.0` (`<SOVERSION>.<project version>`) and its SONAME link `libsolid.so.0`. The SOVERSION is `SOLID_SOVERSION` in the top-level `CMakeLists.txt`: it changes only when the ABI breaks. An install made before the SOVERSION was in the file name left `libsolid.so.0.1.0` next to it: remove it by hand, or `ldconfig` may prefer it. |
| `Development` | The headers in `include/solid`, the link name `libsolid.so`, the CMake package and `solid.pc`. Only for a program that embeds libsolid: the frontends and the Arch packages do not use them. |
| `Python` | The `libsolid` Python package: `_core.abi3.so` and the Python sources. |
| `Application` | The frontend (absent without `SOLID_FRONTEND`): launcher, desktop file, metainfo, icons, translations, the application packages and their settings. Qt also installs the QML plugin here. |

### Where the files go

`<app ID>` is `SOLID_APP_ID` (`io.github.msebastien.Solid` by default). The prefix is `/usr/local`,
`~/.local` or the one given. In the table, `lib` is the libdir and `include` the include directory.

| Files | Location, under the prefix |
| --- | --- |
| Launcher | `bin/solid` |
| libsolid, SONAME and link names | `lib/libsolid.so*` |
| Headers | `include/solid/` |
| CMake package (`find_package(Solid)`) | `lib/cmake/Solid/` |
| pkg-config file | `lib/pkgconfig/solid.pc` |
| Python package `libsolid` | `lib/<app ID>/python/libsolid/`, or with `SOLID_FRONTEND=none`, the platlib of `SOLID_INSTALL_PYTHON` (`lib/python3.X/site-packages/libsolid/` for a system Python) |
| Application Python packages and `_config.py` | `share/<app ID>/python/` |
| Default settings | `share/<app ID>/default-settings.json` |
| GTK resource bundle | `share/<app ID>/solid.gresource` |
| Qt QML plugin `Solid.Viewer` | `lib/<app ID>/qml/Solid/Viewer/` |
| Qt QML application files | `share/<app ID>/qml/` |
| Desktop entry | `share/applications/<app ID>.desktop` |
| Metainfo | `share/metainfo/<app ID>.metainfo.xml` |
| Icons | `share/icons/hicolor/scalable/apps/<app ID>.svg`, `share/icons/hicolor/symbolic/apps/<app ID>-symbolic.svg` |
| Translations | `share/locale/<lang>/LC_MESSAGES/solid.mo` |

The launcher, `_config.py` and the desktop entry are generated when `cmake --install` runs, with
the absolute paths of the prefix chosen then. The desktop entry starts the installed launcher.

The defaults of the preferences (first start and "Restore Defaults") are
`share/<app ID>/default-settings.json`. It is application data, not a configuration file: a
reinstall overwrites any edit made to it. The user's preferences stay in
`~/.config/<app ID>/settings.json`, which the install never writes. That file only holds the
preferences that the user changed: any other one follows the default, so a default that a newer
version changes reaches every user who left that preference alone. A file saved by an earlier
version holds every preference and keeps them until the next change rewrites it.

After a **local** install, refresh the desktop and icon caches so that the desktop finds the entry
and the icon:

```sh
update-desktop-database ~/.local/share/applications
gtk-update-icon-cache -f -t ~/.local/share/icons/hicolor
```

After a **system-wide** install, run the same commands on `/usr/local/share` with `sudo`, then run
`sudo ldconfig` only if other programs link `libsolid` (Solid itself does not need it). Whether
`/usr/local/lib` is searched depends on the distribution's linker configuration. The install does
not run these commands.

### Using libsolid from another program

libsolid is the engine of Solid's own frontends, which reach it through the Python binding and the
Qt plugin: nothing else is meant to link against it yet. These instructions are for a program that
embeds it anyway. There is no stability promise: the CMake package is compatible within a minor
version only, so rebuild your program with each libsolid.

With CMake, after the install (with `~/.local`, also set `CMAKE_PREFIX_PATH=~/.local`):

```cmake
find_package(Solid 0.1 CONFIG REQUIRED)
target_link_libraries(my_app PRIVATE Solid::solid)
```

`Solid::solid` requires C++23, so the consumer does not set a standard itself.

With pkg-config (`PKG_CONFIG_PATH=~/.local/lib/pkgconfig`), compile with C++23 yourself, because
the `.pc` file does not add `-std=c++23`:

```sh
c++ -std=c++23 main.cpp $(pkg-config --cflags --libs solid) -o my_app
```

The headers need C++23. The library needs libf3d 4.0 at run time, from the system.

The run path decides whether the program finds `libsolid.so.<SOVERSION>` at run time. A CMake program
records the library directory in its run path, so it runs from there. A program built with
pkg-config records nothing: `~/.local/lib` is not in the dynamic linker's search path. Either add
`-Wl,-rpath,$HOME/.local/lib` to the link line, or set `LD_LIBRARY_PATH=$HOME/.local/lib` when you
run it.

### Removing an install

There is no `uninstall` target. Each install writes the list of its files into the build
directory, in `install_manifest_<scope>.txt` (`local`, `system` or `destdir`) and, with
`--component`, `install_manifest_<scope>_<component>.txt`. Do not use CMake's own
`install_manifest.txt` for this: any install overwrites it. Only an install of the whole tree
(`cmake --install <build directory>`) writes them: installing a build subdirectory does not. For a
local install:

```sh
xargs -d '\n' rm -f < build-install-gtk/install_manifest_local.txt
rm -rf ~/.local/lib/io.github.msebastien.Solid ~/.local/share/io.github.msebastien.Solid
```

The list holds the files only, and the Python packages leave `__pycache__` directories behind, so
the private directories are removed recursively. With `SOLID_FRONTEND=none`, also remove the
`libsolid` directory that the install printed (`~/.local/lib/python3.X/site-packages/libsolid`).
Directories left empty by the removal (for example `~/.local/include/solid`) stay: remove them
with `rmdir`. Then refresh the caches as above.

For a system-wide install, use the `system` manifest and the directories under `/usr/local`:

```sh
sudo xargs -d '\n' rm -f < build-install-gtk/install_manifest_system.txt
sudo rm -rf /usr/local/lib/io.github.msebastien.Solid /usr/local/share/io.github.msebastien.Solid
```

The lists are written into the build directory. After `sudo`, the install gives each one back to
the owner of that directory, so that they stay yours to read and delete; if `chown` fails it
warns, and a list owned by root only needs `sudo` to remove.

The `destdir` manifest of a packaging install lists the paths without `DESTDIR`: never feed it to
`rm`, it would remove an installed copy. Removal keeps the user's data, which the install never wrote: `~/.config/<app ID>/`,
`~/.local/state/<app ID>/` (window state) and `~/.cache/<app ID>/` (or `$XDG_CACHE_HOME`).

### Development

The development workflow is unchanged: `uv sync --no-install-project`, then configure with
`-DPython_EXECUTABLE="$PWD/.venv/bin/python"` (see [Build](#build)). Such a tree runs from the
build directory; it is not installed.

## Tests

```sh
ctest --test-dir build --no-tests=error --output-on-failure             # everything registered
ctest --test-dir build -L window --no-tests=error --output-on-failure   # real windows (needs a graphical session)
```

The labels are `unit`, `viewer`, `gpu`, `qt`, `gtk`, `python`, `i18n`, `install` and `window`, and
the sanitizer presets are run with `cmake --preset asan-ubsan` and `cmake --preset tsan`. The window tests need
a graphical session and, for the Qt application, the display to themselves: a skip is not a pass.
What each test checks, and what it does not prove, is in [tests/README.md](tests/README.md).
The full table and the environment are in
[libsolid/README.md](libsolid/README.md#running-the-tests).

Code is checked with `uv run mypy --strict .`, `uv run black --check .`, `uv run flake8`,
`clang-format` and `clang-tidy`; the exact commands are in [AGENTS.md](AGENTS.md).

## Translations

`translations/POTFILES.in` lists the files with translatable strings, and
`cmake --build build --target solid-pot` regenerates `translations/solid.pot` from the Python,
GtkBuilder and QML sources. A language is added with `translations/<lang>.po` and one line in
`translations/LINGUAS`; the build compiles it into `build/share/locale`.
[translations/STATUS.md](translations/STATUS.md) lists the completion of each language; the
test `translations.status` keeps it up to date with `--target solid-translation-status`.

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
