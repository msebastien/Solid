# Arch Linux packages (AUR)

Three AUR packages, each its own AUR repository (a `pkgbase`), built from the latest `main`:

| Package | Directory | Contents |
| --- | --- | --- |
| `solid-viewer-lib-git` | `solid-viewer-lib-git/` | libsolid: `libsolid.so`, headers, CMake package, `solid.pc` |
| `solid-viewer-gtk-git` | `solid-viewer-gtk-git/` | GTK4 + libadwaita frontend: launcher, application, Python binding, desktop entry, icons |
| `solid-viewer-qt-git` | `solid-viewer-qt-git/` | Qt6 + Kirigami frontend: the same, plus the QML plugin |

`solid` is the name of a KDE Frameworks package, hence `solid-viewer`. The two frontends install the
same `bin/solid`, desktop entry and icons: they `conflict` with each other (and with
`solid-viewer`, which both `provide`). Each frontend depends on `solid-viewer-lib` (and on its
soname, `libsolid.so`).

**The frontend is pinned to the library of its own version.** The binding that a frontend installs
is built against the headers of its own commit, but at run time it loads the installed
`libsolid.so.0`, whose soname does not change with the commit: a binding that meets a library of
another commit may crash. So `package()` of each frontend writes `solid-viewer-lib=<pkgver>`
into the package's dependencies, and pacman refuses a pair of different versions: it will not
install a frontend over another library, nor upgrade the library alone. This pin is not in the
`.SRCINFO` that the AUR serves, which keeps the plain name `solid-viewer-lib`
(the version of the day would always be stale there; see the comment in `package()`).

Consequences, with a package built by hand:

- Build the library and the frontend **from the same checkout moment** (the same commit, so the same `pkgver`).
- **To update, install both in one command**, so that pacman sees the new pair:
  `sudo pacman -U solid-viewer-lib-git-<ver>-x86_64.pkg.tar.zst solid-viewer-gtk-git-<ver>-x86_64.pkg.tar.zst`.
- An AUR helper that installs the two packages one after the other can fail on an update, with a
  dependency error naming the pinned version: build both and install them with one `pacman -U`.

There is one `pkgbase` per frontend so that a user builds only their own toolkit: an install refuses
a frontend whose runtime stack (GTK or PySide6 and KDE modules) is missing, so a single PKGBUILD
for both would need both stacks on every machine.

The PKGBUILDs use the existing `cmake --install` rules, with `DESTDIR` and the prefix `/usr`; the
frontends install the `Python` and `Application` components only. Nothing in them is Arch
specific except the dependency names, so a `.deb` or `.rpm` can follow the same split.

## Build and install

In the directories of the library, then of the frontend (a `pacman -U` of the library first, since the
frontend depends on it):

```sh
cd solid-viewer-lib-git && makepkg -s
sudo pacman -U solid-viewer-lib-git-[0-9]*-x86_64.pkg.tar.zst
cd ../solid-viewer-gtk-git && makepkg -s       # or solid-viewer-qt-git
sudo pacman -U solid-viewer-gtk-git-[0-9]*-x86_64.pkg.tar.zst
```

For an **update**, build both, then install both in one command (the frontend is pinned to the
library of its version, see above):

```sh
sudo pacman -U ../solid-viewer-lib-git/solid-viewer-lib-git-[0-9]*-x86_64.pkg.tar.zst \
               solid-viewer-gtk-git-[0-9]*-x86_64.pkg.tar.zst
```

`makepkg -s` installs the dependencies, which include the whole toolkit of the frontend. makepkg
also builds a `-debug` package unless `!debug` is in its `OPTIONS`; it is not needed.

A hand install (`cmake --install`, see the main README) must be removed first: `/usr/local/bin/solid`
comes before `/usr/bin/solid` in `PATH`.

The sources are cloned from `https://github.com/msebastien/Solid.git`. `makepkg` rewrites the `pkgver=` line of the PKGBUILD that
it runs in: `git restore PKGBUILD` before committing, or the `.SRCINFO` check fails.

## Clean build

A clean chroot is the only proof that the `makedepends` are complete: the CI image holds more
packages than a fresh Arch install. `clean-build.sh` does it in a throwaway Arch Linux container,
with podman (or docker), and installs nothing on your machine:

```sh
./clean-build.sh                      # the library, then both frontends, from the main branch on GitHub
./clean-build.sh --local gtk          # the library and the GTK frontend, from the commit checked out here
./clean-build.sh --help
```

For each package it runs `makepkg -s` (which installs the dependencies of the PKGBUILD and nothing
else), `namcap` (errors fail), the installation, and for a frontend `solid --help` and the removal.
`--local` builds the commit at `HEAD` of this repository (not uncommitted changes), so that a
branch can be checked before it is merged. With rootless podman, if pacman fails with a sandbox
(Landlock, seccomp) error, add `--disable-sandbox`. The first run pulls the Arch image and
downloads the toolkits of the frontends, roughly a gigabyte.

With Arch's own tools instead (on Arch Linux, with `devtools`):

```sh
cd solid-viewer-lib-git && extra-x86_64-build
cd ../solid-viewer-gtk-git && extra-x86_64-build -- -I ../solid-viewer-lib-git/solid-viewer-lib-git-[0-9]*-x86_64.pkg.tar.zst
```

## Versions

`pkgver()` is the same in the three PKGBUILDs (keep them identical): `<tag>.r<commits>.g<hash>` from
`git describe`, and `0.0.0.r<commits>.g<hash>` until the first `v*` tag. The first tag (`v0.1.0`)
therefore sorts higher than every untagged build. The version of `solid-viewer-lib` and of the frontend
come from the same commit when they are built together.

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
keeps its own license: MIT (`license=(MIT)`, and `BSD-3-Clause` for nanobind in the frontends), whose
text the packages install into `/usr/share/licenses/`.
