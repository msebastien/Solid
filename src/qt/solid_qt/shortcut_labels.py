"""Text of the key sequences, as the user's platform writes them (needs Qt).

The shortcuts table (``shortcuts.py``) holds the portable form (``Ctrl+O``, ``PgUp``); this module
turns it into the native text (the same on Linux, and ``⌘O`` on macOS), as the menus show it.
"""

from __future__ import annotations

from PySide6.QtGui import QKeySequence


def sequence_text(sequence: str) -> str:
    """Return the native text of a portable key sequence.

    Args:
        sequence: A sequence of the shortcuts table, such as ``Ctrl+O``.

    Returns:
        The text that the menus of this platform show; the sequence itself if Qt cannot parse it.
    """
    parsed = QKeySequence(sequence, QKeySequence.SequenceFormat.PortableText)
    return parsed.toString(QKeySequence.SequenceFormat.NativeText) or sequence
