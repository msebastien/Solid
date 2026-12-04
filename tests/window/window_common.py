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
import shutil
import struct
import subprocess
import sys
import threading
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


SPINNER_COVER = 200
"""Pixels under the spinner and its backdrop that must differ from the picture without them."""
SPINNER_MOTION = 15
"""Pixels that must differ between two captures of a turning spinner."""


def changed_in(first: Image, second: Image, rect: Rect) -> int:
    """How many pixels of ``rect`` differ between two pictures."""
    left, top, right, bottom = rect
    a = first[top:bottom, left:right, :3].astype(np.int16)
    b = second[top:bottom, left:right, :3].astype(np.int16)
    return int((np.abs(a - b).max(axis=-1) > BACKGROUND_TOLERANCE).sum())


def without(image: Image, rect: Rect) -> Image:
    """A copy of the picture with ``rect`` blanked, to compare two pictures apart from it."""
    left, top, right, bottom = rect
    result = image.copy()
    result[top:bottom, left:right] = 0
    return result


def colors_around(image: Image, view: Rect, box: Rect) -> int:
    """How many colors the view has outside of ``box``."""
    outside = np.ones(image.shape[:2], dtype=bool)
    outside[box[1] : box[3], box[0] : box[2]] = False
    left, top, right, bottom = view
    pixels = image[top:bottom, left:right][outside[top:bottom, left:right]]
    return len(np.unique(pixels, axis=0))


def shown(viewer: "libsolid.Viewer", area: Any, count: int = 1) -> Wait:
    """Wait until the requests made so far are applied and on screen, then for ``count`` renders.

    libsolid applies requests on its own thread, so a number of renders alone says nothing about
    them. First the viewer must be idle with no frame waiting to be presented.

    Args:
        viewer: The viewer that the area presents.
        area: A GTK area with ``queue_render()`` and a ``presented`` counter.
        count: Further renders showing a frame to wait for.
    """
    target: int | None = None

    def drawn() -> bool:
        nonlocal target
        if target is None and viewer.wait_until_idle(0) and not viewer.needs_redraw:
            target = area.presented + count
        if target is not None and area.presented >= target:
            return True
        area.queue_render()  # one frame per request
        return False

    return Wait(drawn, "frames", 30.0)


def write_large_model(path: Path, repeats: int = 40) -> Path:
    """Write an OBJ file that takes seconds to load, and return its path.

    A wavy grid of vertices whose faces are listed ``repeats`` times: about 80,000 triangles and
    0.1 s of loading per repeat, for a file that is quick to write.
    """
    side = 200
    vertices = "".join(
        f"v {x / side - 0.5:.4f} {y / side - 0.5:.4f} {((x * x + y * y) % 37) / 400:.4f}\n"
        for y in range(side)
        for x in range(side)
    )
    faces = []
    for y in range(side - 1):
        for x in range(side - 1):
            a = y * side + x + 1
            faces.append(f"f {a} {a + 1} {a + side + 1}\nf {a} {a + side + 1} {a + side}\n")
    block = "".join(faces)
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("w", encoding="ascii") as stream:
        stream.write(vertices)
        for _ in range(repeats):
            stream.write(block)
    return path


@dataclass
class LoadingModels:
    """The files of a "loading" scenario, each alone in its folder (no browsing buttons)."""

    small: Path
    large: Path
    other_large: Path  # the same content as `large` under another name

    @classmethod
    def create(cls, scratch: Path) -> "LoadingModels":
        """Write the files below ``scratch``."""
        small = scratch / "small" / MODEL.name
        small.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy(MODEL, small)
        large = write_large_model(scratch / "large" / "large.obj")
        other = scratch / "other" / "other.obj"
        other.parent.mkdir(parents=True, exist_ok=True)
        os.link(large, other)
        return cls(small, large, other)


SWITCHING_BURSTS = (
    ("forward", (1,) * 12),
    ("backward", (-1,) * 8),
    ("there_and_back", (1, 1, -1, -1)),
)
"""The bursts of the "switching" scenario: +1 is "next", -1 is "previous"."""
SWITCHING_INTERVAL = 0.1
"""Seconds between two requests of a burst: far less than one of the large models takes to load."""
SWITCHING_LOAD_TIMEOUT = 200.0
"""Seconds to wait for loads. Generous: what is tested is not how fast a model loads, and with
f3d 4.0.1 each load of a many-part model is slower than the one before."""


