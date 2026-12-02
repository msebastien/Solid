"""Exception hierarchy of libsolid.

The classes live in pure Python so that they are fully typed and constructible. The compiled
module imports them to raise them; this module only refers to the compiled module for type
checking, so the import never becomes circular.
"""

from __future__ import annotations

from typing import TYPE_CHECKING

if TYPE_CHECKING:
    from ._core import LoadErrorKind


class Error(RuntimeError):
    """Base class of every error raised by libsolid."""


class ContextError(Error):
    """No usable OpenGL context, or the rendering context could not be created."""


class OptionError(Error):
    """Unknown option, incompatible value or value outside an enumeration."""


class LoadError(Error):
    """A model could not be loaded.

    Attributes:
        kind: Why the loading failed.
        message: Human readable details (also the string form of the exception).
    """

    kind: LoadErrorKind
    message: str

    def __init__(self, message: str, kind: LoadErrorKind) -> None:
        """Create the error.

        Args:
            message: Human readable details.
            kind: Why the loading failed.
        """
        super().__init__(message)
        self.message = message
        self.kind = kind

    def __str__(self) -> str:
        """Return the message."""
        return self.message

    def __reduce__(self) -> tuple[type[LoadError], tuple[str, LoadErrorKind]]:
        """Support pickling and copying: the constructor arguments are not in ``args``."""
        return (type(self), (self.message, self.kind))
