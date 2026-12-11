#!/usr/bin/env bash
# Builds and checks one Arch package of packaging/arch/ (job arch-package of nightly.yml).
#
#   build_arch_package.sh <package>            as the ci user: makepkg, from this commit
#   build_arch_package.sh --check <package>    as root: namcap, contents, install, start, remove
#   build_arch_package.sh --remove <package>   as root: remove, and check that nothing is left
#
# <package> is a directory of packaging/arch/ (solid-viewer-lib-git, solid-viewer-gtk-git or
# solid-viewer-qt-git). The library is installed by --check and stays until --remove, because the
# frontends depend on it; a frontend is removed again at the end of its --check.
# Everything is written below $GITHUB_WORKSPACE/.ci/arch.
set -euo pipefail

appid=io.github.msebastien.Solid
here=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
root=${GITHUB_WORKSPACE:?GITHUB_WORKSPACE is not set}
out="$root/.ci/arch"

die() {
    echo "error: $*" >&2
    exit 1
}

# The package file that a build wrote. Not the -debug package, whose name has "-debug" before the
# version.
package_file() {
    local -a files=("$out/pkg/$1"-[0-9]*-x86_64.pkg.tar.zst)
    [[ ${#files[@]} -eq 1 && -f ${files[0]} ]] || die "expected one package file of $1 in $out/pkg"
    echo "${files[0]}"
}

# namcap prints its findings, which are errors when a line holds " E: ". Warnings do not fail.
run_namcap() {
    local report
    command -v namcap > /dev/null || die "namcap is not installed"
    # namcap exits 0 whatever it finds: a crash shows as a traceback.
    report=$(namcap "$@" 2>&1) || die "namcap failed on: $*"
    echo "$report"
    if grep -q 'Traceback' <<< "$report"; then
        die "namcap crashed on: $*"
    fi
    if grep -q ' E: ' <<< "$report"; then
        die "namcap found errors in: $*"
    fi
}

# Fails if a file of the package is still installed.
check_removed() {
    local package=$1 listing path
    # Not a process substitution: its failure would end the loop silently, as an empty list.
    listing=$("$here/check_arch_packages.sh" paths "$package")
    [[ -n $listing ]] || die "no file listed for $package"
    while IFS= read -r path; do
        if [[ -e /$path || -L /$path ]]; then
            die "/$path is still there after the removal"
        fi
    done <<< "$listing"
}

# A library of another version must not replace the installed one while a frontend is installed:
# pacman has to refuse it, because the frontend is pinned to the version it was built with.
check_pin_enforced() {
    local library
    library=$(package_file solid-viewer-lib-git)
    local scratch other output
    scratch=$(mktemp -d)
    bsdtar -xf "$library" -C "$scratch"
    sed -i 's/^pkgver = .*/pkgver = 0.0.0.r1.gaaaaaaa-1/; s/^provides = solid-viewer-lib=.*/provides = solid-viewer-lib=0.0.0.r1.gaaaaaaa/' \
        "$scratch/.PKGINFO"
    other="$scratch.pkg.tar.zst"
    (cd "$scratch" && bsdtar -cf "$other" --zstd .PKGINFO usr)
    if output=$(LC_ALL=C pacman -U --noconfirm "$other" 2>&1); then
        die "pacman replaced the library under an installed frontend: $output"
    fi
    grep -q "breaks dependency 'solid-viewer-lib=" <<< "$output" \
        || die "pacman refused the library, but not for its version: $output"
    rm -rf "$scratch" "$other"
    echo "pacman refuses a library of another version under the frontend"
}

build() {
    local name=$1
    local dir="$out/$name"
    [[ -f $root/packaging/arch/$name/PKGBUILD ]] || die "no packaging/arch/$name/PKGBUILD"
    rm -rf "$dir"
    mkdir -p "$dir" "$out/pkg" "$out/srcdest" "$out/build"
    # The PKGBUILD of the AUR names GitHub: here the sources are this very commit.
    local commit=${GITHUB_SHA:-$(git -C "$root" rev-parse HEAD)}
    sed "s|git+https://github.com/msebastien/Solid.git|git+file://$root#commit=$commit|" \
        "$root/packaging/arch/$name/PKGBUILD" > "$dir/PKGBUILD"
    grep -q "git+file://$root#commit=$commit" "$dir/PKGBUILD" \
        || die "the source of $name was not redirected to this checkout"
    export CMAKE_BUILD_PARALLEL_LEVEL
    CMAKE_BUILD_PARALLEL_LEVEL=$(nproc)
    # The dependencies are installed already: without -s, makepkg only checks them.
    (cd "$dir" && BUILDDIR="$out/build" PKGDEST="$out/pkg" SRCDEST="$out/srcdest" \
        makepkg -f --noconfirm)
    package_file "$name" > /dev/null
}

check() {
    local name=$1
    local package
    package=$(package_file "$name")
    run_namcap "$out/$name/PKGBUILD" "$package"
    "$here/check_arch_packages.sh" contents "$package" "$root" "$out"
    if [[ $name != solid-viewer-lib-git ]]; then
        "$here/check_arch_packages.sh" pair "$(package_file solid-viewer-lib-git)" "$package"
    fi
    pacman -U --noconfirm "$package"
    pacman -Qkk "$name"
    # Every installed library and extension must find its libraries.
    local file
    while IFS= read -r file; do
        [[ -f /$file && ! -L /$file ]] || continue
        file --brief --mime-type "/$file" | grep -q 'application/x-\(sharedlib\|pie-executable\)' \
            || continue
        if ldd "/$file" | grep -q 'not found'; then
            ldd "/$file" >&2
            die "/$file has unresolved libraries"
        fi
    done <<< "$("$here/check_arch_packages.sh" paths "$package")"

    if [[ $name == solid-viewer-lib-git ]]; then
        pkg-config --exists solid
        echo "pkg-config finds solid $(pkg-config --modversion solid)"
        return
    fi

    # A frontend, started as the ci user. Without a display: --help, and the imports that the
    # launcher's PYTHONPATH makes possible (libsolid loads libf3d and needs the tunable).
    pacman -Qkk solid-viewer-lib-git
    runuser -u ci -- /usr/bin/solid --help > /dev/null
    runuser -u ci -- env "PYTHONPATH=/usr/lib/$appid/python:/usr/share/$appid/python" \
        /usr/bin/python3 -P -c 'import libsolid, solid_common; print("libsolid", libsolid.__file__)'
    desktop-file-validate "/usr/share/applications/$appid.desktop"
    appstreamcli validate --no-net "/usr/share/metainfo/$appid.metainfo.xml"
    # The launcher that the desktop entry starts is the installed one.
    grep -q '^Exec=/usr/bin/solid' "/usr/share/applications/$appid.desktop" \
        || die "the desktop entry does not start /usr/bin/solid"

    check_pin_enforced
    pacman -R --noconfirm "$name"
    check_removed "$package"
    for directory in "/usr/lib/$appid" "/usr/share/$appid"; do
        [[ ! -e $directory ]] || die "$directory is still there after the removal"
    done
    echo "$name: installed, started and removed"
}

remove() {
    local name=$1
    local package
    package=$(package_file "$name")
    pacman -R --noconfirm "$name"
    check_removed "$package"
    echo "$name: removed"
}

mode=build
if [[ ${1:-} == --check || ${1:-} == --remove ]]; then
    mode=${1#--}
    shift
fi
[[ $# -eq 1 ]] || die "usage: $0 [--check|--remove] <package>"
"$mode" "$1"
