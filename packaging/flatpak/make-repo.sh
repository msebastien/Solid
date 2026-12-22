#!/usr/bin/env bash
# Builds the site that GitHub Pages serves: a signed OSTree repository of the Flatpaks, with the
# .flatpakrepo and .flatpakref files that install from it.
#
#   make-repo.sh --version 0.1.0 --out site --key-id FINGERPRINT \
#     --bundle io.github.msebastien.Solid=dist/io.github.msebastien.Solid-0.1.0-x86_64.flatpak \
#     --bundle io.github.msebastien.Solid.Qt=dist/io.github.msebastien.Solid.Qt-0.1.0-x86_64.flatpak
#
# The bundles are the ones that sign-bundles.sh made: their commits are signed already, and
# importing them keeps the signatures. The repository starts empty each time and holds the
# latest release only. A bundle built in CI is a commit without a parent, so the former release
# would be unreachable and pruned anyway (flatpak build-update-repo --prune-depth does nothing
# for it). Nothing live is read, so nothing live can be lost; an older release stays available
# as the bundle attached to its GitHub release.
#
# Refuses to go back: the version of the site (version.txt) must not be newer than --version
# (--no-guard for a dry run). Fails above --max-size bytes, which is under the 1 GB that GitHub
# Pages accepts. Before it ends, installs both apps from the result with the checks of a real
# client, so that a wrong key or an unsigned commit stops here and not at the first user.
set -euo pipefail
# shellcheck source=common.sh
. "$(dirname "${BASH_SOURCE[0]}")/common.sh"

usage() {
    sed -n '2,/^set -euo/p' "${BASH_SOURCE[0]}" | sed '$d; s/^# \{0,1\}//' >&2
    exit 2
}

version='' out='' key_id=''
branch=stable gpg_home=${GNUPGHOME:-} public_key=$DEFAULT_PUBLIC_KEY url=$REPO_URL
guard=yes max_size=900000000
bundles=()
while [ $# -gt 0 ]; do
    case $1 in
    --version) version=${2:?}; shift ;;
    --branch) branch=${2:?}; shift ;;
    --out) out=${2:?}; shift ;;
    --key-id) key_id=${2:?}; shift ;;
    --gpg-homedir) gpg_home=${2:?}; shift ;;
    --public-key) public_key=${2:?}; shift ;;
    --url) url=${2:?}; shift ;;
    --max-size) max_size=${2:?}; shift ;;
    --no-guard) guard=no ;;
    --bundle) bundles+=("${2:?}"); shift ;;
    *) usage ;;
    esac
    shift
done
[ -n "$version" ] && [ -n "$out" ] && [ -n "$key_id" ] && [ -n "$gpg_home" ] && [ ${#bundles[@]} -gt 0 ] || usage
[[ $version =~ ^[0-9]+(\.[0-9]+)*$ ]] || die "the version $version is not numbers and dots"
url=${url%/}/

need flatpak ostree gpg curl base64 sha256sum sort du
check_signing_key "$gpg_home" "$key_id" "$public_key"

# Never publish an older release over a newer one: `stable` would go backwards for every user.
if [ "$guard" = yes ]; then
    live=$(mktemp)
    # Not from a cache: the Pages CDN keeps a file for about ten minutes.
    status=$(curl --silent --location --retry 3 --header 'Cache-Control: no-cache' --output "$live" \
        --write-out '%{http_code}' "${url}version.txt?t=$(date +%s)") ||
        die "cannot reach ${url}version.txt: not publishing over a site that cannot be read"
    case $status in
    200)
        previous=$(tr -d '[:space:]' <"$live")
        [[ $previous =~ ^[0-9]+(\.[0-9]+)*$ ]] || die "${url}version.txt holds \"$previous\""
        [ "$(printf '%s\n%s\n' "$previous" "$version" | sort -V | tail -n 1)" = "$version" ] ||
            die "the site is at $previous: refusing to publish the older $version over it"
        echo "the site is at $previous, publishing $version"
        ;;
    404) echo "no version.txt at ${url}: first publication" ;;
    *) die "${url}version.txt answered $status: not publishing over a site that cannot be read" ;;
    esac
    rm -f "$live"
fi

# An absolute path: the check below adds the repository as a file:// URL, which a relative path
# turns into a host name (and OSTree aborts).
existed=no
[ -e "$out" ] && existed=yes
mkdir -p "$out"
out=$(cd "$out" && pwd -P)

