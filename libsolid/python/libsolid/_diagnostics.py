"""Explanations of import failures of the compiled extension.

This module runs when importing the extension has failed, so it must never import it.
"""

from __future__ import annotations

STATIC_TLS_MARKER = "static TLS block"
"""Text of the dynamic loader error that :func:`explain_import_error` recognizes."""

_STATIC_TLS_HELP = (
    "libsolid could not load one of its native libraries ({detail}).\n"
    "This is the 'cannot allocate memory in static TLS block' failure of jemalloc, which "
    "OpenUSD (loaded by libf3d) links. Start Python with the environment variable\n"
    "    GLIBC_TUNABLES=glibc.rtld.optional_static_tls=4096\n"
    "set BEFORE the interpreter starts (setting it from Python is too late), for example:\n"
    "    GLIBC_TUNABLES=glibc.rtld.optional_static_tls=4096 python -m pytest\n"
    "Set it in the environment of every process that imports libsolid."
)


def explain_import_error(error: ImportError) -> str | None:
    """Explain a known import failure of the compiled extension.

    Args:
        error: The exception raised while importing the extension.

    Returns:
        A message telling how to fix the failure, or ``None`` if the failure is not a known one.
    """
    detail = str(error)
    if STATIC_TLS_MARKER in detail:
        return _STATIC_TLS_HELP.format(detail=detail)
    return None
