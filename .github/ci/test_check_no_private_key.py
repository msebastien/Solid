"""Tests of the check that no private key is committed. The keys are made of bytes, not of gpg."""

import subprocess
from pathlib import Path

import pytest

import check_no_private_key as check

# Built in two parts: the line itself would make this file fail the check that it tests.
ARMORED = "-----BEGIN " + "PGP PRIVATE KEY BLOCK-----\n\nlQVYBGP...\n"
ARMORED_PUBLIC = "-----BEGIN PGP PUBLIC KEY BLOCK-----\n\nmDMEY...\n"

# The first byte of an OpenPGP packet: 1, a bit for the format, then the tag.
OLD_SECRET_KEY = 0x95  # old format, tag 5, one length byte
OLD_PUBLIC_KEY = 0x99  # old format, tag 6, two length bytes
OLD_SECRET_SUBKEY = 0x9D  # old format, tag 7
NEW_SECRET_KEY = 0xC5  # new format, tag 5
NEW_PUBLIC_KEY = 0xC6  # new format, tag 6
NEW_SECRET_SUBKEY = 0xC7  # new format, tag 7


@pytest.mark.parametrize(
    ("first_byte", "tag"),
    [
        (OLD_SECRET_KEY, 5),
        (OLD_PUBLIC_KEY, 6),
        (OLD_SECRET_SUBKEY, 7),
        (NEW_SECRET_KEY, 5),
        (NEW_PUBLIC_KEY, 6),
        (NEW_SECRET_SUBKEY, 7),
    ],
)
def test_packet_tag(first_byte: int, tag: int) -> None:
    assert check.openpgp_packet_tag(first_byte) == tag


@pytest.mark.parametrize("first_byte", [0x00, ord("-"), ord("#"), 0x7F])
def test_a_byte_that_starts_no_packet_has_no_tag(first_byte: int) -> None:
    assert check.openpgp_packet_tag(first_byte) is None


def packet(first_byte: int, version: int = 4, length: int = 40) -> bytes:
    """A key packet as gpg does: the header that its first byte announces, a version, a body."""
    if first_byte & 0x40:  # the new format, a one-byte length
        header = bytes([first_byte, length])
    else:  # the old format: the length type is in the low two bits
        header = bytes([first_byte]) + length.to_bytes((1, 2, 4, 0)[first_byte & 3], "big")
    return header + bytes([version]) + b"\x01" * length


@pytest.mark.parametrize(
    "first_byte", [OLD_SECRET_KEY, NEW_SECRET_KEY, OLD_SECRET_SUBKEY, NEW_SECRET_SUBKEY]
)
@pytest.mark.parametrize("name", ["solid-flatpak.gpg", "secret.asc", "backup", "key.gpg.bak"])
def test_a_binary_secret_key_is_found_whatever_the_name(
    tmp_path: Path, first_byte: int, name: str
) -> None:
    key = tmp_path / name
    key.write_bytes(packet(first_byte))
    assert check.private_key_in(key) == "an OpenPGP secret key packet"


@pytest.mark.parametrize("first_byte", [OLD_PUBLIC_KEY, NEW_PUBLIC_KEY])
def test_a_binary_public_key_passes(tmp_path: Path, first_byte: int) -> None:
    key = tmp_path / "solid-flatpak.gpg"
    key.write_bytes(packet(first_byte))
    assert check.private_key_in(key) is None


def test_a_file_that_starts_like_a_secret_key_without_its_version_byte_passes(
    tmp_path: Path,
) -> None:
    # The magic number of a big-endian GNU .mo file starts with 0x95, a secret-key tag.
    mo = tmp_path / "solid.mo"
    mo.write_bytes(bytes([0x95, 0x04, 0x12, 0xDE]) + b"\x00" * 40)
    assert check.private_key_in(mo) is None


def test_a_large_file_that_is_not_named_like_a_key_is_not_read_as_one(tmp_path: Path) -> None:
    big = tmp_path / "data.bin"
    big.write_bytes(packet(NEW_SECRET_KEY) + b"\x00" * (check.SMALL_FILE + 1))
    assert check.private_key_in(big) is None


def test_a_large_file_named_like_a_key_is_read_as_one(tmp_path: Path) -> None:
    big = tmp_path / "ring.gpg"
    big.write_bytes(packet(NEW_SECRET_KEY) + b"\x00" * (check.SMALL_FILE + 1))
    assert check.private_key_in(big) == "an OpenPGP secret key packet"


def test_the_suffix_is_not_case_sensitive(tmp_path: Path) -> None:
    key = tmp_path / "KEY.GPG"
    key.write_bytes(packet(NEW_SECRET_KEY) + b"\x00" * (check.SMALL_FILE + 1))
    assert check.private_key_in(key) is not None


