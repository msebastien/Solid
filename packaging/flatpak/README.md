# Flatpak

Two applications, one manifest each, built from this working tree:

| Application | Manifest | Runtime |
| --- | --- | --- |
| `io.github.msebastien.Solid` (GTK4 + libadwaita) | `io.github.msebastien.Solid.yml` | `org.gnome.Platform//51` |
| `io.github.msebastien.Solid.Qt` (Qt6 + Kirigami) | `io.github.msebastien.Solid.Qt.yml` | `org.kde.Platform//6.11` and the base app `io.qt.PySide.BaseApp//6.11` |

They are separate applications with separate IDs (`SOLID_APP_ID` is the application ID of the build,
so everything that carries it follows: the desktop entry, the icon, the settings directory) and can
be installed side by side. Both appear as "Solid" in a software centre.

**These are not Flathub submissions.** Flathub accepts one build of an application and rejects the
same application built with another toolkit, and it forbids AI-written content in a manifest. They
are published from this project's own repository instead (see "Publishing"). The Flathub rules that
this repository does not follow are listed at the end.

## What is in the manifests

- `modules/f3d.yml`: libf3d 4.0 and its readers (VTK, OpenCASCADE, OpenUSD, OpenVDB, Alembic,
  assimp, Draco, OpenEXR). Neither runtime has any of them. Adapted from f3d's own Flathub manifest;
  see the header of the file for what differs. It takes hours to build from scratch.
- `python-deps-cp313.yml`, `python-deps-cp314.yml`: numpy, pydantic and nanobind, from the wheels of
  PyPI, pinned by URL and hash. Generated: do not edit (see "Updating the dependencies"). A wheel
  per Python of the runtime: 3.13 for KDE, 3.14 for GNOME. The KDE one has no numpy: the PySide base
  app brings its own, and removes it at the end of the build if `BASEAPP_DISABLE_NUMPY` is set.
- The `solid` module of each manifest: libsolid, the binding and the frontend, built with clang
  from the `llvm22` SDK extension and installed with the same `cmake --install` components as the
  Arch packages (`Runtime`, `Python`, `Application`).
- `patches/`: a patch of OpenCASCADE 7.8.1 (an upstream fix for FreeType 2.13).
- `repo.conf`, `common.sh`, `import-key.sh`, `sign-bundles.sh`, `make-repo.sh`: what a release does
  to the bundles and to the repository (see "Publishing").

`command: solid` is the installed launcher, which sets `GLIBC_TUNABLES` and `PYTHONPATH` before
Python starts. Nothing else of the application needs the network, and none is requested.

## Permissions: why `--filesystem=host:ro`

The viewer shows the other models of a model's folder with the arrow keys, and loads files that a
model refers to (`.mtl`, `.bin`, textures). A portal gives access to the one file that the user
picks; there is no portal for its neighbours (xdg-desktop-portal issue 463 is open), and until
there is one, the viewers of images and documents (Loupe, Gwenview, Okular) ask for the whole file
system as well. Solid only reads models, so the access is read-only.

With only the portals, a model opens, and nothing else of its folder is visible.

## Build and install here

Build through `build.sh` (it needs `flatpak-builder` on the host): it exports the working tree (the tracked files and the untracked ones
that git does not ignore, uncommitted changes included) to `build-flatpak/source`, which the
`solid` module of each manifest takes as its source, then runs `flatpak-builder` with the options
that you give it. A `git` source cannot do this: flatpak-builder takes the default branch of a
local repository for `master`.

The runtimes, SDKs and extensions go to the installation that has the `flathub` remote, usually the
system one, so the first command needs `sudo`. These commands are for you to run. For the GTK
application, replace `qt` by `gtk` and the ID by `io.github.msebastien.Solid`, and install
`org.gnome.Sdk//51`, `org.gnome.Platform//51` and `org.freedesktop.Sdk.Extension.llvm22//26.08`
instead:

```sh
# Once: what the Qt build needs besides the KDE runtime (the extension follows the runtime's
# freedesktop base: 25.08 for KDE 6.11, 26.08 for GNOME 51)
sudo flatpak install flathub org.kde.Sdk//6.11 io.qt.PySide.BaseApp//6.11 \
    org.freedesktop.Sdk.Extension.llvm22//25.08

packaging/flatpak/build.sh qt

# Install the result in your user installation, from the repository that the build made
flatpak --user remote-add --if-not-exists --no-gpg-verify solid-local build-flatpak/repo
flatpak --user install solid-local io.github.msebastien.Solid.Qt
flatpak run io.github.msebastien.Solid.Qt
```

After another build, `flatpak --user update` takes the new one.

`build-flatpak/` is ignored by git. It holds the state of `flatpak-builder`, which caches every
module, so that a second build only repeats what changed; the first one takes a long time and
several tens of gigabytes. The applications keep their settings in
`~/.var/app/<application ID>/`, not in `~/.config`.

