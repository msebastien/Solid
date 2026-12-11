#!/usr/bin/env bash
# Checks the contents of an Arch package built from packaging/arch/ (job arch-package of
# nightly.yml). It can be run by hand on a package file:
#
#   check_arch_packages.sh contents <package file> [<build path that must not leak>...]
#   check_arch_packages.sh paths <package file>    # the installed files, one per line
#   check_arch_packages.sh pair <library package> <frontend package>
#
# `contents` fails unless the package holds only the files that it is meant to hold (the layout
# table of packaging/arch/README.md), holds the ones that make it work, installs nothing under
# usr/local, and names no build directory in any file, binaries (.pyc, .so) included. A frontend
# must depend on the library of its own version (see the PKGBUILDs). `pair` checks that the
# library that a frontend pins is the one that was built with it.
set -euo pipefail

appid=io.github.msebastien.Solid

die() {
    echo "error: $*" >&2
    exit 1
}

# The files of the package (no directories, no metadata of pacman), without the leading "./".
package_files() {
    local listing
    listing=$(bsdtar -tf "$1") || die "bsdtar cannot list $1"
    # grep exits 1 when nothing is left: the caller decides whether that is an error.
    # shellcheck disable=SC2001 # a here-string is the simplest way to feed sed
    sed 's|^\./||' <<< "$listing" | { grep -v -e '/$' -e '^\.' || [[ $? -eq 1 ]]; }
}

# The pkgver of a package file, without its pkgrel.
package_version() {
    local version
    version=$(bsdtar -xOf "$1" .PKGINFO | sed -n 's/^pkgver = //p')
    [[ -n $version ]] || die "$1 has no pkgver"
    echo "${version%-*}"
}

package_name() {
    bsdtar -xOf "$1" .PKGINFO | sed -n 's/^pkgname = //p'
}

