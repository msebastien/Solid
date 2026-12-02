"""One running instance: a second launch hands its files to the first one and exits (needs Qt).

The running instance listens on a local socket (``QLocalServer``, owner only). A second launch
connects to it, sends one line (``instance_message.encode``) and waits for the acknowledgement;
if it got one, it is done and exits with status 0. Without a server, the new process becomes the
server. A socket file left by a crashed instance (nobody answers on it) is removed.

Everything read from the socket is untrusted: the message size is capped, a connection that is
slow or sends garbage is dropped after a short time, and nothing is done for an invalid message.
"""

from __future__ import annotations

import enum
import os
import sys
from typing import cast

from PySide6.QtCore import QObject, QTimer, Signal
from PySide6.QtNetwork import QLocalServer, QLocalSocket

from . import instance_message as message

CONNECT_TIMEOUT_MS = 1000
"""How long a second launch waits to connect to the running instance."""

ACK_TIMEOUT_MS = 3000
"""How long it waits for the answer, while the running instance may be busy."""

PEER_TIMEOUT_MS = 2000
"""How long the running instance waits for a complete message from one connection."""


__all__ = ["Claim", "Delivery", "SingleInstance"]


class Claim(enum.Enum):
    """Result of :meth:`SingleInstance.claim`."""

    DELIVERED = "delivered"
    """The running instance took the request: the caller exits."""

    SERVER = "server"
    """This process is the running instance now."""

    ALONE = "alone"
    """Neither: carry on as an instance that nobody can reach (the reason is on stderr)."""


class Delivery(enum.Enum):
    """Result of :meth:`SingleInstance.send`."""

    DELIVERED = "delivered"
    """An instance acknowledged the request."""

    NO_SERVER = "no server"
    """Nobody accepts connections on the socket (no file, or a file that nobody serves)."""

    NO_ANSWER = "no answer"
    """Somebody accepted the connection but did not acknowledge: it is alive, so its socket
    must never be removed."""


class _Peer(QObject):
    """One connection to the server: reads one message, answers it, closes."""

    received = Signal(object)

    def __init__(self, socket: QLocalSocket) -> None:
        super().__init__(socket)  # dies with the socket, which the server owns
        self._socket = socket
        self._buffer = bytearray()
        self._done = False
        socket.readyRead.connect(self._on_ready_read)
        socket.disconnected.connect(socket.deleteLater)
        socket.errorOccurred.connect(lambda _error: self._drop())
        timer = QTimer(self)
        timer.setSingleShot(True)
        timer.timeout.connect(self._drop)
        timer.start(PEER_TIMEOUT_MS)
        if socket.bytesAvailable():
            self._on_ready_read()

    def _drop(self) -> None:
        """Close the connection without an answer (garbage, too big, too slow)."""
        if not self._done:
            self._done = True
            self._socket.abort()

    def _on_ready_read(self) -> None:
        if self._done:
            return
        self._buffer += bytes(self._socket.readAll().data())
        newline = self._buffer.find(b"\n")
        if newline < 0:
            if len(self._buffer) > message.MAX_MESSAGE_BYTES:
                self._drop()
            return
        line = bytes(self._buffer[:newline])
        self._done = True
        request = message.decode(line)
        if request is None:
            self._socket.abort()
            return
        self._socket.write(message.ACK)
        self._socket.disconnectFromServer()
        self.received.emit(request)


class SingleInstance(QObject):
    """Finds out whether a Solid already runs, and serves the requests of the next launches."""

    requested = Signal(object)
    """A valid ``instance_message.Request`` arrived (on the GUI thread)."""

    def __init__(self, app_id: str, parent: QObject | None = None) -> None:
        """Create the object; nothing is opened before :meth:`claim`.

        Args:
            app_id: The application ID; the server name is derived from it and the user.
            parent: Owner. Pass the application object: the server is deleted before the
                ``QApplication``.
        """
        super().__init__(parent)
        self._name = message.server_name(app_id, os.getuid(), os.environ.get("XDG_RUNTIME_DIR"))
        self._server: QLocalServer | None = None
        self._error = ""

    @property
    def name(self) -> str:
        """The server name (an absolute socket path, or a plain name)."""
        return self._name

    # -- client -----------------------------------------------------------------------------

    def send(self, request: message.Request) -> Delivery:
        """Hand a request to the running instance.

        Blocks, up to :data:`CONNECT_TIMEOUT_MS` and :data:`ACK_TIMEOUT_MS`: meant for a launch
        that has no window yet.

        Args:
            request: The files and activation token of this launch.

        Returns:
            Whether an instance took it, nobody listens, or somebody listens but did not answer
            (busy, or it refused the message).
        """
        socket = QLocalSocket()
        try:
            socket.connectToServer(self._name)
            if not socket.waitForConnected(CONNECT_TIMEOUT_MS):
                return Delivery.NO_SERVER
            socket.write(message.encode(request.files, request.activation_token))
            if not socket.waitForBytesWritten(CONNECT_TIMEOUT_MS):
                return Delivery.NO_ANSWER
            answer = bytearray()
            while len(answer) < len(message.ACK):
                if not socket.waitForReadyRead(ACK_TIMEOUT_MS):
                    return Delivery.NO_ANSWER
                answer += bytes(socket.readAll().data())
            if bytes(answer).startswith(message.ACK):
                return Delivery.DELIVERED
            return Delivery.NO_ANSWER
        finally:
            socket.abort()

    def claim(self, request: message.Request) -> Claim:
        """Deliver ``request`` to the running instance, or become it.

        The socket file is removed only when nobody accepts a connection on it (``NO_SERVER``
        twice, around a failed listen: a launch that races us may have started listening in
        between). A live instance that does not answer is never touched: this launch then runs
        without a server (``ALONE``).

        Args:
            request: The files and activation token of this launch.
        """
        first = self.send(request)
        if first is Delivery.DELIVERED:
            return Claim.DELIVERED
        if first is Delivery.NO_ANSWER:
            return self._alone("the running instance does not answer")
        if self._listen():
            return Claim.SERVER
        second = self.send(request)  # the other launch started listening just now
        if second is Delivery.DELIVERED:
            return Claim.DELIVERED
        if second is Delivery.NO_ANSWER:
            return self._alone("the running instance does not answer")
        QLocalServer.removeServer(self._name)  # nobody serves the file: it is stale
        if self._listen():
            return Claim.SERVER
        return self._alone(f"cannot listen on {self._name}: {self._error}")

    @staticmethod
    def _alone(reason: str) -> Claim:
        print(f"solid: {reason}; running without single-instance support.", file=sys.stderr)
        return Claim.ALONE

    # -- server -----------------------------------------------------------------------------

    def _listen(self) -> bool:
        server = QLocalServer(self)
        server.setSocketOptions(QLocalServer.SocketOption.UserAccessOption)
        server.setMaxPendingConnections(8)
        if not server.listen(self._name):
            self._error = server.errorString()
            server.deleteLater()
            return False
        server.newConnection.connect(self._on_new_connection)
        self._server = server
        return True

    def _on_new_connection(self) -> None:
        server = self._server
        while server is not None and server.hasPendingConnections():
            socket = cast(QLocalSocket, server.nextPendingConnection())
            peer = _Peer(socket)
            peer.received.connect(self.requested)

    def close(self) -> None:
        """Stop serving and remove the socket file (also on a normal quit)."""
        server, self._server = self._server, None
        if server is not None:
            server.close()
            server.deleteLater()
