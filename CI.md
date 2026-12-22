# Continuous integration and releases

How Solid is checked, built and released with GitHub Actions. For the application itself, see the
[project README](README.md).

- [Overview](#overview)
- [CI: pull requests and `main`](#ci-pull-requests-and-main)
- [Nightly build](#nightly-build)
- [Releases](#releases)
- [Weekly Arch snapshot](#weekly-arch-snapshot)
- [Container image](#container-image)
- [Test gate](#test-gate)
- [Dependabot](#dependabot)
- [How the jobs run](#how-the-jobs-run)
- [Running the checks on your machine](#running-the-checks-on-your-machine)
- [Troubleshooting](#troubleshooting)
- [Repository settings](#repository-settings)
- [What CI does not cover](#what-ci-does-not-cover)

## Overview

| Workflow | Runs when | What it does |
| --- | --- | --- |
| [`ci.yml`](.github/workflows/ci.yml) | Pull request, push to `main`, manually | Lints and, in parallel, builds and tests the GTK and Qt frontends |
| [`nightly.yml`](.github/workflows/nightly.yml) | Every day at 03:00 UTC, manually | ASan + UBSan, install with the system Python, the Arch packages, the Flatpaks, Doxygen |
| [`release.yml`](.github/workflows/release.yml) | A `v*` tag is pushed | Checks the version, runs CI and Nightly, builds and signs the Flatpaks, drafts a GitHub release |
| [`flatpak-publish.yml`](.github/workflows/flatpak-publish.yml) | A release is published, manually (a dry run) | Puts the Flatpaks of the release on GitHub Pages as a signed repository |
| [`arch-snapshot.yml`](.github/workflows/arch-snapshot.yml) | Mondays at 04:00 UTC, manually | Opens a pull request that moves the toolchain forward |
| [`image.yml`](.github/workflows/image.yml) | Called by CI and Nightly | Builds and publishes the container image, if it does not exist yet |
| [`flatpak.yml`](.github/workflows/flatpak.yml) | Called by Nightly and Release, manually | Builds the GTK and Qt Flatpaks of `packaging/flatpak/` |

```mermaid
flowchart LR
    pr([Pull request or push to main]) --> ci[ci.yml]
    daily([Daily]) --> nightly[nightly.yml]
    tag([Tag v*]) --> release[release.yml]
    weekly([Weekly]) --> snapshot[arch-snapshot.yml]
    release --> ci
    release --> nightly
    release --> flatpak
    published([Release published]) --> publish[flatpak-publish.yml]
    snapshot -- opens a pull request, you approve --> ci
    ci --> image[image.yml]
    nightly --> image
    nightly --> flatpak[flatpak.yml]
```

### Files

| Path | Role |
| --- | --- |
| `.github/workflows/` | The seven workflows |
| `.github/ci/Dockerfile` | The container image that the jobs run in |
| `.github/ci/check_tests.py` | The [test gate](#test-gate) |
| `.github/ci/test-policy.toml` | What the gate requires and which skips it accepts |
| `.github/ci/test_check_tests.py` | Tests of the gate |
| `.github/ci/check_no_private_key.py`, `.github/ci/test_check_no_private_key.py` | Fails the `no-private-key` job if a tracked file holds a private key (the repository is public; only the public half of the Flatpak signing key is committed) |
| `.github/ci/build_arch_package.sh`, `.github/ci/check_arch_packages.sh` | Build, check, install, start and remove the Arch packages of `packaging/arch/` (Nightly job `arch-package`) |
| `.github/dependabot.yml` | Weekly updates of the actions and the Python tools |

## CI: pull requests and `main`

Workflow: [`ci.yml`](.github/workflows/ci.yml). It also runs when started by hand (**Actions → CI → Run
workflow**) and as part of a release.

A new push to a pull request cancels the run that is still in progress for it.

```text
changes ──> image ──┬──> lint ──────────────────┐
                    └──> build-test (gtk, qt) ──┤
no-private-key ─────────────────────────────────┴──> ci-ok
```

### `changes`

Decides whether there is anything to test. A pull request that only touches `*.md` files,
`LICENSE` or `.agents/` skips all the other jobs. A push to `main` always runs everything.

### `no-private-key`

Always runs, even for a documentation-only pull request, which is where a key could be pasted by
mistake. It runs `python3 -I .github/ci/check_no_private_key.py` on a plain runner (standard
library only) and fails if a tracked file holds a private key.

### `image`

Calls [`image.yml`](#container-image). It takes seconds when the Dockerfile is unchanged.

### `lint`

Runs in the `base` image.

| Check | Command |
| --- | --- |
| C++ formatting | `clang-format --dry-run --Werror` on the C++ sources, headers and tests |
| Arch packages | `makepkg --printsrcinfo` equals the committed `.SRCINFO` of each `packaging/arch/` package |
| Python formatting | `uv run black --check .` |
| Python lint | `uv run flake8` |
| Python types | `uv run mypy` |
| Tests of the test gate | `uv run pytest .github/ci` |

### `build-test`

Runs twice, once per frontend, each in its own image. One failing does not stop the other.

1. Installs the Python tools with `uv sync --locked`.
2. Configures the `debug` preset (clang, warnings as errors) with the Python binding and the
   frontend.
3. Builds, using `ccache`.
4. Runs every test except the `window` label, under a virtual X server (Xvfb).
5. Runs the [test gate](#test-gate).
6. Runs `clang-tidy` with warnings as errors: on `libsolid/src/` in the GTK job, on
   `src/qt/plugin/` in the Qt job.
7. Uploads the test results (`test-results-gtk`, `test-results-qt`), kept for 7 days.

The test labels are described in [tests/README.md](tests/README.md).

### `ci-ok`

Fails if any other job failed or was cancelled; a skipped job counts as success. **If you protect
`main`, require this check only.** Requiring the individual jobs would block pull requests that
only change documentation.

## Nightly build

Workflow: [`nightly.yml`](.github/workflows/nightly.yml). The checks that are too slow, or too rarely
broken, to run on every pull request. It also runs by hand and as part of a release.

A scheduled run does nothing if `main` has had no commit in the last 24 hours. A manual run always
runs.

| Job | What it checks |
| --- | --- |
| `system-install` (GTK, Qt) | The build that users install: system Python and Arch's nanobind, no virtual environment. Runs the `install` tests. |
| `asan-ubsan` | The C++ and install tests under AddressSanitizer, LeakSanitizer and UndefinedBehaviorSanitizer. No frontend and no Python. Leak suppressions are in `cmake/lsan.supp`. |
| `arch-package` | The AUR packages of `packaging/arch/`: `.SRCINFO` up to date, `makepkg` from this commit, `namcap` (errors fail), the exact content of each package, no build path in it, that each frontend holds its own `libsolid.so.<N>` (which its binding needs) and depends on no other libsolid, then install, `solid --help`, validators, removal and nothing left. A clean chroot (see `packaging/arch/README.md`) is what proves the `makedepends` complete: the image has more installed. |
| `flatpak` (GTK, Qt) | The Flatpaks of `packaging/flatpak/` ([`flatpak.yml`](.github/workflows/flatpak.yml)), built with `flatpak-builder` on the runner, not in the CI image: `check-sandbox.sh` runs in the installed application (numpy, pydantic, libsolid and the f3d stack load), the desktop entry and the metainfo are validated, `flatpak-builder-lint` runs (advisory: it checks Flathub's rules), and the bundle is kept for 7 days, its size in the job summary. The state of `flatpak-builder` is cached, keyed on the manifest and the Python dependencies of the frontend, the f3d modules and the patches (the build directories of the modules are left out): the f3d stack (VTK, OpenCASCADE, OpenUSD) is rebuilt only when they change, and a state that is not used for a week is evicted. A cold run takes hours and must fit in the 6 hours of a job; the state is also saved when the build fails, so that the next run continues, and the caches of both frontends count against the 10 GB of the repository. A release runs `flatpak.yml` itself, with `release: true` (the `stable` branch instead of `devel`), and Nightly skips its own job then (`skip-flatpak`). |
| `doxygen` | `doxygen Doxyfile`, which fails on any warning. The HTML is uploaded as `doxygen-html`, kept for 7 days. |

The `system-install` job exists because pull request builds use the project's virtual environment,
so they never exercise the system Python path.

To run it on a branch:

```sh
gh workflow run nightly.yml --ref <branch>
```

## Releases

Workflow: [`release.yml`](.github/workflows/release.yml), started by pushing a tag that begins with `v`.

```text
verify ──┬──> CI ──────────────────────────────────────┬──> draft release
         ├──> Nightly ─────────────────────────────────┤
         └──> signing key ──> Flatpaks ──> sign Flatpaks ┘
```

1. **`verify`** fails early unless:
   - the tag is `v` followed by the version, and that version is the same in `CMakeLists.txt`
     (`project(... VERSION)`), `pyproject.toml` and `uv.lock`;
   - the release date in `src/common/data/app.metainfo.xml.in` is not later than the date of the
     tagged commit;
   - the public key of the Flatpak repository, `packaging/flatpak/solid-flatpak.gpg`, is committed.
2. **CI** and **Nightly** run in full, without the Python or compiler caches. Nightly does not build the Flatpaks for a release (`skip-flatpak`).
3. **`signing-key`** (environment `flatpak-publish`) checks at once that the secrets
   `FLATPAK_GPG_PRIVATE_KEY` and `FLATPAK_GPG_KEY_ID` are set and that the key is the committed
   public key (`packaging/flatpak/import-key.sh`), because a mistake would otherwise show after the
   build.
4. **`flatpak`** builds both Flatpaks on the `stable` branch, next to the tests. It takes minutes
   if a nightly run of `main` built the same modules (a tag reads the caches of `main`), and hours
   if not; a build that fails keeps its state for a re-run of the tag. It holds no secret.
5. **`sign-flatpaks`** (environment `flatpak-publish`) signs the bundles with
   `packaging/flatpak/sign-bundles.sh` and installs each as a user would, before keeping them. The
   key is on its disk for that step only. If it fails after the build, re-run it in the run of the
   tag: the unsigned bundles are kept for 7 days.
6. **`release`** creates a **draft** release with generated notes and these files:
   `solid-X.Y.Z.tar.gz` (the sources), `SHA256SUMS`, the two bundles
   `io.github.msebastien.Solid[.Qt]-X.Y.Z-x86_64.flatpak` and `flatpak-SHA256SUMS`.

No Python wheel is published: a wheel built on Arch Linux links the system libf3d and would not
work elsewhere.

### How to make a release

1. On a branch, set the new version in `CMakeLists.txt` and `pyproject.toml`, then run `uv lock`.
2. Update the `<release ... date="YYYY-MM-DD"/>` line in `src/common/data/app.metainfo.xml.in`.
3. Open a pull request and merge it.
4. Tag the merged commit and push the tag:

   ```sh
   git switch main && git pull
   git tag -a v0.2.0 -m "Solid 0.2.0"
   git push origin v0.2.0
   ```

5. When the workflow has finished, review the draft under **Releases** and publish it. That
   starts `flatpak-publish.yml`, which puts the Flatpaks on GitHub Pages (below).

If the run fails because of the sources, delete the tag, fix the problem through a pull request,
and tag again:

```sh
git push origin :refs/tags/v0.2.0
git tag -d v0.2.0
```

Pre-release tags such as `v0.2.0-rc1` do not pass `verify`, because they do not match the version
in the files.

### Publishing the Flatpaks

Workflow: [`flatpak-publish.yml`](.github/workflows/flatpak-publish.yml), started when the draft
release is published (the `released` event: a prerelease does not start it, and does when it is
promoted). Only the release can reach the key and the deployment: a manual run is a dry run.

1. **`site`** (environment `flatpak-publish`) downloads the two bundles and `flatpak-SHA256SUMS`
   from the release, checks them, and runs `packaging/flatpak/make-repo.sh`. The script builds the
   OSTree repository from the bundles, signs its summary, installs both applications from it with
   the checks of a real client, refuses a version older than the one live and a site over 900 MB,
   and writes the `.flatpakrepo`, the `.flatpakref` files and `index.html`. The site is uploaded
   as the Pages artifact.
2. **`deploy`** (environment `github-pages`) deploys it. Pages replaces the whole site, which is why
   the repository is rebuilt from the bundles each time and not completed. A deployment gets 10
   minutes.
3. **`dry-run`** (manual, with the id of an earlier run of `flatpak.yml`, Nightly or Release)
   does the work of `release.yml`'s signing and of `site` with a key made for the run, and stops
   before the upload. It reports the size of the site. A dry run and a publication do not share a
   queue, so that one cannot replace the other while it waits.

The maintainer's one-time setup (the key, the secrets, Pages) is in
[packaging/flatpak/README.md](packaging/flatpak/README.md#publishing). Two publications never
overlap (the concurrency group is `flatpak-publish-release`). The version guard is in `site`, and the
Pages artifact is kept one day: to retry a failed deployment, re-run the failed `deploy` job within
that day, and never re-run an older run once a newer release is live.

## Weekly Arch snapshot

Workflow: [`arch-snapshot.yml`](.github/workflows/arch-snapshot.yml).

### Why

Arch Linux is the only distribution that packages the required libf3d 4.0 and nanobind 3.1, but
it is a rolling release. To keep builds reproducible, the image installs every package from one
day of the [Arch Linux Archive](https://archive.archlinux.org/), set by this line of the
Dockerfile:

```dockerfile
ARG ARCH_SNAPSHOT=YYYY/MM/DD
```

Without it, a new compiler release could turn `main` red with no change to the code.

### What happens every Monday

1. The date is moved to the previous day.
2. A new `ci/arch-snapshot` branch is pushed, replacing any older one.
3. A pull request is opened. It lists the new versions of clang, f3d, VTK, Qt, GTK and Mesa. An
   older snapshot pull request is closed by this.
4. CI waits for your approval: GitHub holds back the runs of a pull request that a workflow
   opened.

### What you do

First, click **Approve workflows to run** on the pull request. CI builds a new image, then runs as
on any other pull request.

- **CI is green:** merge the pull request. It is worth running Nightly on the branch first, since
  it is not part of the pull request checks:
  `gh workflow run nightly.yml --ref ci/arch-snapshot`.
- **CI is red:** check out the branch, fix the code for the new toolchain, and push. CI starts by
  itself for your own pushes. The workflow will not overwrite a branch that has your commits: it
  fails until you merge or close that pull request.
- **You want to wait:** close the pull request. `main` keeps its current snapshot.

To move or roll back the snapshot by hand, change the date in an ordinary pull request.

## Container image

All jobs that compile or lint run inside an image defined by
[`.github/ci/Dockerfile`](.github/ci/Dockerfile) and stored in the GitHub Container registry:

```text
ghcr.io/msebastien/solid-ci:<target>-<tag>
```

| Target | Contents | Used by |
| --- | --- | --- |
| `base` | clang, CMake, ccache, libf3d, Mesa, nanobind, GoogleTest, uv, Doxygen, Xvfb and the tools of the install tests | `lint`, `asan-ubsan`, `doxygen` |
| `gtk` | `base` + PyGObject, libadwaita | GTK jobs |
| `qt` | `base` + Qt 6, PySide6, Kirigami, KDE Frameworks modules | Qt jobs |

The GTK and Qt libraries end up in all three images, because Arch's f3d depends on OpenUSD, which
pulls in both. What is kept apart is PyGObject (not in `qt`) and Kirigami (not in `gtk`).

The image also provides:

- the `en_US`, `fr_FR` and `de_DE` UTF-8 locales, needed by the tests that check that a decimal
  comma does not break file parsing;
- a `ci` user without root rights. Its UID, 1001, is the one of the GitHub runner, so it can
  write the files that carry data between steps.

The build checks itself: it fails if the French locale is missing, if `ci` can write to
`/usr/local`, if a toolkit cannot be imported, or if a tool of the install tests (`readelf`,
`ldd`, `pkg-config`, `desktop-file-validate`, `appstreamcli`) is not there. Those tests would
otherwise leave a check out and still pass.

### When it is built

The `<tag>` is the first 16 characters of the Dockerfile's hash. [`image.yml`](.github/workflows/image.yml)
looks for each of the three images and builds only those that are missing. So:

- an unchanged Dockerfile costs a few seconds;
- any change to it, even to a comment, builds a new image;
- a pull request that edits the Dockerfile is tested with its own image.

### Changing it

Edit the Dockerfile and open a pull request. Put a package that only one frontend needs in that
frontend's stage. The compiler and `clang-format` versions of this image are the reference: if
your machine formats differently, the image wins.

### Storage

Each image is about 5 GB uncompressed, though they share most of their layers. Old versions are
**not** deleted automatically. You can delete them in the package settings on GitHub; an image that
is needed again is simply rebuilt.

## Test gate

A green `ctest` run can hide tests that never ran: a test whose tool is missing is silently not
registered, and a pytest file whose cases are all skipped is reported as passed.
[`.github/ci/check_tests.py`](.github/ci/check_tests.py) runs after the tests and fails the job if:

- a test listed in `required` is not registered;
- a group of tests has fewer entries than its `min_count`;
- a test was skipped and no `allowed_skips` entry covers it;
- a test matched by `never_skip` was skipped (the GLX tests, which Xvfb exists to run);
- an `allowed_skips` entry matched nothing, and so should be removed;
- a test failed or produced no result.

A summary table appears on the workflow run page.

### Policy file

[`.github/ci/test-policy.toml`](.github/ci/test-policy.toml) has one profile per kind of build: `gtk`, `qt`,
`asan`, `gtk-system` and `qt-system`.

**Adding a test** that must always exist (a new `install.*` test, for example): add its exact
name to the `required` list of each profile that builds it.

**Removing a test:** each `min_count` is the exact current number of tests, so lower it in the
same pull request. When you add tests, raise it too, so that the new ones cannot disappear
unnoticed.

**Accepting a skip** that cannot be avoided in CI:

```toml
[[allowed_skips]]
profiles = ["gtk", "qt"]
test = 'python\.test_engine'       # regular expression, must match the whole test name
match = 'rendering is too fast'    # regular expression, searched in the skip message
reason = "Depends on the speed of the runner."
optional = true                    # only for skips that do not happen on every run
```

## Dependabot

[`dependabot.yml`](.github/dependabot.yml) opens grouped pull requests once a week, for versions at least
7 days old:

- **GitHub Actions:** the actions are pinned to commit hashes, and Dependabot moves them.
- **Python tools:** `uv.lock`. A nanobind update makes `python.test_stubs` fail on purpose:
  regenerate the stubs with `cmake --build build --target solid_python_stubs` and commit them to
  the pull request.

System packages are not Dependabot's job: they move with the [Arch snapshot](#weekly-arch-snapshot).

## How the jobs run

- **Not root.** The jobs that run in the container image check out the sources as root, then run
  as `ci`, because several tests skip themselves as root.
- **Software rendering.** There is no GPU: Mesa's llvmpipe renders everything, through EGL and,
  under Xvfb, GLX. Xvfb runs with `-noreset`; without it, tests that reconnect to the X server
  fail at random.
- **`GLIBC_TUNABLES=glibc.rtld.optional_static_tls=4096`** is set in the jobs that lint, build or
  test, as every Python process that loads libf3d needs it.
- **Throwaway XDG directories** under `.ci/` in the workspace, in those same jobs. The `doxygen`
  job needs neither.
- **Caches.** Python downloads are cached, and compiled objects through `ccache`. Only `main`
  saves the compiler cache; pull requests read it. Releases use no cache. The Flatpak build state
  has its own cache, saved by any run of `flatpak.yml` (a manual run on a branch too).
- **Permissions.** Workflows can only read the repository, except where they must publish: the
  image (`packages: write`), the release draft (`contents: write`) and the snapshot pull request.
  No secret needs to be configured; the built-in `GITHUB_TOKEN` is enough.

## Running the checks on your machine

Python and workflow checks need no container:

```sh
uv venv --allow-existing .venv    # only needed on a fresh clone, see Troubleshooting
uv sync --locked --no-install-project
uv run black --check . && uv run flake8 && uv run mypy
uv run pytest .github/ci -p no:cacheprovider
actionlint
uvx zizmor .github/workflows
```

To reproduce a build and test job exactly, use the image. This needs `podman` (or `docker`), about
6 GB of disk, and a while the first time:

```sh
# Targets: base, gtk, qt
podman build --target gtk -t solid-ci:gtk .github/ci

# The sources are mounted read-only
podman run --rm -it -v "$PWD:/src:ro" solid-ci:gtk bash
```

Inside the container, copy the sources and switch to the `ci` user:

```sh
mkdir /work && cd /src
git -c safe.directory=/src ls-files -co --exclude-standard -z \
    | tar --null -T - -cf - | tar -xf - -C /work
chown -R ci:ci /work && cd /work
```

```sh
runuser -u ci -- bash
```

Then run the same steps as `build-test`:

```sh
export GLIBC_TUNABLES=glibc.rtld.optional_static_tls=4096 UV_PYTHON_DOWNLOADS=never

uv venv --allow-existing .venv
uv sync --locked --no-install-project
cmake --preset debug -DSOLID_BUILD_PYTHON=ON -DSOLID_FRONTEND=gtk \
    -DPython_EXECUTABLE="$PWD/.venv/bin/python"
cmake --build --preset debug -j"$(nproc)"

ctest --test-dir build -N -LE window --show-only=json-v1 > build/ctest-tests.json
xvfb-run -a -s "-screen 0 1280x1024x24 -noreset" \
    ctest --preset debug -LE window -j"$(nproc)" --output-junit "$PWD/build/ctest-junit.xml"

python .github/ci/check_tests.py --profile gtk --policy .github/ci/test-policy.toml \
    --tests-json build/ctest-tests.json --junit build/ctest-junit.xml \
    --log build/Testing/Temporary/LastTest.log --summary build/gate-summary.md

run-clang-tidy -p build -j"$(nproc)" -quiet -warnings-as-errors='*' "^$PWD/libsolid/src/"
```

For Qt, use the `qt` image and replace `gtk` by `qt`. The last command is different, as the Qt
job checks the QML plugin instead of the library:

```sh
run-clang-tidy -p build -j"$(nproc)" -quiet -warnings-as-errors='*' \
    -header-filter='.*/src/qt/.*' "^$PWD/src/qt/plugin/"
```

Do not mount the sources read-write and `chown` them: with rootless podman, your own files would
change owner.

## Troubleshooting

| Message or symptom | Likely cause and fix |
| --- | --- |
| `required test is not registered` | A tool is missing from the image, or a CMake probe failed. Search the configure log for warnings. |
| `skip not in the allowlist` | A test did not run. Fix the cause; allow the skip only if CI really cannot run it. |
| `stale allowlist entry` | The skip no longer happens: remove the entry. |
| `clang-format` fails in CI but not locally | Different versions. Use the one in the image. |
| `uv sync --locked` says the lockfile needs to be updated | `pyproject.toml` changed without `uv.lock`: run `uv lock`. |
| `uv sync` says `.venv` is not a valid Python environment | The project keeps uv's cache in `.venv/uv-cache`, so the directory can exist before the environment does. Run `uv venv --allow-existing .venv` first. |
| `python.test_stubs` fails | The binding or nanobind changed: regenerate the stubs (see [Dependabot](#dependabot)). |
| A test fails only in CI | Download the `test-results-*` artifact: `LastTest.log` has the full output. Then [reproduce it in the image](#running-the-checks-on-your-machine). |
| A test times out only in the sanitizer job | Everything is much slower there. Check that the test does not wait for something that only happens on a fast machine. |
| The snapshot workflow cannot create its pull request | See [Repository settings](#repository-settings). |
| The snapshot pull request has no checks, or its run says `action_required` | Click **Approve workflows to run** on the pull request. |
| The release stops at `verify` | The tag and the version files disagree (see [Releases](#releases)). |

## Repository settings

- **Required:** **Settings → Actions → General → Allow GitHub Actions to create and approve pull
  requests.** Without it the weekly snapshot cannot open its pull request.
- **Recommended:** protect `main` and require the `ci-ok` check.

## What CI does not cover

- **The `window` tests**, which open real GTK and Qt windows. Run them in a graphical session
  before merging a change to rendering or to a frontend.
- **ThreadSanitizer.** Run it locally with `cmake --preset tsan`.
- **Real GPUs.** Everything is rendered in software.
- **Python versions other than the one in the image.**
- **Distributions other than Arch Linux.**