The manifests strip the binaries (`strip` and `no-debuginfo`). To debug a crash, remove those two
lines of `build-options` and build again.

## Checking an installed build

`check-sandbox.sh` runs inside the application, on the runtime that users have (not on the SDK):
it imports numpy, pydantic and libsolid and asks libsolid for its formats, which loads libf3d, VTK
and every plugin. The Nightly workflow runs it. By hand:

```sh
flatpak run --command=sh io.github.msebastien.Solid.Qt "$PWD/packaging/flatpak/check-sandbox.sh"
```

`check-exports.sh LIB_DIR` fails if a bundled library exports the symbols of a compression library
(`build-flatpak/build-<frontend>/files/lib` after a build; the Nightly workflow runs it). A bundled
copy of zstd, lz4 or zlib is picked by the dynamic linker for the calls that the runtime's own
libraries make, mixes two versions in one call and corrupts the heap: Mesa's shader cache once died
in the runtime's `libzstd` with `free(): invalid size`, because c-blosc carries its own zstd. Build
such a dependency against the runtime's libraries (`PREFER_EXTERNAL_*` for c-blosc).

## Updating the dependencies

The versions of the Python dependencies are in `update-deps.py`. Change one there, then:

```sh
python3 -I packaging/flatpak/update-deps.py
```

It reads PyPI and rewrites the two `python-deps-*.yml` files. pydantic requires one exact version
of `pydantic-core`: move them together.

The pins of `modules/f3d.yml` follow f3d's own manifest. Take them from there when f3d moves:
`github.com/flathub/io.github.f3d_app.f3d`. Keep VTK at the version that f3d expects.

## Continuous integration

The Nightly workflow builds both applications (`.github/workflows/flatpak.yml`), runs
`check-exports.sh` on the build, installs each and runs `check-sandbox.sh` in it, validates the desktop entry and the metainfo, lints with
`flatpak-builder-lint` (advisory), and keeps the bundle for 7 days with its size in the job summary.
The build state is cached between runs, and saved even when a build fails, so that the next run
starts from what was built. A release builds them the same way on the `stable` branch, then signs
and publishes them (see "Publishing"). See [CI.md](../../CI.md).

## Publishing

The Flatpaks are published from a Flatpak repository of this project, served by GitHub Pages at
`https://msebastien.github.io/Solid/` (the address is in `repo.conf`). A user adds it once and
then updates like any other Flatpak:

```sh
flatpak remote-add --user --if-not-exists flathub https://dl.flathub.org/repo/flathub.flatpakrepo
flatpak remote-add --user --if-not-exists solid https://msebastien.github.io/Solid/solid.flatpakrepo
flatpak install --user solid io.github.msebastien.Solid       # or io.github.msebastien.Solid.Qt
```

Flathub supplies the runtime. A `.flatpakrepo` file has no key to name it (only a `.flatpakref`
has: `RuntimeRepo=`), so without Flathub configured the install stops with "runtime not found".
`flatpak install --from .../io.github.msebastien.Solid.flatpakref` adds it by itself.

Each `v*` tag goes through these steps (details in [CI.md](../../CI.md)):

1. `release.yml` first checks the secrets and the key (`import-key.sh`), then builds both
   applications on the `stable` branch (`flatpak.yml`, with `release: true`). The build holds no
   secret, so its bundles are not signed.
2. `sign-flatpaks` signs them (`sign-bundles.sh`) with the key of the `flatpak-publish`
   environment and makes the bundles that users can install: they name the key and the repository.
   A bundle that names a key cannot be installed unless its commit is signed, which is why this
   happens before the release has them. The draft release gets them, with `flatpak-SHA256SUMS`.
3. **You publish the draft.** That starts `flatpak-publish.yml`, which checks the checksums,
   rebuilds the repository from the two bundles, signs its summary (`make-repo.sh`), installs both
   applications from it with the checks of a real client, and deploys it to GitHub Pages.

The repository holds the latest release only, and is rebuilt from nothing each time. A bundle made
in CI is a commit without a parent, so the former release would be unreachable and pruned anyway;
rebuilding means that nothing already live is read, and so nothing live can be lost. Going back to
an older release is a matter of installing its bundle from the GitHub release. `make-repo.sh`
refuses to publish a version older than the one live (`version.txt`) and a site over 900 MB (GitHub
Pages stops at 1 GB, and a deployment that takes more than 10 minutes fails). Both applications
weigh about 380 MB in the repository. The soft limit of Pages on traffic is 100 GB a month, which
a few hundred first installs reach: the bundles on the releases do not count against it.

### One-time setup (by the maintainer)

The first release needs these, and none of it is in the repository:

