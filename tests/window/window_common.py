"""Toolkit independent parts of the window test apps: expectations, pixel checks, reporting.

The apps (gtk_window.py, qt_window.py) are run by test_windows.py, each in its own process. They
print one ``RESULT <json>`` line on standard output and exit with status 0 only if every step
passed. Nothing here imports GTK or Qt.
"""

from __future__ import annotations

import ctypes
import json
import os
import re
import sys
import time
import traceback
from collections.abc import Callable, Generator
from dataclasses import asdict, dataclass, field
from pathlib import Path
from typing import TYPE_CHECKING, Any

import numpy as np
from numpy.typing import NDArray

if TYPE_CHECKING:
    import libsolid

DATA_DIR = Path(__file__).resolve().parents[1] / "data"
MODEL = DATA_DIR / "asym.obj"

BACKGROUND = (0.1, 0.2, 0.4)
"""Background color asked from the engine (RGB, 0 to 1)."""
BACKGROUND_BYTES = tuple(round(channel * 255) for channel in BACKGROUND)
OTHER_BACKGROUND = (0.3, 0.1, 0.2)
"""Background of the settings step: different from BACKGROUND, so that the change shows."""
MARKER_BYTES = (255, 0, 255)
"""Color of the native overlay widget, absent from the 3D scene."""

QT_STDERR_ALLOWED: tuple[tuple[str, str], ...] = (
    (
        r"^qt\.qpa\.services: Failed to register with host portal",
        "The xdg-desktop-portal does not know the application ID (there is no installed desktop "
        "file for a build tree); the registration is only used for portal permissions.",
    ),
    (
        r"^qt\.qpa\.wayland\.textinput: .*disableSurface",
        "Qt Wayland asks the compositor to disable text input on a surface that was never "
        "focused (a window closed or activated in the same instant); no effect.",
    ),
    (
        r"Calling closeDialog is deprecated",
        "Kirigami Addons' own pages (the About page) call a deprecated function of Kirigami.",
    ),
    (
        r'^""$',
        "libformcardplugin prints an empty qDebug line when the About page is built.",
    ),
)
"""The only lines the Qt frontend may print on stderr, each with why (see qt_stderr_problems)."""


QT_SOCKET_NAME = "io.github.msebastien.Solid.sock"
"""File name of the single instance socket of the Qt application (``<app id>.sock``)."""


def qt_stderr_problems(stderr: str) -> list[str]:
    """Return the lines of a Qt application's stderr that are not in QT_STDERR_ALLOWED.

    The apps run with ``QT_FORCE_STDERR_LOGGING=1`` so that Qt's messages come here and not to the
    journal. Anything else a run prints (a QML warning, a Qt warning, a traceback) is a problem.
    """
    allowed = [re.compile(pattern) for pattern, _why in QT_STDERR_ALLOWED]
    return [
        line
        for line in stderr.splitlines()
        if line.strip() and not any(pattern.search(line) for pattern in allowed)
    ]


LEAK_WARNING = "libsolid: warning"
"""Prefix of what libsolid prints to stderr when it has to leak an engine."""

TRACE = bool(os.environ.get("SOLID_WINDOW_TRACE"))
"""Print every step as it passes (the failures are always printed)."""

Rect = tuple[int, int, int, int]
"""A rectangle in device pixels of the captured window: left, top, right, bottom."""

Image = NDArray[np.uint8]
"""An RGBA image (height, width, 4) whose first row is the top of the picture."""

BACKGROUND_TOLERANCE = 8
MARKER_TOLERANCE = 3
MODEL_THRESHOLD = 60
MIN_MODEL_PIXELS = 400


@dataclass
class FrameReport:
    """What the pixel checks found in one captured frame."""

    size: tuple[int, int]
    background_ok: bool
    marker_ok: bool
    upright: bool
    top_pixels: int
    bottom_pixels: int
    background_sample: tuple[int, int, int]
    marker_fraction: float

    @property
    def ok(self) -> bool:
        """Whether the frame has the expected background, overlay and orientation."""
        return self.background_ok and self.marker_ok and self.upright


def _close(pixels: NDArray[np.int_], color: tuple[int, ...], tolerance: int) -> NDArray[np.bool_]:
    difference = np.abs(pixels[..., :3] - np.array(color, dtype=np.int_))
    matches: NDArray[np.bool_] = difference.max(axis=-1) <= tolerance
    return matches


