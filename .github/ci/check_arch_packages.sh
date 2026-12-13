#!/usr/bin/env bash
# Checks the contents of an Arch package built from packaging/arch/ (job arch-package of
# nightly.yml). It can be run by hand on a package file:
#
#   check_arch_packages.sh contents <package file> [<build path that must not leak>...]
#   check_arch_packages.sh translations <package file>  # only the translated desktop entry
#                                                         # and metainfo (part of `contents`)
#   check_arch_packages.sh paths <package file>          # the installed files, one per line
#
# `contents` fails unless the package holds only the files that it is meant to hold (the layout
# table of packaging/arch/README.md), holds the ones that make it work, installs nothing under
# usr/local, and names no build directory in any file, binaries (.pyc, .so) included. A frontend
# holds its own libsolid (the runtime library: no headers, CMake package or pkg-config file), and
# the binding must load that one: the package depends on no other package for it.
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

package_name() {
    bsdtar -xOf "$1" .PKGINFO | sed -n 's/^pkgname = //p'
}

# The desktop entry and the metainfo carry the translations of the language that the package ships
# (msgfmt --desktop and --xml at build time).
check_translations() {
    local package=$1 name desktop metainfo
    name=$(package_name "$package")
    # Read whole first: grep -q stops at its first match, and under pipefail a bsdtar that is
    # still writing would then fail the pipeline (SIGPIPE) for a correct package.
    desktop=$(bsdtar -xOf "$package" "usr/share/applications/$appid.desktop") \
        || die "$name holds no desktop entry"
    metainfo=$(bsdtar -xOf "$package" "usr/share/metainfo/$appid.metainfo.xml") \
        || die "$name holds no metainfo"
    grep -q '^Comment\[fr\]=' <<< "$desktop" \
        || die "$name: the desktop entry holds no French translation"
    grep -q 'xml:lang="fr"' <<< "$metainfo" \
        || die "$name: the metainfo holds no French translation"
    echo "$name: the desktop entry and the metainfo hold the French translation"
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
        solid-viewer-gtk-git | solid-viewer-qt-git)
            # libsolid.so.<N> (the SONAME link) and libsolid.so.<N>.<version>, not the unversioned
            # libsolid.so of the Development component: anything else is unexpected.
            allowed=(usr/bin/solid 'usr/lib/libsolid.so.[0-9]*' "usr/lib/$appid/*" "usr/share/$appid/*"
                "usr/share/applications/$appid.desktop" "usr/share/metainfo/$appid.metainfo.xml"
                "usr/share/icons/hicolor/*/apps/$appid*.svg" 'usr/share/locale/*')
            required=(usr/bin/solid "usr/share/$appid/default-settings.json"
                "usr/share/applications/$appid.desktop" "usr/share/metainfo/$appid.metainfo.xml"
                "usr/share/icons/hicolor/scalable/apps/$appid.svg"
                "usr/share/locale/fr/LC_MESSAGES/solid.mo"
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
    # nanobind is linked statically into the binding.
    required+=("usr/share/licenses/$name/LICENSE" "usr/share/licenses/$name/LICENSE.nanobind")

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
    check_translations "$package"

    # libsolid is in the package: exactly one SONAME link, and no dependency on a package or a
    # soname for it (makepkg would add libsolid.so=<N>-64 for a library that it finds elsewhere).
    local soname_file
    soname_file=$(grep -E '^usr/lib/libsolid\.so\.[0-9]+$' <<< "$files" || true)
    [[ -n $soname_file && $(wc -l <<< "$soname_file") -eq 1 ]] \
        || die "$name must hold exactly one usr/lib/libsolid.so.<N>, not: ${soname_file:-nothing}"
    local info
    info=$(bsdtar -xOf "$package" .PKGINFO)
    if grep -qE '^depend = (lib:)?libsolid\.so' <<< "$info"; then
        die "$name depends on a libsolid soname: $(grep -E '^depend = (lib:)?libsolid\.so' <<< "$info")"
    fi
    echo "$name: holds ${soname_file#usr/lib/}, and depends on no other libsolid"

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

    # The binding (and the Qt plugin) must load the library of the package: its SONAME is the file
    # that the package holds, and they need that SONAME.
    local library="$scratch/${soname_file}" soname binding needed
    readelf -d "$library" > /dev/null || die "$name: cannot read the library $soname_file"
    soname=$(readelf -d "$library" | sed -n 's/.*(SONAME).*\[\(.*\)\]/\1/p')
    [[ $soname == "$(basename "$soname_file")" ]] \
        || die "$name: $soname_file has the SONAME '$soname'"
    local -a bindings=()
    while IFS= read -r -d '' binding; do
        bindings+=("$binding")
    done < <(find "$scratch/usr/lib/$appid" -type f \( -name '_core*.so' -o -name 'libsolid_qt_viewer.so' \) -print0)
    [[ ${#bindings[@]} -ge 1 ]] || die "$name holds no binding to check"
    for binding in "${bindings[@]}"; do
        needed=$(readelf -d "$binding" | sed -n 's/.*(NEEDED).*\[\(.*\)\]/\1/p')
        grep -qxF "$soname" <<< "$needed" \
            || die "$name: ${binding#"$scratch"/} does not need $soname (it needs: $(tr '\n' ' ' <<< "$needed"))"
    done
    echo "$name: ${#bindings[@]} binding(s) need $soname, which the package holds"
}

case ${1:-} in
    contents)
        [[ $# -ge 2 ]] || die "usage: $0 contents <package file> [<build path>...]"
        shift
        check_contents "$@"
        ;;
    translations)
        [[ $# -eq 2 ]] || die "usage: $0 translations <package file>"
        [[ -f $2 ]] || die "no such package: $2"
        check_translations "$2"
        ;;
    paths)
        [[ $# -eq 2 ]] || die "usage: $0 paths <package file>"
        package_files "$2"
        ;;
    *) die "usage: $0 contents|translations|paths <package file> ..." ;;
esac
