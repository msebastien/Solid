"""One running instance: a second launch hands its files to the first one and exits (needs Qt).

The running instance listens on a local socket (``QLocalServer``, owner only). A second launch
connects to it, sends one line (``instance_message.encode``) and waits for the acknowledgement;
if it got one, it confirms (``instance_message.COMMIT``), is done and exits with status 0. The
running instance acts on a request only after the confirmation, so a launch that gave up waiting
(the instance was busy starting, and answers late) never has its files opened twice. Without a
server, the new process becomes the server. A socket file left by a crashed instance (nobody
answers on it) is removed.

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
    """One connection to the server: reads one message, acknowledges it, waits for the sender's
    confirmation, then reports it and closes. Anything else drops the connection."""

    received = Signal(object)

    def __init__(self, socket: QLocalSocket) -> None:
        super().__init__(socket)  # dies with the socket, which the server owns
        self._socket = socket
        self._buffer = bytearray()
        self._request: message.Request | None = None  # set once acknowledged
        self._done = False
        socket.readyRead.connect(self._on_ready_read)
        socket.disconnected.connect(socket.deleteLater)
        socket.disconnected.connect(self._on_disconnected)
        socket.errorOccurred.connect(lambda _error: self._drop())
        timer = QTimer(self)
        timer.setSingleShot(True)
        timer.timeout.connect(self._drop)
        timer.start(PEER_TIMEOUT_MS)
        if socket.bytesAvailable():
            self._on_ready_read()

    def _drop(self) -> None:
        """Close the connection without acting on it (garbage, too big, too slow, abandoned)."""
        if not self._done:
            self._done = True
            self._socket.abort()

    def _on_disconnected(self) -> None:
        """The sender left. Before its confirmation that means it gave up: the request is void.

        Also runs while the socket is being destroyed: it must not touch it.
        """
        self._done = True

    def _on_ready_read(self) -> None:
        if self._done:
            return
        self._buffer += bytes(self._socket.readAll().data())
        if self._request is None:
            self._read_request()
        if self._request is not None and not self._done:
            self._read_commit()

    def _read_request(self) -> None:
        newline = self._buffer.find(b"\n")
        if newline < 0:
            if len(self._buffer) > message.MAX_MESSAGE_BYTES:
                self._drop()
            return
        line = bytes(self._buffer[:newline])
        del self._buffer[: newline + 1]
        request = message.decode(line)
        if request is None:
            self._drop()
            return
        self._request = request
        self._socket.write(message.ACK)

    def _read_commit(self) -> None:
        data = bytes(self._buffer)
        if not message.COMMIT.startswith(data):
            self._drop()  # not the confirmation
        elif data == message.COMMIT:
            self._done = True
            self._socket.disconnectFromServer()
            self.received.emit(self._request)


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
            (busy, or it refused the message). In the last case nothing is opened for this
            request: the instance acts only on a request that it acknowledged and that was
            confirmed in time, so the caller may carry on with its files.
        """
        socket = QLocalSocket()
        try:
            socket.connectToServer(self._name)
            if not socket.waitForConnected(CONNECT_TIMEOUT_MS):
                return Delivery.NO_SERVER
            socket.write(message.encode(request.files, request.activation_token, request.not_local))
            if not socket.waitForBytesWritten(CONNECT_TIMEOUT_MS):
                return Delivery.NO_ANSWER
            answer = bytearray()
            while len(answer) < len(message.ACK):
                if not socket.waitForReadyRead(ACK_TIMEOUT_MS):
                    return Delivery.NO_ANSWER
                answer += bytes(socket.readAll().data())
            if not bytes(answer).startswith(message.ACK):
                return Delivery.NO_ANSWER
            # Without the confirmation the instance drops the request: it is what keeps a late
            # acknowledgement of a launch that gave up from opening the files a second time.
            socket.write(message.COMMIT)
            if not socket.waitForBytesWritten(CONNECT_TIMEOUT_MS):
                return Delivery.NO_ANSWER
            return Delivery.DELIVERED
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
            peer.received.connect(self._on_received)

    def _on_received(self, request: message.Request) -> None:
        if self._server is not None:  # not after close(): the application is quitting
            self.requested.emit(request)

    def close(self) -> None:
        """Stop serving and remove the socket file; requests that arrive later are not reported.

        Called as soon as the application starts to quit (a launch after that becomes the new
        running instance instead of handing its files to a process that is going away), and
        again at the end; it can be called any number of times.
        """
        server, self._server = self._server, None
        if server is not None:
            server.close()
            server.deleteLater()