def analyze_frame(image: Image, view: Rect, marker: Rect) -> FrameReport:
    """Check a composited capture of the window.

    Args:
        image: The capture, RGBA, top row first.
        view: The 3D view, in device pixels.
        marker: The native overlay widget placed over the view, in device pixels.

    Returns:
        The findings. The model must be right way up: the asymmetric test model has a large
        triangle in the upper half and only a tiny one in the lower half, so a vertically
        flipped frame has its pixels in the lower half.
    """
    pixels = image.astype(np.int_)
    left, top, right, bottom = view
    region = pixels[top:bottom, left:right]

    # Background: a block in the corner opposite to the overlay.
    block = region[-12:-2, -12:-2]
    background_ok = bool(_close(block, BACKGROUND_BYTES, BACKGROUND_TOLERANCE).all())
    sample = tuple(int(value) for value in block[block.shape[0] // 2, block.shape[1] // 2, :3])

    # Overlay: the interior must be the marker color, untouched by the 3D view below it.
    m_left, m_top, m_right, m_bottom = marker
    interior = pixels[m_top + 3 : m_bottom - 3, m_left + 3 : m_right - 3]
    marker_matches = _close(interior, MARKER_BYTES, MARKER_TOLERANCE)
    fraction = float(marker_matches.mean()) if marker_matches.size else 0.0
    marker_ok = fraction > 0.99

    # Orientation: count the model pixels (anything but the background) per half of the view,
    # ignoring the overlay.
    is_model = ~_close(region, BACKGROUND_BYTES, MODEL_THRESHOLD)
    is_model[
        max(m_top - top - 2, 0) : m_bottom - top + 2, max(m_left - left - 2, 0) : m_right - left + 2
    ] = False
    middle = region.shape[0] // 2
    top_pixels = int(is_model[:middle].sum())
    bottom_pixels = int(is_model[middle:].sum())
    upright = top_pixels >= MIN_MODEL_PIXELS and top_pixels > 10 * bottom_pixels

    return FrameReport(
        size=(image.shape[1], image.shape[0]),
        background_ok=background_ok,
        marker_ok=marker_ok,
        upright=upright,
        top_pixels=top_pixels,
        bottom_pixels=bottom_pixels,
        background_sample=(sample[0], sample[1], sample[2]),
        marker_fraction=round(fraction, 4),
    )


def corner_color(image: Image, view: Rect) -> tuple[int, int, int]:
    """Return the color of the background in the corner of the view opposite to the overlay."""
    left, top, right, bottom = view
    block = image[top:bottom, left:right][-12:-2, -12:-2]
    red, green, blue = (int(value) for value in block[block.shape[0] // 2, block.shape[1] // 2, :3])
    return red, green, blue


def color_matches(found: tuple[int, int, int], expected: tuple[int, int, int]) -> bool:
    """Whether two colors are the same within the tolerance of the background checks."""
    return all(abs(a - b) <= BACKGROUND_TOLERANCE for a, b in zip(found, expected))


def plain_settings(background: tuple[float, float, float]) -> "libsolid.ViewerSettings":
    """Settings of the window tests: a given background, no tone mapping, no anti-aliasing.

    The apps apply them through the generic option bridge of their toolkit
    (``ViewerSettings.to_options()``), which is what the frontends do with the user preferences.
    """
    import libsolid  # not at import time: the pixel checks run without the native module

    return libsolid.ViewerSettings(
        background_color=background,
        tone_mapping=False,
        antialiasing=libsolid.Antialiasing.NONE,
    )


@dataclass
class Report:
    """Outcome of an app run: the named steps and free-form facts."""

    toolkit: str
    steps: dict[str, bool] = field(default_factory=dict)
    details: dict[str, Any] = field(default_factory=dict)

    def step(self, name: str, ok: bool, **details: Any) -> bool:
        """Record a step. Failing details are also printed on stderr for the test log."""
        self.steps[name] = ok
        self.details[name] = details
        if not ok:
            print(f"FAILED step {name}: {details}", file=sys.stderr, flush=True)
        elif TRACE:
            print(f"step {name}: ok", file=sys.stderr, flush=True)
        return ok

    def frame(self, name: str, report: FrameReport) -> bool:
        """Record the pixel checks of a capture."""
        return self.step(name, report.ok, **asdict(report))

    @property
    def ok(self) -> bool:
        """Whether at least one step ran and all of them passed."""
        return bool(self.steps) and all(self.steps.values())

    def emit(self) -> int:
        """Print the result line and return the process exit status."""
        payload: dict[str, Any] = {
            "toolkit": self.toolkit,
            "ok": self.ok,
            "steps": self.steps,
            "details": self.details,
        }
        print("RESULT " + json.dumps(payload, default=str), flush=True)
        return 0 if self.ok else 1


@dataclass
class Wait:
    """Suspend a :class:`Script` until ``predicate`` holds, failing after ``timeout`` seconds."""

    predicate: Callable[[], bool]
    label: str
    timeout: float = 10.0


class Script:
    """Runs a generator of :class:`Wait` from a periodic timer of the toolkit's main loop.

    The apps write their steps linearly; every ``yield`` hands control back to the main loop
    until the awaited condition holds. :meth:`tick` is called every few milliseconds.
    """

    def __init__(
        self,
        steps: Generator[Wait, None, None],
        report: Report,
        diagnostics: Callable[[], dict[str, Any]] | None = None,
    ) -> None:
        self._steps = steps
        self._report = report
        self._diagnostics = diagnostics
        self._waiting: tuple[Wait, float] | None = None

    def tick(self) -> bool:
        """Advance the script. Returns False once it is over (finished or failed)."""
        try:
            if self._waiting is not None:
                wait, deadline = self._waiting
                if not wait.predicate():
                    if time.monotonic() <= deadline:
                        return True
                    facts = self._diagnostics() if self._diagnostics is not None else {}
                    self._report.step(f"wait.{wait.label}", False, timeout=wait.timeout, **facts)
                    return False
                self._waiting = None
            wait = next(self._steps)
            self._waiting = (wait, time.monotonic() + wait.timeout)
        except StopIteration:
            return False
        except Exception as error:  # a failing assertion must still close the window
            traceback.print_exc()
            self._report.step("script", False, error=repr(error))
            return False
        return True

    def close(self) -> None:
        """Drop the generator (and the references its frame holds)."""
        self._steps.close()


def current_gl_backend() -> str:
    """Name the kind of OpenGL context current on the calling thread: egl, glx or none."""
    for backend, library, symbol in (
        ("egl", "libEGL.so.1", "eglGetCurrentContext"),
        ("glx", "libGL.so.1", "glXGetCurrentContext"),
    ):
        try:
            function = getattr(ctypes.CDLL(library), symbol)
        except (OSError, AttributeError):
            continue
        function.restype = ctypes.c_void_p
        if function():
            return backend
    return "none"