SWITCHING_MODELS: tuple[tuple[str, str, tuple[float, float, float]], ...] = (
    ("sphere", "red", (0.8, 0.03, 0.03)),
    ("ring", "green", (0.03, 0.7, 0.03)),
    ("cylinder", "yellow", (0.8, 0.7, 0.02)),
    ("cone", "cyan", (0.02, 0.7, 0.7)),
    ("star", "magenta", (0.8, 0.03, 0.8)),
)
"""Shape, color name and color (RGB, 0 to 1) of the models of the "switching" scenario, in the
order they are browsed: no two look alike."""
SWITCHING_FORMATS = ("obj", "glb")
_COLOR_HUES = {"red": 0.0, "yellow": 60.0, "green": 120.0, "cyan": 180.0, "magenta": 300.0}


def _surface(shape: str, side: int) -> NDArray[np.float32]:
    """``side * side`` points of a shape about two units across, seen from +Z with +Y up."""
    u, v = np.meshgrid(np.linspace(0.0, 1.0, side), np.linspace(0.0, 1.0, side))
    a = 2.0 * np.pi * u
    if shape == "sphere":
        b = np.pi * v
        xyz = (np.sin(b) * np.cos(a), np.cos(b), np.sin(b) * np.sin(a))
    elif shape == "ring":
        b = 2.0 * np.pi * v
        radius = 0.75 + 0.25 * np.cos(b)
        xyz = (radius * np.cos(a), radius * np.sin(a), 0.25 * np.sin(b))
    elif shape == "cylinder":
        xyz = (0.45 * np.cos(a), 2.0 * v - 1.0, 0.45 * np.sin(a))
    elif shape == "cone":
        xyz = ((1.0 - v) * np.cos(a), 2.0 * v - 1.0, (1.0 - v) * np.sin(a))
    else:  # star: a flat five-pointed one, slightly domed
        radius = v * (0.7 + 0.3 * np.cos(5.0 * a))
        xyz = (radius * np.sin(a), radius * np.cos(a), 0.15 * (1.0 - v))
    return np.stack(xyz, axis=-1).reshape(-1, 3).astype("<f4")


def _grid_triangles(side: int) -> NDArray[np.uint32]:
    """The triangles joining ``side * side`` points laid out row by row."""
    first = (np.arange(side - 1)[:, None] * side + np.arange(side - 1)[None, :]).ravel()
    lower = np.stack((first, first + 1, first + side + 1), axis=1)
    upper = np.stack((first, first + side + 1, first + side), axis=1)
    return np.concatenate((lower, upper)).astype("<u4")


def _write_obj(path: Path, shape: str, color: tuple[float, float, float]) -> None:
    """One surface whose faces are listed 40 times: about 60 MB and seconds of loading."""
    side = 200
    vertices = "".join(f"v {x:.4f} {y:.4f} {z:.4f}\n" for x, y, z in _surface(shape, side))
    faces = "".join(f"f {a} {b} {c}\n" for a, b, c in _grid_triangles(side) + 1)
    material = path.with_suffix(".mtl")
    material.write_text(f"newmtl paint\nKd {color[0]} {color[1]} {color[2]}\n", encoding="ascii")
    with path.open("w", encoding="ascii") as stream:
        stream.write(f"mtllib {material.name}\n{vertices}usemtl paint\n")
        for _ in range(40):
            stream.write(faces)


