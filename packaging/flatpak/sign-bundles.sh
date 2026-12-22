#!/usr/bin/env bash
# Signs the bundles that the Flatpak build made, for a release:
#
#   sign-bundles.sh --version 0.1.0 --out dist --key-id FINGERPRINT \
#     --bundle io.github.msebastien.Solid=gtk/io.github.msebastien.Solid.flatpak \
#     --bundle io.github.msebastien.Solid.Qt=qt/io.github.msebastien.Solid.Qt.flatpak
#
# The build job holds no secret, so its bundles are not signed. A bundle that names a key cannot
# be installed unless the commit inside it is signed, so each one is imported into a scratch
# repository with the signature and bundled again, with the key and the URL of the repository.
# Each result is installed with the checks of a real client before it is kept.
#
# The files of --out are named ID-VERSION-x86_64.flatpak, with flatpak-SHA256SUMS next to them.
# The key comes from the GPG home (--gpg-homedir, or $GNUPGHOME) and must be the committed
# public key; --public-key, --url and --branch exist for tests and dry runs.
set -euo pipefail
# shellcheck source=common.sh
. "$(dirname "${BASH_SOURCE[0]}")/common.sh"

usage() {
    sed -n '2,/^set -euo/p' "${BASH_SOURCE[0]}" | sed '$d; s/^# \{0,1\}//' >&2
    exit 2
}

version='' out='' key_id=''
branch=stable gpg_home=${GNUPGHOME:-} public_key=$DEFAULT_PUBLIC_KEY url=$REPO_URL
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
    --bundle) bundles+=("${2:?}"); shift ;;
    *) usage ;;
    esac
    shift
done
[ -n "$version" ] && [ -n "$out" ] && [ -n "$key_id" ] && [ -n "$gpg_home" ] && [ ${#bundles[@]} -gt 0 ] || usage

need flatpak ostree gpg sha256sum
check_signing_key "$gpg_home" "$key_id" "$public_key"

mkdir -p "$out"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT

made=()
for pair in "${bundles[@]}"; do
    id=${pair%%=*}
    file=${pair#*=}
    [ -f "$file" ] || die "no bundle at $file"
    ref=app/$id/x86_64/$branch
    result=$id-$version-x86_64.flatpak

    ostree --repo="$work/$id" init --mode=archive-z2
    flatpak build-import-bundle --gpg-sign="$key_id" --gpg-homedir="$gpg_home" "$work/$id" "$file"
    ostree --repo="$work/$id" rev-parse "$ref" >/dev/null || die "$file holds no $ref"

    flatpak build-bundle "$work/$id" "$out/$result" "$id" "$branch" \
        --runtime-repo="$RUNTIME_REPO" --repo-url="$url" --gpg-keys="$public_key"

    # The public key alone must be enough to install it: that is all a user has.
    user_dir=$work/user-$id
    client "$user_dir" install --bundle --no-deps --no-related -y "$out/$result" >/dev/null
    installed=$(client "$user_dir" list --app --columns=application,branch)
    grep -q "^${id}[[:space:]]${branch}\$" <<<"$installed" || die "$result was installed, but not as $id//$branch"
    rm -rf "$user_dir"

    made+=("$result")
    echo "signed $result"
done

(cd "$out" && sha256sum "${made[@]}" >flatpak-SHA256SUMS)