check_contents() {
    local package=$1
    shift
    [[ -f $package ]] || die "no such package: $package"
    local name files file
    name=$(package_name "$package")
    files=$(package_files "$package")
    [[ -n $files ]] || die "$package holds no file"

    local -a allowed required
    case $name in
        solid-viewer-lib-git)
            allowed=('usr/lib/libsolid.so*' 'usr/include/solid/*' 'usr/lib/cmake/Solid/*'
                'usr/lib/pkgconfig/solid.pc')
            required=(usr/lib/libsolid.so.0 usr/include/solid/export.hpp usr/lib/pkgconfig/solid.pc
                usr/lib/cmake/Solid/SolidConfig.cmake)
            ;;
        solid-viewer-gtk-git | solid-viewer-qt-git)
            allowed=(usr/bin/solid "usr/lib/$appid/*" "usr/share/$appid/*"
                "usr/share/applications/$appid.desktop" "usr/share/metainfo/$appid.metainfo.xml"
                "usr/share/icons/hicolor/*/apps/$appid*.svg" 'usr/share/locale/*')
            required=(usr/bin/solid "usr/share/$appid/default-settings.json"
                "usr/share/applications/$appid.desktop" "usr/share/metainfo/$appid.metainfo.xml"
                "usr/share/icons/hicolor/scalable/apps/$appid.svg"
                "usr/lib/$appid/python/libsolid/__init__.py")
            if [[ $name == solid-viewer-gtk-git ]]; then
                required+=("usr/share/$appid/solid.gresource")
            else
                required+=("usr/lib/$appid/qml/Solid/Viewer/qmldir"
                    "usr/lib/$appid/qml/Solid/Viewer/libsolid_qt_viewer.so")
            fi
            ;;
        *) die "$package: unknown package '$name'" ;;
    esac
    allowed+=("usr/share/licenses/$name/LICENSE*")
    required+=("usr/share/licenses/$name/LICENSE")
    # nanobind is linked statically into the binding of the frontends.
    if [[ $name != solid-viewer-lib-git ]]; then
        required+=("usr/share/licenses/$name/LICENSE.nanobind")
    fi

    local pattern found
    while IFS= read -r file; do
        found=false
        for pattern in "${allowed[@]}"; do
            # shellcheck disable=SC2053 # the pattern is meant to be one
            if [[ $file == $pattern ]]; then
                found=true
                break
            fi
        done
        $found || die "$name holds an unexpected file: $file"
    done <<< "$files"
    for file in "${required[@]}"; do
        grep -qxF "$file" <<< "$files" || die "$name lacks $file"
    done
    echo "$name: $(wc -l <<< "$files") files, all expected"

    # The frontends are pinned to the library of their own version, and only to that one.
    if [[ $name != solid-viewer-lib-git ]]; then
        local info version
        info=$(bsdtar -xOf "$package" .PKGINFO)
        version=$(package_version "$package")
        grep -qxF "depend = solid-viewer-lib=$version" <<< "$info" \
            || die "$name does not depend on solid-viewer-lib=$version"
        if grep -qxF 'depend = solid-viewer-lib' <<< "$info"; then
            die "$name also depends on an unpinned solid-viewer-lib"
        fi
        echo "$name: pinned to solid-viewer-lib=$version"
    fi

    # What the package must not hold: nothing of this one is built for /usr/local.
    if grep -q '^usr/local/' <<< "$files"; then
        die "$name installs below usr/local"
    fi

    # The files as the package manager would write them: no build path in the text files, and no
    # build path in the run path of a library.
    local scratch
    scratch=$(mktemp -d)
    # EXIT, not RETURN: die() leaves the script, which a RETURN trap does not see.
    # shellcheck disable=SC2064 # the directory is known now
    trap "rm -rf '$scratch'" EXIT
    bsdtar -xf "$package" -C "$scratch"
    # .BUILDINFO records the build directory on purpose: it is not installed.
    rm -f "$scratch"/.PKGINFO "$scratch"/.BUILDINFO "$scratch"/.MTREE "$scratch"/.INSTALL
    local leaked path
    for path in "$@"; do
        [[ -n $path ]] || continue
        leaked=$(grep -rlaF -e "$path" "$scratch" || true)
        [[ -z $leaked ]] || die "$name names the build path $path in: $leaked"
    done
    local dynamic
    while IFS= read -r -d '' file; do
        file --brief --mime-type "$file" | grep -q 'application/x-\(sharedlib\|pie-executable\)' \
            || continue
        dynamic=$(readelf -d "$file" | grep -E 'R(UN)?PATH' || true)
        for path in "$@"; do
            [[ -n $path ]] || continue
            [[ $dynamic != *"$path"* ]] || die "$name: $file has a run path in $path: $dynamic"
        done
    done < <(find "$scratch" -type f -print0)
    echo "$name: no build path in the files"
}

# The frontend must pin exactly the version that the library package provides.
check_pair() {
    local library=$1 frontend=$2 provided pinned
    provided=$(bsdtar -xOf "$library" .PKGINFO | sed -n 's/^provides = solid-viewer-lib=//p')
    pinned=$(bsdtar -xOf "$frontend" .PKGINFO | sed -n 's/^depend = solid-viewer-lib=//p')
    [[ -n $provided && -n $pinned ]] || die "no solid-viewer-lib version in $library or $frontend"
    [[ $provided == "$pinned" ]] \
        || die "$(package_name "$frontend") needs solid-viewer-lib=$pinned, but $(package_name \
            "$library") is $provided: build both from the same commit"
    echo "$(package_name "$frontend") and $(package_name "$library") match ($pinned)"
}

case ${1:-} in
    pair)
        [[ $# -eq 3 ]] || die "usage: $0 pair <library package> <frontend package>"
        check_pair "$2" "$3"
        ;;
    contents)
        [[ $# -ge 2 ]] || die "usage: $0 contents <package file> [<build path>...]"
        shift
        check_contents "$@"
        ;;
    paths)
        [[ $# -eq 2 ]] || die "usage: $0 paths <package file>"
        package_files "$2"
        ;;
    *) die "usage: $0 contents|paths|pair <package file> ..." ;;
esac