def _write_glb(path: Path, shape: str, color: tuple[float, float, float]) -> None:
    """The shape made of 4900 separate balls of 800 triangles, like a large assembly.

    A binary glTF is read so fast that its size hardly matters: it is the number of parts that
    makes it take long to load. Each part is an actor of its own.

    With f3d 4.0.1, each such load in the same engine is slower than the one before: many more
    parts would make a scenario last minutes.
    """
    centers = _surface(shape, 70)
    ball_side = 21
    ball = _surface("sphere", ball_side) * np.float32(0.045)
    indices = _grid_triangles(ball_side).ravel()
    binary = ball.tobytes() + indices.tobytes()
    document = {
        "asset": {"version": "2.0"},
        "scene": 0,
        "scenes": [{"nodes": list(range(len(centers)))}],
        "nodes": [{"mesh": 0, "translation": center} for center in centers.tolist()],
        "meshes": [{"primitives": [{"attributes": {"POSITION": 0}, "indices": 1, "material": 0}]}],
        "materials": [
            {
                "pbrMetallicRoughness": {
                    "baseColorFactor": [*color, 1.0],
                    "metallicFactor": 0.0,
                    "roughnessFactor": 0.9,
                }
            }
        ],
        "buffers": [{"byteLength": len(binary)}],
        "bufferViews": [
            {"buffer": 0, "byteOffset": 0, "byteLength": ball.nbytes},
            {"buffer": 0, "byteOffset": ball.nbytes, "byteLength": indices.nbytes},
        ],
        "accessors": [
            {
                "bufferView": 0,
                "componentType": 5126,
                "count": len(ball),
                "type": "VEC3",
                "min": ball.min(axis=0).tolist(),
                "max": ball.max(axis=0).tolist(),
            },
            {"bufferView": 1, "componentType": 5125, "count": len(indices), "type": "SCALAR"},
        ],
    }
    content = json.dumps(document, separators=(",", ":")).encode()
    content += b" " * (-len(content) % 4)
    path.write_bytes(
        struct.pack("<4sII", b"glTF", 2, 28 + len(content) + len(binary))
        + struct.pack("<I4s", len(content), b"JSON")
        + content
        + struct.pack("<I4s", len(binary), b"BIN\0")
        + binary
    )


def large_folder(scratch: Path, model_format: str) -> list[Path]:
    """One folder of very large models of SWITCHING_MODELS, in the order they are browsed."""
    folder = scratch / "folder"
    folder.mkdir(parents=True, exist_ok=True)
    write = {"obj": _write_obj, "glb": _write_glb}[model_format]
    paths = []
    for number, (shape, _name, color) in enumerate(SWITCHING_MODELS, start=1):
        path = folder / f"{number}_{shape}.{model_format}"
        write(path, shape, color)
        paths.append(path)
    return paths


def switching_interval(load_seconds: float) -> float:
    """Seconds between two requests of a burst: the longest burst takes a third of a load."""
    longest = max(len(moves) for _name, moves in SWITCHING_BURSTS)
    return min(SWITCHING_INTERVAL, load_seconds / (3 * longest))


def load_outlasts_a_burst(load_seconds: float) -> bool:
    """Whether the longest burst, and the picture taken after it, fit well inside one load.

    A request costs a script tick (20 ms) more than the pause asked for, and no less than three
    of them with the Qt frontend, which also waits for the keyboard focus.
    """
    longest = max(len(moves) for _name, moves in SWITCHING_BURSTS)
    burst = longest * max(switching_interval(load_seconds) + 0.02, 0.06) + 0.2
    return load_seconds >= 1.25 * burst


class Heartbeat:
    """The longest time the main loop went without a turn while the script waited for something.

    Its predicates are given to Wait: each time the main loop calls one, the gap since the call
    before is measured.
    """

    def __init__(self, render: Callable[[], None]) -> None:
        self._render = render
        self.longest = 0.0
        """Seconds."""
        self._last = time.monotonic()

    def resume(self) -> None:
        """Leave out what the test itself did on the main loop since the last turn."""
        self._last = time.monotonic()

    def _beat(self) -> None:
        now = time.monotonic()
        self.longest = max(self.longest, now - self._last)
        self._last = now

    def during(self, seconds: float) -> Callable[[], bool]:
        """A predicate that holds after ``seconds``.

        It asks for no frame: GTK cannot capture a widget that was just queued for drawing.
        """
        end = time.monotonic() + seconds

        def predicate() -> bool:
            self._beat()
            return self._last >= end

        return predicate

    def until(self, done: Callable[[], bool], then: float = 0.5) -> Callable[[], bool]:
        """A predicate that holds once ``done`` has held for ``then`` seconds.

        It asks for a frame at every turn, so that presenting stays part of what is measured. The
        extra time covers what follows the end, such as the first frames of a new model.
        """
        since: float | None = None

        def predicate() -> bool:
            nonlocal since
            self._beat()
            self._render()
            if not done():
                since = None
                return False
            since = self._last if since is None else since
            return self._last - since >= then

        return predicate


