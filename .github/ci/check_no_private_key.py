"""Fails if a tracked file holds a private key.

The repository is public and ``packaging/flatpak/solid-flatpak.gpg`` is committed on purpose: it
is the **public** key that every Flatpak installation checks signatures against. Its private
half lives in a GitHub environment secret and nowhere else. ``gpg --export`` writes the first and
``gpg --export-secret-keys`` the second, and a slip would publish a key that can sign updates for
every user, so a pull request that adds one fails here.

Three things are looked for in each tracked file (the first MiB of it):

* the header that armored private keys of OpenPGP, X.509 and SSH start with;
* the S-expression that a key file of gpg-agent holds (``private-keys-v1.d/*.key``);
* in a file that is named like a binary key (``.gpg``, ``.pgp``, ``.key``) or is small, whatever
  its name, a first OpenPGP packet that is a secret key or a secret subkey, with the version byte
  that such a packet has next (a binary export of ``gpg --export-secret-keys`` can be saved under
  any name). A large file with another name is not read as a key: its first byte could be any.

Only the final tree is read: a key that a pull request adds and removes again stays in its
history, and the key is then to be revoked, not hidden.

Exit status: 0 nothing found, 1 a private key was found, 2 the list of files could not be read.
"""

import argparse
import logging
import re
import subprocess
import sys
from collections.abc import Sequence
from pathlib import Path

LOG = logging.getLogger("check_no_private_key")

# The first MiB tells: a key is a few KB, and a large file is not read for nothing.
READ_LIMIT = 1 << 20

# The line that opens an armored private key, whatever the kind: PGP, RSA, EC, OpenSSH, PKCS#8.
ARMORED_PRIVATE_KEY = re.compile(rb"-----BEGIN [A-Z ]*PRIVATE KEY")

# An S-expression that opens with private-key, as a key file of gpg-agent does, in its readable
# form or in its canonical one (the name then has a length in front of it).
AGENT_PRIVATE_KEY = re.compile(rb"\((?:\d+:)?(?:protected-|shadowed-)?private-key")

# A binary key is a few hundred bytes, and a file of this size or less is looked at by its content.
SMALL_FILE = 1 << 16

# The version byte of a key packet (RFC 4880 and RFC 9580).
KEY_VERSIONS = frozenset({3, 4, 5, 6})

BINARY_KEY_SUFFIXES = frozenset({".gpg", ".pgp", ".key"})

# RFC 4880 section 4.3: the tags of a secret-key packet and of a secret-subkey packet.
SECRET_KEY_TAGS = frozenset({5, 7})


def openpgp_packet_tag(first_byte: int) -> int | None:
    """Gives the tag of the OpenPGP packet that starts with a byte, or None if it is not one.

    Args:
        first_byte: The first byte of the file.

    Returns:
        The packet tag (RFC 4880 section 4.2), for the old and the new packet format.
    """
    if not first_byte & 0x80:
        return None
    if first_byte & 0x40:  # the new format: the tag is the low six bits
        return first_byte & 0x3F
    return (first_byte >> 2) & 0x0F  # the old format: bits 5 to 2


def packet_header_length(head: bytes) -> int | None:
    """Gives the length of the header of the OpenPGP packet that starts a buffer.

    Args:
        head: The first bytes of the file.

    Returns:
        The number of bytes before the body of the packet (RFC 4880 section 4.2), or None if the
        buffer does not start with a packet.
    """
    if not head or not head[0] & 0x80:
        return None
    if head[0] & 0x40:  # the new format: one, two or five bytes of length after the tag
        if len(head) < 2:
            return None
        first = head[1]
        if first < 192 or 224 <= first < 255:
            return 2
        return 3 if first < 224 else 6
    length_type = head[0] & 0x03  # the old format: 1, 2 or 4 bytes of length, or none
    return 1 + (1, 2, 4, 0)[length_type]


def is_secret_key_packet(head: bytes) -> bool:
    """Says whether a buffer starts with a secret-key or a secret-subkey packet.

    Args:
        head: The first bytes of the file.

    Returns:
        True if the tag is that of a secret key and the byte after the header is a key version.
    """
    tag = openpgp_packet_tag(head[0]) if head else None
    header = packet_header_length(head)
    if tag not in SECRET_KEY_TAGS or header is None or len(head) <= header:
        return False
    return head[header] in KEY_VERSIONS


def private_key_in(path: Path) -> str | None:
    """Says whether a file holds a private key.

    Args:
        path: The file to read (a directory or an unreadable file holds nothing).

    Returns:
        What was found, or None.
    """
    try:
        with path.open("rb") as stream:
            head = stream.read(READ_LIMIT)
    except OSError:
        return None
    if ARMORED_PRIVATE_KEY.search(head):
        return "the header of an armored private key"
    if AGENT_PRIVATE_KEY.search(head):
        return "the private key of a gpg-agent key file"
    if path.suffix.lower() in BINARY_KEY_SUFFIXES or len(head) <= SMALL_FILE:
        if is_secret_key_packet(head):
            return "an OpenPGP secret key packet"
    return None


def find_private_keys(root: Path, names: Sequence[str]) -> list[str]:
    """Looks for private keys in the given files.

    Args:
        root: The directory that the names are relative to.
        names: The paths of the files to read, as ``git ls-files`` writes them.

    Returns:
        One line per file that holds a private key.
    """
    found: list[str] = []
    for name in names:
        what = private_key_in(root / name)
        if what is not None:
            found.append(f"{name}: {what}")
    return found


def tracked_files(root: Path) -> list[str]:
    """Lists the files that git tracks.

    Args:
        root: The repository.

    Returns:
        Their paths relative to the root.

    Raises:
        OSError: If git cannot run.
        subprocess.CalledProcessError: If it fails.
    """
    listing = subprocess.run(
        ["git", "-C", str(root), "ls-files", "-z"], check=True, capture_output=True
    ).stdout
    return [name.decode("utf-8", "surrogateescape") for name in listing.split(b"\0") if name]


def main(argv: Sequence[str] | None = None) -> int:
    """Runs the check.

    Args:
        argv: The command line, without the program name.

    Returns:
        The exit status.
    """
    parser = argparse.ArgumentParser(description=__doc__.split("\n", maxsplit=1)[0])
    parser.add_argument(
        "--root", type=Path, default=Path.cwd(), help="the repository (default: here)"
    )
    args = parser.parse_args(argv)
    logging.basicConfig(format="%(levelname)s: %(message)s", level=logging.INFO)
    try:
        names = tracked_files(args.root)
    except (OSError, subprocess.CalledProcessError) as error:
        LOG.error("cannot list the files of %s: %s", args.root, error)
        return 2
    found = find_private_keys(args.root, names)
    for line in found:
        LOG.error("%s", line)
    if found:
        LOG.error(
            "A private key must not be committed (the repository is public). Remove it, and "
            "revoke it: it stays in the history. A signing key is a GitHub secret; only its "
            "public half (gpg --export, in binary) is committed."
        )
        return 1
    LOG.info("no private key among the %d tracked files", len(names))
    return 0


if __name__ == "__main__":
    sys.exit(main())
