#!/bin/sh
# Builds one Flatpak of Solid from this working tree: ./build.sh gtk|qt [flatpak-builder options].
#
# The manifests take their sources from build-flatpak/source, which this script fills with what git
# knows: the tracked files and the untracked ones that are not ignored, as they are on disk now
# (uncommitted changes included, nothing from .gitignore: no build directory, no virtual
# environment). A `git` source cannot do that: flatpak-builder takes the default branch of a local
# repository for `master`, which this one does not have.
#
# Everything else goes to build-flatpak/ (ignored by git): the state and cache of flatpak-builder,
# the build directory of the frontend and the repository. The options after the frontend are passed
# to flatpak-builder, for example:
#
#   ./build.sh qt --user --install --install-deps-from=flathub
set -eu

usage() {
    echo "usage: $0 gtk|qt [flatpak-builder option...]" >&2
    exit 2
}

[ $# -ge 1 ] || usage
frontend=$1
shift
case $frontend in
    gtk) app_id=io.github.msebastien.Solid ;;
    qt) app_id=io.github.msebastien.Solid.Qt ;;
    *) usage ;;
esac

here=$(cd "$(dirname "$0")" && pwd)
root=$(cd "$here/../.." && pwd)
out=$root/build-flatpak

rm -rf "$out/source"
mkdir -p "$out/source"
# Listed first, so that a failure of git stops the script (sh has no pipefail). A file that is
# tracked but deleted on disk is skipped by tar, not an error.
(cd "$root" && git ls-files -z --cached --others --exclude-standard) > "$out/files.list"
tar -C "$root" --null --ignore-failed-read -T "$out/files.list" -cf - | tar -x -C "$out/source"

# --disable-rofiles-fuse: the read-only view of the cache that flatpak-builder mounts with FUSE
# fails where the user may not mount one (a sandboxed shell, a runner, a container). It only guards
# against a module that writes into the cache.
exec flatpak-builder --disable-rofiles-fuse --state-dir="$out/state" --force-clean \
    --repo="$out/repo" "$@" "$out/build-$frontend" "$here/$app_id.yml"