@pytest.mark.parametrize(
    "content",
    [
        b"(11:private" + b"-key(3:rsa(1:n1:x)))",
        b"Description: a key\nKey: (private" + b"-key (ecc (curve Ed25519)))\n",
        b"(21:protected-private" + b"-key(3:rsa))",
        b"(20:shadowed-private" + b"-key(3:rsa))",
    ],
)
def test_a_key_file_of_gpg_agent_is_found(tmp_path: Path, content: bytes) -> None:
    key = tmp_path / "ABCDEF.key"
    key.write_bytes(content)
    assert check.private_key_in(key) == "the private key of a gpg-agent key file"


def test_a_text_that_only_names_a_private_key_passes(tmp_path: Path) -> None:
    note = tmp_path / "notes.md"
    note.write_text("The private key is a GitHub secret; the private-key check runs in CI.\n")
    assert check.private_key_in(note) is None


@pytest.mark.parametrize(
    ("head", "length"),
    [
        (bytes([NEW_SECRET_KEY, 40]), 2),
        (bytes([NEW_SECRET_KEY, 200, 0]), 3),
        (bytes([NEW_SECRET_KEY, 255, 0, 0, 1, 0]), 6),
        (bytes([OLD_SECRET_KEY, 0, 40]), 3),
        (bytes([0x94, 40]), 2),
        (bytes([0x96, 0, 0, 0, 40]), 5),
        (bytes([0x97]), 1),
    ],
)
def test_packet_header_length(head: bytes, length: int) -> None:
    assert check.packet_header_length(head) == length


@pytest.mark.parametrize("head", [b"", b"-----BEGIN", b"\x00\x01", bytes([NEW_SECRET_KEY])])
def test_no_packet_header_in_other_bytes(head: bytes) -> None:
    assert check.packet_header_length(head) is None


@pytest.mark.parametrize("name", ["key.asc", "notes.md", "anything"])
def test_an_armored_private_key_is_found_whatever_the_name(tmp_path: Path, name: str) -> None:
    path = tmp_path / name
    path.write_text(ARMORED)
    assert check.private_key_in(path) == "the header of an armored private key"


@pytest.mark.parametrize("kind", ["RSA ", "EC ", "OPENSSH ", "ENCRYPTED ", ""])
def test_the_other_private_key_headers_are_found(tmp_path: Path, kind: str) -> None:
    path = tmp_path / "id"
    path.write_text("-----BEGIN " + kind + "PRIVATE KEY-----\nMIIE...\n")
    assert check.private_key_in(path) is not None


def test_an_armored_public_key_passes(tmp_path: Path) -> None:
    path = tmp_path / "key.asc"
    path.write_text(ARMORED_PUBLIC)
    assert check.private_key_in(path) is None


def test_an_empty_file_a_directory_and_a_missing_file_hold_nothing(tmp_path: Path) -> None:
    empty = tmp_path / "empty.gpg"
    empty.write_bytes(b"")
    (tmp_path / "directory.gpg").mkdir()
    assert check.private_key_in(empty) is None
    assert check.private_key_in(tmp_path / "directory.gpg") is None
    assert check.private_key_in(tmp_path / "missing.gpg") is None


def test_only_the_first_mebibyte_is_read(tmp_path: Path) -> None:
    path = tmp_path / "big"
    path.write_bytes(b"x" * check.READ_LIMIT + ARMORED.encode())
    assert check.private_key_in(path) is None


def test_the_report_names_each_file(tmp_path: Path) -> None:
    (tmp_path / "a.asc").write_text(ARMORED)
    (tmp_path / "b.txt").write_text("fine")
    assert check.find_private_keys(tmp_path, ["a.asc", "b.txt"]) == [
        "a.asc: the header of an armored private key"
    ]


def git(root: Path, *args: str) -> None:
    subprocess.run(["git", "-C", str(root), *args], check=True, capture_output=True)


def tracked_repository(root: Path, files: dict[str, bytes]) -> None:
    git(root, "init", "-q")
    for name, content in files.items():
        (root / name).write_bytes(content)
    git(root, "add", "--", *files)


def test_main_passes_on_a_clean_repository(tmp_path: Path) -> None:
    tracked_repository(
        tmp_path, {"README.md": b"hello", "solid-flatpak.gpg": packet(NEW_PUBLIC_KEY)}
    )
    assert check.main(["--root", str(tmp_path)]) == 0


def test_main_fails_on_a_tracked_private_key(tmp_path: Path) -> None:
    tracked_repository(tmp_path, {"solid-flatpak.gpg": packet(OLD_SECRET_KEY)})
    assert check.main(["--root", str(tmp_path)]) == 1


def test_main_ignores_a_private_key_that_is_not_tracked(tmp_path: Path) -> None:
    tracked_repository(tmp_path, {"README.md": b"hello"})
    (tmp_path / "secret.asc").write_text(ARMORED)
    assert check.main(["--root", str(tmp_path)]) == 0


def test_main_reports_a_directory_that_is_not_a_repository(tmp_path: Path) -> None:
    assert check.main(["--root", str(tmp_path / "nowhere")]) == 2


def test_this_repository_holds_no_private_key() -> None:
    root = Path(__file__).resolve().parents[2]
    assert check.find_private_keys(root, check.tracked_files(root)) == []