# The directory is emptied, so it must be one to empty: new, empty, or the output of an earlier
# run of this script (an OSTree repository that holds a version.txt). Not a directory that holds
# something else, and not one that contains the current directory, the home directory, this
# repository or a bundle: `--out ..`, `--out ~` or `--out dist` (where sign-bundles.sh wrote the
# bundles) would delete them.
inside() { case "$1/" in "$out"/*) return 0 ;; esac; return 1; }
if [ "$existed" = yes ] && [ -n "$(ls -A "$out")" ] && ! { [ -f "$out/config" ] && [ -f "$out/version.txt" ]; }; then
    die "--out $out is not empty and is not the output of an earlier run: refusing to empty it"
fi
for protected in / "$HOME" "$PWD" "$(cd "$here/../.." && pwd -P)"; do
    ! inside "$protected" || die "--out $out holds $protected: refusing to empty it"
done
for pair in "${bundles[@]}"; do
    file=${pair#*=}
    [ -f "$file" ] || die "no bundle at $file"
    ! inside "$(realpath "$file")" || die "--out $out holds the bundle $file: refusing to empty it"
done
rm -rf "$out"
mkdir -p "$out"
ostree --repo="$out" init --mode=archive-z2

ids=()
for pair in "${bundles[@]}"; do
    id=${pair%%=*}
    file=${pair#*=}
    flatpak build-import-bundle --no-update-summary --no-summary-index "$out" "$file"
    ostree --repo="$out" rev-parse "app/$id/x86_64/$branch" >/dev/null || die "$file holds no app/$id/x86_64/$branch"
    ids+=("$id")
done

# --prune: nothing but the latest commit of each ref (see the top of this file).
flatpak build-update-repo --gpg-sign="$key_id" --gpg-homedir="$gpg_home" --gpg-import="$public_key" \
    --title=Solid --comment="Solid, a 3D model viewer" --homepage="$HOMEPAGE" \
    --default-branch="$branch" --prune --prune-depth=0 "$out"
[ -s "$out/summary.sig" ] || die "the summary is not signed"

# What a user does: add the repository with the public key alone, then install from it.
check=$(mktemp -d)
trap 'rm -rf "$check"' EXIT
client "$check" remote-add --gpg-import="$public_key" check "file://$out"
for id in "${ids[@]}"; do
    client "$check" install -y --no-deps --no-related check "$id//$branch" >/dev/null
    echo "installed $id//$branch from the new repository"
done

# The files that the repository does not need and that Pages would only carry.
rm -rf "$out/tmp"
[ -z "$(find "$out" -type l -print -quit)" ] || die "the repository holds a symbolic link, which Pages refuses"

key_base64=$(base64 -w 0 <"$public_key")
fpr=$(fingerprint file "$public_key")
cp "$public_key" "$out/solid-flatpak.gpg"
echo "$version" >"$out/version.txt"

cat >"$out/solid.flatpakrepo" <<EOF
[Flatpak Repo]
Title=Solid
Url=$url
Homepage=$HOMEPAGE
Comment=Solid, a 3D model viewer
DefaultBranch=$branch
GPGKey=$key_base64
EOF

toolkit() {
    case $1 in
    *.Qt) echo "Qt6, KDE" ;;
    *) echo "GTK4, GNOME" ;;
    esac
}
for id in "${ids[@]}"; do
    cat >"$out/$id.flatpakref" <<EOF
[Flatpak Ref]
Title=Solid ($(toolkit "$id"))
Name=$id
Branch=$branch
Url=$url
SuggestRemoteName=solid
Homepage=$HOMEPAGE
IsRuntime=false
RuntimeRepo=$RUNTIME_REPO
GPGKey=$key_base64
EOF
done

{
    cat <<EOF
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Solid: Flatpak repository</title>
</head>
<body>
<h1>Solid</h1>
<p>A native 3D model viewer. This is its Flatpak repository, version $version. The sources, the
documentation and the releases are on <a href="$HOMEPAGE">GitHub</a>.</p>
<p>Install the application that fits your desktop:</p>
<ul>
EOF
    for id in "${ids[@]}"; do
        echo "<li>$(toolkit "$id"): <code>flatpak install --from ${url}$id.flatpakref</code></li>"
    done
    cat <<EOF
</ul>
<p>Or add the repository once, then install from it:</p>
<pre>flatpak remote-add --if-not-exists solid ${url}solid.flatpakrepo
$(for id in "${ids[@]}"; do echo "flatpak install solid $id"; done)</pre>
<p>The runtimes come from Flathub, which this second way expects to be configured
(<code>flatpak remote-add --if-not-exists flathub https://dl.flathub.org/repo/flathub.flatpakrepo</code>).
The <code>.flatpakref</code> files above name it themselves.</p>
<p>Every commit and the repository summary are signed. The key is
<a href="solid-flatpak.gpg">solid-flatpak.gpg</a>, fingerprint <code>$fpr</code>.</p>
</body>
</html>
EOF
} >"$out/index.html"

# -l: a file with several hard links counts each time, as it does in the archive that Pages gets.
size=$(du -sbl "$out" | cut -f1)
echo "the site weighs $size bytes (the limit here is $max_size, GitHub Pages stops at 1 GB)"
[ "$size" -le "$max_size" ] || die "the site is $size bytes, over $max_size: publish the bundles of the release only"