1. **A signing key** dedicated to this repository, with no passphrase, because a CI job cannot
   answer a prompt. The key has two halves, and only one of them is ever committed:

   | | Command | Goes to |
   | --- | --- | --- |
   | **Public** key | `gpg --export FINGERPRINT` | **Committed** as `packaging/flatpak/solid-flatpak.gpg`. It is public by design: it goes into the bundles and into the `.flatpakrepo` and `.flatpakref` files, and every installation checks signatures against it. |
   | **Private** key | `gpg --armor --export-secret-keys FINGERPRINT` | **Never committed**: only the GitHub secret `FLATPAK_GPG_PRIVATE_KEY` (below), and an offline backup. |

   ```sh
   gpg --batch --pinentry-mode loopback --passphrase '' \
     --quick-generate-key "Solid Flatpak repository" ed25519 sign never
   gpg --list-keys                                        # the fingerprint of the key
   gpg --export FINGERPRINT > packaging/flatpak/solid-flatpak.gpg   # PUBLIC: commit this file
   gpg --armor --export-secret-keys FINGERPRINT           # PRIVATE: paste it in the secret, nowhere else
   ```

   The public file must be the **binary** export (no `--armor`). A private key committed by
   mistake is caught: the `no-private-key` job of a pull request fails on a tracked private key
   (`.github/ci/check_no_private_key.py`), and the scripts refuse to sign or publish with one in
   that file, since it would end up on the public site. Once pushed, though, a key stays in the
   history: revoke it and make another. `release.yml` stops at its first job if the public file is
   missing, and the scripts stop if the secret key is not the committed one.
2. **The secrets**: in *Settings, Environments, flatpak-publish*, add `FLATPAK_GPG_PRIVATE_KEY` (the
   armored private key) and `FLATPAK_GPG_KEY_ID` (the fingerprint). Under *Deployment branches and
   tags*, allow the tags `v*` only: the jobs that read the key run from a tag.
3. **GitHub Pages**: in *Settings, Pages*, set the source to *GitHub Actions*. In *Settings,
   Environments, github-pages*, add the tag rule `v*` to the deployment branches and tags: the
   default allows `main` only, which refuses the deployment of a release.

A new key means every user has to add the repository again: a user's installation only accepts
commits signed by the key it was given. Do not rotate it lightly.

The key in use is `3E694D4DD41E2E7E02EE1CC13864A121105A7831` (ed25519, "Solid Official Flatpak
Repository"), created on 2026-12-22, **with no expiry date**. That is deliberate: once a key has
expired, every installation refuses what it signed, and extending it does not repair them (only a
renewal before the date reaches them, on their next `flatpak update`), so a deadline would be a
cliff for every user. The key changes only if it is compromised.

### Trying it before a release

A manual run of `flatpak-publish.yml` does everything but the real key, the real release and the
deployment: it signs with a key made for the run, builds the repository and installs both
applications from it, and reports its size. It takes the bundles of an earlier run:

```sh
gh workflow run flatpak.yml --ref main -f release=true     # the bundles, on the stable branch
gh run list --workflow flatpak.yml --limit 1               # the id of that run, once it is done
gh workflow run flatpak-publish.yml --ref main -f run-id=ID -f branch=stable
```

(`-f branch=devel`, the default, takes the bundles of a Nightly run.) The scripts can also be run
by hand with a key of your own: see the top of `sign-bundles.sh` and `make-repo.sh`, and their
`--public-key`, `--url` and `--branch` options for a test.

## Known limits

- **Document-portal paths.** The file dialog hands the application a path of the document portal
  (`$XDG_RUNTIME_DIR/doc/<id>/...`), a folder that holds that one file. The applications replace it
  with the real path, which the portal records in the extended attribute
  `user.document-portal.host-path` (`solid_common.host_path`), so that the arrow keys, the `.mtl`
  and the textures of a model work. They rely on `--filesystem=host:ro` and on the portal of
  xdg-desktop-portal 1.19 or later. Without the attribute, or for a file that the sandbox cannot
  read, the model opens alone. Keep this change in the build: a Flatpak built without it browses
  nothing after the file dialog.
- Two applications called "Solid" in a software centre.

## Flathub rules that these manifests do not follow

For the day someone wants to submit one of them: `--filesystem=host` needs a justification;
the manifest and the AI-generated parts of the application must be disclosed and the former must
not be AI-written; the application must be built from source (the Python dependencies are wheels
here); the runtime must be the latest; the metainfo needs the other required fields (captions
for the screenshots, for one); and only one of the two frontends can be submitted.

## License of the packaging

The files of `packaging/flatpak/` are under the BSD Zero Clause License (`0BSD`, see `LICENSE`),
except the following, which keep their own terms: `modules/f3d.yml`, adapted from the manifest of
f3d on Flathub (its versions, sources and build options), and `patches/`, an upstream patch of
OpenCASCADE. The software that the manifests build keeps its own licenses: MIT for Solid (and
BSD-3-Clause for nanobind, linked statically into the binding), and those of the dependencies.
The license files go to `/app/share/licenses/`: Solid's and nanobind's by the `solid` module, the
others as flatpak-builder finds them at the root of each source, or in each Python wheel.
