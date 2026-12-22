#!/usr/bin/env bash
# Imports the private signing key of the repository into the GPG home $GNUPGHOME and checks that
# it is the committed public key. For a workflow of the flatpak-publish environment:
#
#   export GNUPGHOME="$RUNNER_TEMP/gnupg"
#   trap 'gpgconf --kill all; rm -rf "$GNUPGHOME"' EXIT
#   packaging/flatpak/import-key.sh
#
# The key comes from the environment (FLATPAK_GPG_PRIVATE_KEY, armored, and FLATPAK_GPG_KEY_ID,
# its fingerprint), and not from the command line, where a process list would show it. Run it first
# in a release, before the build: a missing or wrong secret would otherwise show after hours.
set -euo pipefail
# shellcheck source=common.sh
. "$(dirname "${BASH_SOURCE[0]}")/common.sh"

need gpg
: "${FLATPAK_GPG_PRIVATE_KEY:?the secret FLATPAK_GPG_PRIVATE_KEY is not set in the flatpak-publish environment}"
: "${FLATPAK_GPG_KEY_ID:?the secret FLATPAK_GPG_KEY_ID is not set in the flatpak-publish environment}"
: "${GNUPGHOME:?GNUPGHOME names the GPG home to import into}"

install -d -m 700 "$GNUPGHOME"
gpg --batch --import <<<"$FLATPAK_GPG_PRIVATE_KEY" 2>/dev/null ||
    die "FLATPAK_GPG_PRIVATE_KEY is not an OpenPGP private key (gpg --armor --export-secret-keys FINGERPRINT)"
check_signing_key "$GNUPGHOME" "$FLATPAK_GPG_KEY_ID" "$DEFAULT_PUBLIC_KEY"
# A key with a passphrase (or one that cannot sign) imports and matches, and fails only when the
# signing job runs, after the build. Sign for real, as that job will, with no prompt possible.
echo "signing test" | gpg --batch --pinentry-mode error --local-user "$FLATPAK_GPG_KEY_ID" --detach-sign >/dev/null 2>&1 ||
    die "the key $FLATPAK_GPG_KEY_ID cannot sign without a prompt: it has a passphrase, or no signing capability. Make one without (--passphrase '')"
echo "the signing key $(fingerprint file "$DEFAULT_PUBLIC_KEY") is in place"
