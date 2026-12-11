#!/usr/bin/env bash
# Builds the Arch packages of this directory in a throwaway Arch Linux container, which is a clean
# chroot: it holds base-devel and nothing else, so a package builds only if its depends and
# makedepends are complete. The container is discarded afterwards; nothing is installed on this
# machine, and nothing is written to the repository.
#
#   clean-build.sh [--local] [--disable-sandbox] [all|gtk|qt|lib]
#
#   all|gtk|qt|lib    what to build and check (default: all). The library is always built
#                     first, since the frontends depend on it.
#   --local           build the commit that is checked out here (HEAD of this repository, without
#                     uncommitted changes) instead of the main branch on GitHub.
#   --disable-sandbox set DisableSandbox in the pacman.conf of the container: for rootless podman
#                     on a kernel where pacman's download sandbox (Landlock, seccomp) fails.
#
# For each package: makepkg -s, namcap (its errors fail the build), install, and for a frontend
# `solid --help` and removal (the two frontends conflict).
# Needs podman (or docker) and network access: the first run pulls the Arch image and downloads
# the toolkits of the frontends, roughly a gigabyte.
set -euo pipefail

image=docker.io/library/archlinux:base-devel
here=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)

die() {
    echo "error: $*" >&2
    exit 1
}

local_source=0
disable_sandbox=0
target=all
for argument in "$@"; do
    case $argument in
        --local) local_source=1 ;;
        --disable-sandbox) disable_sandbox=1 ;;
        all | gtk | qt | lib) target=$argument ;;
        -h | --help)
            sed -n '2,/^set -/p' "${BASH_SOURCE[0]}" | sed '$d; s/^# \{0,1\}//'
            exit 0
            ;;
        *) die "unknown argument '$argument' (see --help)" ;;
    esac
done

if command -v podman > /dev/null; then
    engine=podman
elif command -v docker > /dev/null; then
    engine=docker
else
    die "neither podman nor docker is installed"
fi

frontends=""
case $target in
    all) frontends="gtk qt" ;;
    gtk | qt) frontends=$target ;;
esac

# --local: the repository is mounted read-only, and the PKGBUILDs clone it instead of GitHub.
commit=""
mounts=(-v "$here:/pkgbuilds:ro")
if ((local_source)); then
    repository=$(git -C "$here" rev-parse --show-toplevel)
    commit=$(git -C "$here" rev-parse HEAD)
    mounts+=(-v "$repository:/repository:ro")
    echo "Building the commit $commit of $repository"
else
    echo "Building the main branch of the GitHub repository"
fi

# The script of the container, given as an argument: read from its standard input, it could be
# consumed by the commands that it runs.
read -r -d '' container_script << 'CONTAINER' || true
if [[ $DISABLE_SANDBOX == 1 ]]; then
    sed -i '/^\[options\]/a DisableSandbox' /etc/pacman.conf
fi
pacman -Syu --noconfirm sudo namcap
# makepkg refuses to run as root, and -s installs the dependencies with sudo.
useradd --create-home builder
echo 'builder ALL=(ALL) NOPASSWD: ALL' > /etc/sudoers.d/builder
# The repository mounted by --local belongs to another user, as far as git can tell.
git config --system --add safe.directory '*' 2> /dev/null || true

# build <package>: makepkg -s in a copy of the directory, as builder. With --local, the source is
# the mounted repository at the commit that was checked out.
build() {
    cp -r "/pkgbuilds/$1" "/home/builder/$1"
    if [[ -n $COMMIT ]]; then
        sed -i "s|git+https://github.com/msebastien/Solid.git|git+file:///repository#commit=$COMMIT|" \
            "/home/builder/$1/PKGBUILD"
        grep -q '#commit=' "/home/builder/$1/PKGBUILD"
    fi
    chown -R builder: "/home/builder/$1"
    runuser -u builder -- bash -eu -o pipefail -c "cd ~/$1 && makepkg -sf --noconfirm"
    # namcap exits 0 whatever it finds: its errors are the lines with " E: ".
    local package
    package=$(ls /home/builder/$1/$1-[0-9]*-x86_64.pkg.tar.zst)
    local report
    report=$(namcap "/home/builder/$1/PKGBUILD" "$package" 2>&1)
    echo "$report"
    if grep -q ' E: ' <<< "$report"; then
        echo "error: namcap found errors in $1" >&2
        exit 1
    fi
    pacman -U --noconfirm "$package"
}

build solid-viewer-lib-git
for frontend in $FRONTENDS; do
    build "solid-viewer-$frontend-git"
    runuser -u builder -- solid --help > /dev/null
    echo "solid-viewer-$frontend-git: built, installed, and solid --help works"
    pacman -R --noconfirm "solid-viewer-$frontend-git"
done
echo "Clean build: OK (the library${FRONTENDS:+ and: $FRONTENDS})"
CONTAINER

"$engine" run --rm "${mounts[@]}" \
    -e "FRONTENDS=$frontends" -e "COMMIT=$commit" -e "DISABLE_SANDBOX=$disable_sandbox" \
    "$image" bash -eu -o pipefail -c "$container_script"
