"""The message of a second launch to the running instance, free of Qt.

A second ``solid`` does not open a window: it sends the files it was given, and the activation
token of the desktop, to the process that already runs, then exits. The message is one line of
JSON ending with a newline. Everything that comes from the socket is untrusted (any program of
the same user can connect), so :func:`decode` validates it completely and never raises.
"""

from __future__ import annotations

import json
import os
from dataclasses import dataclass
from pathlib import Path

__all__ = [
    "ACK",
    "COMMIT",
    "MAX_FILES",
    "MAX_MESSAGE_BYTES",
    "MAX_TOKEN_LENGTH",
    "Request",
    "decode",
    "encode",
    "server_name",
]

PROTOCOL = 1
"""Version of the message; a message of another version is ignored."""

MAX_MESSAGE_BYTES = 64 * 1024
"""Largest message accepted (a path is at most 4096 bytes). Longer ones are dropped unread."""

MAX_FILES = 64
"""Most files in a message. Only the first one is opened."""

MAX_TOKEN_LENGTH = 1024
"""Longest activation token accepted (real ones have a few dozen characters)."""

MAX_PATH_LENGTH = 4096
"""Longest path accepted (``PATH_MAX`` on Linux)."""

MAX_SOCKET_PATH = 100
"""A socket path must fit ``sockaddr_un.sun_path`` (108 bytes with the end); stay below."""

ACK = b"ok\n"
"""What the running instance answers to a message it accepted: it is alive and will act on it as
soon as the sender confirms."""

COMMIT = b"go\n"
"""What the sender writes once it has read the acknowledgement. The running instance acts on a
message only after this: a sender that gave up waiting (the instance was busy starting) closes
the connection without it, and its request, which may sit in the socket for long, is dropped
instead of opening the file a second time next to the process that took over."""


@dataclass(frozen=True)
class Request:
    """A valid message.

    Attributes:
        files: Absolute paths of the models to open (the first one is shown); possibly empty.
        activation_token: ``XDG_ACTIVATION_TOKEN`` of the second launch, or an empty string.
        not_local: The first file given is not on this computer (``files`` is then empty): the
            instance tells the user instead of opening anything.
    """

    files: tuple[Path, ...] = ()
    activation_token: str = ""
    not_local: bool = False


def encode(
    files: tuple[Path, ...] | list[Path], activation_token: str = "", not_local: bool = False
) -> bytes:
    """Return the message that asks the running instance to show ``files``.

    Args:
        files: The models given on the command line; relative paths are made absolute (the
            running instance has another working directory).
        activation_token: The ``XDG_ACTIVATION_TOKEN`` of the environment, or an empty string.
        not_local: The first file given is not on this computer.

    Returns:
        One line of JSON, newline included. Files that would make it exceed
        :data:`MAX_MESSAGE_BYTES` are left out (the first one always fits: a path is shorter
        than the limit).
    """
    paths = [str(Path(os.path.abspath(path))) for path in files][:MAX_FILES]
    token = activation_token if _valid_token(activation_token) else ""
    while True:
        line = (
            json.dumps(
                {
                    "version": PROTOCOL,
                    "files": paths,
                    "activation_token": token,
                    "not_local": bool(not_local),
                },
                ensure_ascii=True,
            ).encode("ascii")
            + b"\n"
        )
        if len(line) <= MAX_MESSAGE_BYTES or len(paths) <= 1:
            return line
        paths.pop()


def _valid_token(token: object) -> bool:
    return (
        isinstance(token, str)
        and len(token) <= MAX_TOKEN_LENGTH
        and token.isascii()
        and token.isprintable()
    )


def _valid_path(path: object) -> bool:
    return (
        isinstance(path, str)
        and 0 < len(path) <= MAX_PATH_LENGTH
        and "\0" not in path
        and os.path.isabs(path)
    )


def decode(data: bytes) -> Request | None:
    """Validate a message received on the socket.

    Args:
        data: One line, with or without its newline.

    Returns:
        The request, or ``None`` if the message is not valid (too long, not JSON, not an object
        of this protocol, a path that is not absolute, a token with odd characters, ...).
    """
    if len(data) > MAX_MESSAGE_BYTES:
        return None
    try:
        message = json.loads(data.decode("utf-8"))
    except (ValueError, RecursionError):  # UnicodeDecodeError and JSONDecodeError are ValueErrors
        return None
    if not isinstance(message, dict) or message.get("version") != PROTOCOL:
        return None
    files = message.get("files", [])
    token = message.get("activation_token", "")
    not_local = message.get("not_local", False)
    if not isinstance(not_local, bool):
        return None
    if not isinstance(files, list) or len(files) > MAX_FILES:
        return None
    if not all(_valid_path(path) for path in files) or not _valid_token(token):
        return None
    return Request(
        files=tuple(Path(path) for path in files), activation_token=token, not_local=not_local
    )


def server_name(app_id: str, uid: int, runtime_dir: str | None) -> str:
    """Return the name that the running instance listens on.

    The socket is in the runtime directory of the user when there is one (``XDG_RUNTIME_DIR``,
    owned by the user, mode 0700, and short enough for a socket path): two users, or two
    sessions with their own runtime directory, can never meet. Otherwise a plain name that
    contains the user id is used, and Qt puts the socket in the temporary directory.

    Args:
        app_id: The application ID.
        uid: The user id.
        runtime_dir: ``XDG_RUNTIME_DIR``, or ``None``.

    Returns:
        An absolute path, or a plain name.
    """
    plain = f"{app_id}-{uid}"
    if runtime_dir:
        candidate = os.path.join(runtime_dir, f"{app_id}.sock")
        try:
            owned = os.stat(runtime_dir).st_uid == uid
        except OSError:
            owned = False
        if owned and os.path.isabs(candidate) and len(os.fsencode(candidate)) <= MAX_SOCKET_PATH:
            return candidate
    return plain