def model_color(image: Image, view: Rect) -> str:
    """Name the color of SWITCHING_MODELS that the middle of the view shows, or "none".

    The edges are left out: the browsing arrows are there. Background, shadows and the spinner
    have none of these hues.
    """
    left, top, right, bottom = view
    dx, dy = (right - left) // 6, (bottom - top) // 6
    middle = image[top + dy : bottom - dy, left + dx : right - dx, :3].astype(int)
    # A narrow margin: a shaded color can be close to the background.
    model = ~_close(middle, BACKGROUND_BYTES, 3 * BACKGROUND_TOLERANCE)
    pixels = middle[model] / 255.0
    high, low = pixels.max(axis=1), pixels.min(axis=1)
    vivid = (high > 0.25) & (high - low > 0.5 * high)
    pixels, high, low = pixels[vivid], high[vivid], low[vivid]
    r, g, b = pixels[:, 0], pixels[:, 1], pixels[:, 2]
    spread = np.maximum(high - low, 1e-6)
    hue = np.where(
        high == r,
        (g - b) / spread,
        np.where(high == g, (b - r) / spread + 2.0, (r - g) / spread + 4.0),
    )
    hue = (hue * 60.0) % 360.0
    counts = {
        name: int((np.abs((hue - angle + 180.0) % 360.0 - 180.0) < 20.0).sum())
        for name, angle in _COLOR_HUES.items()
    }
    best = max(counts, key=lambda name: counts[name])
    return best if counts[best] > 1000 else "none"


class JoinProbe:
    """Stands in for ``Runtime.join_render_threads`` and records what happens around the wait.

    Calling it records when the application got there and how many windows it still had, then
    joins. On X11 a thread meanwhile asks the server, with xprop, when the given windows are gone:
    the join releases the GIL, and the application cannot process anything during it.
    """

    def __init__(self, join: Callable[[], None], windows: Callable[[], int]) -> None:
        self.original = join
        """The function stood in for."""
        self._windows = windows
        self.xids: list[int] = []
        """X11 windows to watch (empty on Wayland: no client can ask the compositor)."""
        self.started: float | None = None
        self.seconds = 0.0
        self.windows_at_start = -1
        self.gone_after: float | None = None
        """Seconds after the start of the join at which the X server no longer had the windows."""

    @staticmethod
    def window_exists(xid: int) -> bool:
        """Whether the X server still has this window."""
        result = subprocess.run(
            ["xprop", "-id", hex(xid), "WM_CLASS"], capture_output=True, timeout=10, check=False
        )
        return result.returncode == 0

    def __call__(self) -> None:
        if self.started is not None:  # atexit and further calls: nothing to record
            self.original()
            return
        self.started = time.monotonic()
        self.windows_at_start = self._windows()
        done = threading.Event()
        watcher = threading.Thread(target=self._watch, args=(done,))
        watcher.start()
        try:
            self.original()
            self.seconds = time.monotonic() - self.started
        finally:
            done.set()
            watcher.join()

    def _watch(self, done: threading.Event) -> None:
        """Poll the X server while the join runs."""
        assert self.started is not None
        while self.xids and not done.is_set():
            if not any(self.window_exists(xid) for xid in self.xids):
                self.gone_after = time.monotonic() - self.started
                return
            done.wait(0.05)

    def judge(self, report: Report, name: str, in_flight: bool, quit_at: float) -> None:
        """Record the step "quit during a load".

        The load must still have been in progress, the application must have reached the join at
        once, without windows, and the join must have waited for the load. Where the server can
        be asked (X11), the windows must have disappeared while it was waiting.
        """
        delay = None if self.started is None else self.started - quit_at
        unmapped = not self.xids or (self.gone_after is not None and self.gone_after < 0.5)
        report.step(
            name,
            in_flight
            and delay is not None
            and delay < 1.5
            and self.windows_at_start == 0
            and self.seconds > 0.5
            and unmapped,
            load_in_progress=in_flight,
            seconds_to_the_join=delay,
            windows_at_the_join=self.windows_at_start,
            seconds_of_the_join=round(self.seconds, 3),
            x11_windows_watched=len(self.xids),
            x11_windows_gone_after=self.gone_after,
        )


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
