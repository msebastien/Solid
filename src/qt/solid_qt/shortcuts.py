"""The keyboard shortcuts and mouse gestures of the application, in one table.

The actions and ``Shortcut`` items of the QML files take their key sequences from here
(``Backend.sequences``), and the keyboard shortcuts page is built from the same table, so a key
cannot be shown and not work, or the other way round. The sequences use the portable text of
``QKeySequence`` (``Ctrl+O``, ``PgUp``).

This module has no Qt. The titles are marked for extraction with :func:`_mark` and translated
where the page is built.
"""

from __future__ import annotations

from collections.abc import Callable
from dataclasses import dataclass


def _mark(text: str) -> str:
    """Mark a message for extraction (``xgettext --keyword=_mark``); translated later."""
    return text


@dataclass(frozen=True)
class Entry:
    """One row of the shortcuts page.

    Attributes:
        id: Stable name used by the QML files (``next``, ``view-front``).
        group: The section of the page (an untranslated message).
        title: What it does (an untranslated message).
        sequences: Key sequences, the first one is the primary one. Empty for a mouse gesture.
        description: How to do it with the mouse or fingers (an untranslated message), or empty.
        page_title: Entries of a group with the same non-empty ``page_title`` share one row of the
            shortcuts page, titled with it (an untranslated message), as in the GTK frontend
            (``Front / Back View``); the row shows the sequences of all of them.
    """

    id: str
    group: str
    title: str
    sequences: tuple[str, ...] = ()
    description: str = ""
    page_title: str = ""


GENERAL = _mark("General")
BROWSING = _mark("Browsing")
VIEW = _mark("View")
POINTER = _mark("Mouse and Touch")

ENTRIES: tuple[Entry, ...] = (
    Entry("open", GENERAL, _mark("Open a Model"), ("Ctrl+O",)),
    Entry("new-window", GENERAL, _mark("New Window"), ("Ctrl+N",)),
    Entry("close", GENERAL, _mark("Close Window"), ("Ctrl+W",)),
    Entry("preferences", GENERAL, _mark("Preferences"), ("Ctrl+,",)),
    Entry("shortcuts", GENERAL, _mark("Keyboard Shortcuts"), ("Ctrl+?", "Ctrl+Shift+/")),
    Entry("quit", GENERAL, _mark("Quit"), ("Ctrl+Q",)),
    Entry("previous", BROWSING, _mark("Previous Model"), ("Left", "PgUp")),
    Entry("next", BROWSING, _mark("Next Model"), ("Right", "PgDown")),
    Entry("info", BROWSING, _mark("Model Information"), ("Alt+Return",)),
    Entry("fullscreen", BROWSING, _mark("Fullscreen"), ("F11",)),
    Entry("leave-fullscreen", BROWSING, _mark("Leave Fullscreen"), ("Esc",)),
    Entry("reset-view", VIEW, _mark("Reset View"), ("Home", "Ctrl+0")),
    Entry("view-front", VIEW, _mark("Front View"), ("1",), page_title=_mark("Front / Back View")),
    Entry(
        "view-back", VIEW, _mark("Back View"), ("Ctrl+1",), page_title=_mark("Front / Back View")
    ),
    Entry("view-right", VIEW, _mark("Right View"), ("3",), page_title=_mark("Right / Left View")),
    Entry(
        "view-left", VIEW, _mark("Left View"), ("Ctrl+3",), page_title=_mark("Right / Left View")
    ),
    Entry("view-top", VIEW, _mark("Top View"), ("7",), page_title=_mark("Top / Bottom View")),
    Entry(
        "view-bottom",
        VIEW,
        _mark("Bottom View"),
        ("Ctrl+7",),
        page_title=_mark("Top / Bottom View"),
    ),
    Entry("view-isometric", VIEW, _mark("Isometric View"), ("9",)),
    Entry("orthographic", VIEW, _mark("Orthographic Projection"), ("5",)),
    Entry("grid", VIEW, _mark("Show Grid"), ("G",)),
    Entry("edges", VIEW, _mark("Show Edges"), ("E",)),
    Entry(
        "orbit",
        POINTER,
        _mark("Orbit"),
        description=_mark("Drag with the left button or one finger"),
    ),
    Entry(
        "pan",
        POINTER,
        _mark("Pan"),
        description=_mark("Drag with the middle button, or Shift and the left button"),
    ),
    Entry(
        "zoom",
        POINTER,
        _mark("Zoom"),
        description=_mark("Scroll, drag with the right button, or pinch"),
    ),
    Entry(
        "twist",
        POINTER,
        _mark("Turn Around the Vertical Axis"),
        description=_mark("Twist two fingers"),
    ),
    Entry(
        "double-click",
        POINTER,
        _mark("Reset View"),
        description=_mark("Double-click"),
    ),
)


def sequences(entry_id: str) -> tuple[str, ...]:
    """Return the key sequences of an entry.

    Args:
        entry_id: The ``id`` of an entry.

    Returns:
        The sequences, primary first.

    Raises:
        KeyError: If there is no such entry.
    """
    for entry in ENTRIES:
        if entry.id == entry_id:
            return entry.sequences
    raise KeyError(entry_id)


@dataclass(frozen=True)
class Row:
    """A row of the shortcuts page, translated and ready to show.

    Attributes:
        title: What it does.
        keys: The key sequences as the page shows them (empty for a mouse gesture).
        description: How to do it with the mouse or fingers (empty for a key).
    """

    title: str
    keys: tuple[str, ...]
    description: str


@dataclass(frozen=True)
class Group:
    """A section of the shortcuts page."""

    title: str
    rows: tuple[Row, ...]


def grouped(translate: Callable[[str], str], key_text: Callable[[str], str]) -> tuple[Group, ...]:
    """Return the table as the sections of the shortcuts page, in table order.

    Args:
        translate: The gettext function, applied to titles and descriptions.
        key_text: Turns a portable sequence (``Ctrl+O``) into the text to show.

    Returns:
        The groups; the rows of a group are the entries with the same group, in table order.
    """
    groups: dict[str, list[Row]] = {}
    shared: dict[tuple[str, str], int] = {}  # (group, page title) -> index of its row
    for entry in ENTRIES:
        keys = tuple(key_text(sequence) for sequence in entry.sequences)
        rows = groups.setdefault(entry.group, [])
        slot = (entry.group, entry.page_title)
        if entry.page_title and slot in shared:
            first = rows[shared[slot]]
            rows[shared[slot]] = Row(first.title, first.keys + keys, first.description)
            continue
        if entry.page_title:
            shared[slot] = len(rows)
        title = translate(entry.page_title or entry.title)
        description = translate(entry.description) if entry.description else ""
        rows.append(Row(title, keys, description))
    return tuple(Group(translate(name), tuple(rows)) for name, rows in groups.items())
