#!/bin/sh
# Fails if a library bundled in /app exports the symbols of a compression library:
#
#   packaging/flatpak/check-exports.sh build-flatpak/build-qt/files/lib
#
# A bundled copy of zstd, lz4 or zlib (c-blosc has one, unless it is built against the runtime's)
# is picked by the dynamic linker for the calls that the runtime's own libraries make to their
# public functions, mixes two versions in one call and corrupts the heap: Mesa's shader cache
# died in the runtime's libzstd with "free(): invalid size". A bundled library must link the
# runtime's compression libraries and export none of theirs.
#
# libvtklz4 and libvtklzma are allowed: VTK prefixes most of their symbols, and the few that it
# leaves bare (LZ4_loadDictSlow, lzma_filters_free, ...) are not called by anything else.
set -eu

lib_dir=${1:?usage: check-exports.sh LIB_DIR}
command -v nm >/dev/null || { echo "check-exports: nm is not installed" >&2; exit 1; }
status=0
scanned=0
# Only the libraries of LIB_DIR itself: the plugins in its subfolders (lib/usd) are not looked at.
for lib in "$lib_dir"/*.so*; do
    [ -e "$lib" ] || continue
    [ -L "$lib" ] && continue
    scanned=$((scanned + 1))
    case $(basename "$lib") in libvtklz4.* | libvtklzma.*) continue ;; esac
    count=$(nm -D --defined-only "$lib" 2>/dev/null |
        grep -cE ' [TWi] (ZSTD_|ZSTDMT_|HUF_|FSE_|LZ4_|LZ4F_|BZ2_|lzma_|inflate|deflate|crc32|adler32|zlibVersion)' || true)
    if [ "$count" -gt 0 ]; then
        echo "check-exports: $(basename "$lib") exports $count compression symbols" >&2
        status=1
    fi
done
if [ "$scanned" -eq 0 ]; then
    echo "check-exports: no shared library in $lib_dir" >&2
    exit 1
fi
[ "$status" -eq 0 ] && echo "check-exports: $scanned libraries, none exports compression symbols"
exit "$status"
