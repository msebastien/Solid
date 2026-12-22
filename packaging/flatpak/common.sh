# shellcheck shell=bash
# Sourced by sign-bundles.sh and make-repo.sh: the configuration of the repository and the
# checks of the signing key that both need.

here=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
# shellcheck source=repo.conf
. "$here/repo.conf"

# The public key of the repository, committed (in binary: `gpg --export KEY_ID`). Clients check
# every commit and the summary against it; the .flatpakref and .flatpakrepo files embed it.
# shellcheck disable=SC2034 # used by the scripts that source this file
DEFAULT_PUBLIC_KEY=$here/solid-flatpak.gpg

die() {
    echo "error: $*" >&2
    exit 1
}

need() {
    local tool
    for tool in "$@"; do
        command -v "$tool" >/dev/null || die "$tool is not installed"
    done
}

# The keys of a file, in the colon format of gpg. In an empty scratch GPG home and without its
# options file: a read of a file must not create or read the ~/.gnupg of whoever runs this.
show_keys() {
    local scratch
    scratch=$(mktemp -d)
    gpg --batch --no-options --homedir "$scratch" --show-keys --with-colons "$1" 2>/dev/null || true
    rm -rf "$scratch"
}

# The fingerprint of the first key of a file or of a GPG home, which is its primary key.
# $1: "file" or "secret"; $2: the file, or the GPG home; $3: the key id (a "secret" lookup).
fingerprint() {
    case $1 in
    file) show_keys "$2" ;;
    secret) gpg --batch --homedir "$2" --list-secret-keys --with-colons "$3" ;;
    esac 2>/dev/null | awk -F: '$1 == "fpr" && !seen { print $10; seen = 1 }' || true
}

# Fails unless the GPG home holds the secret key $2 and that key is the committed public key $3:
# a repository signed with another key would be refused by every client, and only after release.
check_signing_key() {
    local home=$1 id=$2 public_key=$3 public secret
    [ -s "$public_key" ] || die "no public key at $public_key: create the dedicated signing key and commit its binary export (packaging/flatpak/README.md, \"Publishing\")"
    # This file is copied onto the public site and into every .flatpakref: it must be the public
    # key. A private key here would be published, and must be revoked.
    ! grep -aq -e '-----BEGIN [A-Z ]*PRIVATE KEY' "$public_key" ||
        die "$public_key holds a PRIVATE key: never commit or publish it, and revoke it. Commit the public key (gpg --export KEY_ID)"
    [ "$(head -c 5 "$public_key")" != "-----" ] || die "$public_key is armored: export it in binary (gpg --export KEY_ID, without --armor)"
    public=$(fingerprint file "$public_key")
    [ -n "$public" ] || die "$public_key is not an OpenPGP key: export it in binary, not armored (gpg --export KEY_ID)"
    ! show_keys "$public_key" | awk -F: '$1 == "sec" || $1 == "ssb" { found = 1 } END { exit !found }' ||
        die "$public_key holds a PRIVATE key: never commit or publish it, and revoke it. Commit the public key (gpg --export KEY_ID)"
    secret=$(fingerprint secret "$home" "$id")
    [ -n "$secret" ] || die "the GPG home $home has no secret key $id"
    [ "$secret" = "$public" ] || die "the secret key $secret is not the committed public key $public"
}

# Installs a bundle or a ref of a repository with the signature checks of a real client, in a
# throwaway Flatpak user directory. $1: the directory to use; the others: arguments of `flatpak`.
client() {
    local user_dir=$1
    shift
    FLATPAK_USER_DIR=$user_dir flatpak --user "$@"
}
