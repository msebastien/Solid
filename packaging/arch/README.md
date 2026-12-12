# Arch Linux packages (AUR)

Two AUR packages, each its own AUR repository (a `pkgbase`), built from the latest `main`:

| Package | Directory | Contents |
| --- | --- | --- |
| `solid-viewer-gtk-git` | `solid-viewer-gtk-git/` | GTK4 + libadwaita frontend: launcher, application, Python binding, desktop entry, icons, and libsolid (`libsolid.so.<N>`) |
| `solid-viewer-qt-git` | `solid-viewer-qt-git/` | Qt6 + Kirigami frontend: the same, plus the QML plugin |

`solid` is the name of a KDE Frameworks package, hence `solid-viewer`. The two frontends install the
same `bin/solid`, desktop entry, icons and `libsolid.so.<N>`: they `conflict` with each other (and
with `solid-viewer`, which both `provide`), so only one is installed.

**libsolid is part of each frontend package, not a package of its own.** The binding that a frontend
installs (and the Qt plugin) is compiled against the libsolid of the same build, and loads it by its
SONAME (`libsolid.so.<N>`, with `N` = `SOLID_SOVERSION`). Shipping that exact library in the same
package means that the two can never be of different commits, that an update replaces both at once,
and that a change of the SONAME needs nothing from the user: no dependency on a library version, no
order in which to install things.

Only the runtime library is packaged: no headers, CMake package or `solid.pc`, since nothing else
uses libsolid on the system. To build against libsolid, install it from source (`cmake --install`
without `SOLID_FRONTEND`: see "Using libsolid from another program" in the main README).

An update is the build and install of the frontend, as for any package, and it replaces libsolid
with it (also when its SONAME changes):

```sh
cd solid-viewer-gtk-git && makepkg -si         # or an AUR helper: yay -S solid-viewer-gtk-git
```

There is one `pkgbase` per frontend so that a user builds only their own toolkit: an install refuses
a frontend whose runtime stack (GTK or PySide6 and KDE modules) is missing, so a single PKGBUILD
for both would need both stacks on every machine.

The PKGBUILDs use the existing `cmake --install` rules, with `DESTDIR` and the prefix `/usr`; the
frontends install the `Runtime` (libsolid), `Python` and `Application` components, and not the
`Development` one. Nothing in them is Arch specific except the dependency names, so a `.deb` or
`.rpm` can follow the same split.

## Build and install

In the directory of the frontend:

```sh
cd solid-viewer-gtk-git && makepkg -s          # or solid-viewer-qt-git
sudo pacman -U solid-viewer-gtk-git-[0-9]*-x86_64.pkg.tar.zst
```

`makepkg -s` installs the dependencies, which include the whole toolkit of the frontend. The
PKGBUILDs set `!debug`, so no `-debug` package is built: both frontends ship the same libsolid and
binding, and their debug files would share their paths (only one frontend is installed at a time).
To get symbols for a crash, remove `!debug` and rebuild.

A hand install (`cmake --install`, see the main README) must be removed first: `/usr/local/bin/solid`
comes before `/usr/bin/solid` in `PATH`.

The sources are cloned from `https://github.com/msebastien/Solid.git`. `makepkg` rewrites the `pkgver=` line of the PKGBUILD that
it runs in: `git restore PKGBUILD` before committing, or the `.SRCINFO` check fails.

## Checks

`makepkg` runs `check()` between `build()` and `package()`. It installs the application into a
scratch directory and validates the desktop entry (`desktop-file-validate`) and the AppStream
metainfo (`appstreamcli validate --no-net`), so a broken file stops the build. It does not run the
test suites, which need a GPU and a display (see [CI.md](../../CI.md)). `makepkg --nocheck` skips
it, and its tools (`checkdepends`) are then not installed.

## Clean build

A clean chroot is the only proof that the `makedepends` and `checkdepends` are complete: the CI image holds more
packages than a fresh Arch install. `clean-build.sh` does it in a throwaway Arch Linux container,
with podman (or docker), and installs nothing on your machine:

```sh
./clean-build.sh                      # both frontends (one container each), from the main branch on GitHub
./clean-build.sh --local gtk          # the GTK frontend, from the commit checked out here
./clean-build.sh --help
```

For each package it runs `makepkg -s` (which installs the dependencies of the PKGBUILD and nothing
else), `namcap` (errors fail), the installation, `solid --help` and the removal.
`--local` builds the commit at `HEAD` of this repository (not uncommitted changes), so that a
branch can be checked before it is merged. With rootless podman, if pacman fails with a sandbox
(Landlock, seccomp) error, add `--disable-sandbox`. The first run pulls the Arch image and
downloads the toolkit of each frontend, roughly a gigabyte for each.

With Arch's own tools instead (on Arch Linux, with `devtools`):

```sh
cd solid-viewer-gtk-git && extra-x86_64-build
```

## Versions

`pkgver()` is the same in the two PKGBUILDs (keep them identical): `<tag>.r<commits>.g<hash>` from
`git describe`, and `0.0.0.r<commits>.g<hash>` until the first `v*` tag. The first tag (`v0.1.0`)
therefore sorts higher than every untagged build.

Bump `pkgrel` when only a PKGBUILD changes (dependencies, flags) and reset it to 1 when `pkgver`
changes. Regenerate `.SRCINFO` after any change, in each directory:

```sh
makepkg --printsrcinfo > .SRCINFO
```

CI (`nightly.yml`, job `arch-package`) checks that it is up to date.

## Publish to the AUR

The sources are `https://github.com/msebastien/Solid.git`. Per package:

```sh
git clone ssh://aur@aur.archlinux.org/solid-viewer-gtk-git.git aur-gtk
cp solid-viewer-gtk-git/{PKGBUILD,.SRCINFO,LICENSE} aur-gtk/
cd aur-gtk && git add PKGBUILD .SRCINFO LICENSE && git commit -m "<what changed>" && git push
```

Do not commit a bare `pkgver` bump: the AUR does not flag a `-git` package as out of date when
upstream has new commits, and the AUR rules say to commit only when something else changes (a
dependency, a flag, the build). Push when the PKGBUILD or the `.SRCINFO` changes in substance. Add
the `LICENSE` to each AUR repository (already in each directory, see below).

Tag releases `vX.Y.Z` (a suffix such as `-rc1` would break the order of the versions).

Release packages (`solid-viewer-*`, from a tagged tarball) come after `v0.1.0`; see `ROADMAP.md`.

## License of the packaging

The files of `packaging/arch/` (PKGBUILD, `.SRCINFO`, this README) are under the BSD Zero Clause
License (`0BSD`), the license that the AUR guidelines suggest for submissions. Each package directory
holds the `LICENSE`, so that it is pushed with the PKGBUILD. The software that the PKGBUILD builds
keeps its own license: MIT (`license=(MIT BSD-3-Clause)`, the second for nanobind), whose
text the packages install into `/usr/share/licenses/`.
