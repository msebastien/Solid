"""Changes of the render preferences made by the preferences page, free of Qt.

Each function returns the new ``ViewerSettings`` (the argument is never modified). A value that
the model rejects leaves the settings as they are, so a control can never put the application
in an invalid state. The behaviour is the one of ``solid_gtk/preferences.py``.
"""

from __future__ import annotations

import math
from dataclasses import dataclass
from pathlib import Path

import libsolid
from libsolid import ViewerSettings

UP_AXES: tuple[tuple[float, float, float], ...] = (
    (0.0, 1.0, 0.0),
    (0.0, 0.0, 1.0),
    (0.0, -1.0, 0.0),
    (0.0, 0.0, -1.0),
    (1.0, 0.0, 0.0),
    (-1.0, 0.0, 0.0),
)
"""Up directions offered, in the order of the rows of the combo box."""

SKYBOXES = (libsolid.Skybox.DISABLED, libsolid.Skybox.ENABLED, libsolid.Skybox.BLURRED)
ANTIALIASING = (
    libsolid.Antialiasing.NONE,
    libsolid.Antialiasing.FXAA,
    libsolid.Antialiasing.SSAA,
    libsolid.Antialiasing.TAA,
)
HDRI_SUFFIXES = ("hdr", "exr", "png", "jpg", "jpeg")
LIGHT_INTENSITY_MAX = 5.0
"""Upper end of the slider. A stored value above it is kept until the user moves the slider."""
LIGHT_INTENSITY_DIGITS = 1
"""The slider moves by 0.1: a value it reports is rounded to this many decimals."""

_COLOR_STEPS = 65535.0
"""``QColor`` keeps 16 bits per channel."""

Color = tuple[float, float, float]


def _replace(settings: ViewerSettings, **changes: object) -> ViewerSettings:
    """Return ``settings`` with ``changes`` applied, or ``settings`` if they do not validate."""
    values = {name: getattr(settings, name) for name in ViewerSettings.model_fields}
    values.update(changes)
    try:
        return ViewerSettings.model_validate(values)
    except ValueError:
        return settings


def index_of[T](items: tuple[T, ...], value: T) -> int:
    """Return the row of ``value`` in ``items``, or -1 (a combo box then shows no selection)."""
    try:
        return items.index(value)
    except ValueError:
        return -1


def up_axis_index(up: tuple[float, float, float]) -> int:
    """Return the row of the combo box that shows ``up``, or -1 if no row matches.

    The vector is normalized first, so that ``(0, 2, 0)`` shows ``+Y``.
    """
    length = math.hypot(*up)
    if length == 0.0:
        return -1
    unit = (up[0] / length, up[1] / length, up[2] / length)
    for index, axis in enumerate(UP_AXES):
        if all(math.isclose(a, b, abs_tol=1e-9) for a, b in zip(unit, axis, strict=True)):
            return index
    return -1


def color_equal(first: Color, second: Color) -> bool:
    """Return whether two colors are the same at the precision of a ``QColor``."""
    return all(
        round(a * _COLOR_STEPS) == round(b * _COLOR_STEPS)
        for a, b in zip(first, second, strict=True)
    )


def with_background(settings: ViewerSettings, color: Color) -> ViewerSettings:
    """Set the background color, unless the control only shows the stored one again.

    A ``QColor`` is rounded to 16 bits: opening the page must not rewrite the stored color with
    a rounded copy.
    """
    if color_equal(settings.background_color, color):
        return settings
    clamped = (
        min(max(color[0], 0.0), 1.0),
        min(max(color[1], 0.0), 1.0),
        min(max(color[2], 0.0), 1.0),
    )
    return _replace(settings, background_color=clamped)


def with_skybox(settings: ViewerSettings, index: int) -> ViewerSettings:
    """Choose how the HDRI is drawn; an index outside the rows changes nothing."""
    if 0 <= index < len(SKYBOXES):
        return _replace(settings, skybox=SKYBOXES[index])
    return settings


def with_antialiasing(settings: ViewerSettings, index: int) -> ViewerSettings:
    """Choose the anti-aliasing technique; an index outside the rows changes nothing."""
    if 0 <= index < len(ANTIALIASING):
        return _replace(settings, antialiasing=ANTIALIASING[index])
    return settings


def with_up_axis(settings: ViewerSettings, index: int) -> ViewerSettings:
    """Choose the up direction; an index outside the rows changes nothing."""
    if 0 <= index < len(UP_AXES):
        return _replace(settings, up_direction=UP_AXES[index])
    return settings


def with_light_intensity(settings: ViewerSettings, value: float) -> ViewerSettings:
    """Set the light intensity (not negative, finite), rounded to the step of the slider."""
    return _replace(settings, light_intensity=round(value, LIGHT_INTENSITY_DIGITS))


def with_hdri(settings: ViewerSettings, path: Path | None) -> ViewerSettings:
    """Set the HDRI image, or remove it with ``None``."""
    return _replace(settings, hdri_file=path)


def with_flag(settings: ViewerSettings, name: str, value: bool) -> ViewerSettings:
    """Set one of the on/off preferences.

    Args:
        settings: The current preferences.
        name: ``hdri_ambient``, ``tone_mapping``, ``ambient_occlusion`` or ``grid``.
        value: The new state.

    Raises:
        KeyError: For any other name: edges have their own function.
    """
    if name not in ("hdri_ambient", "tone_mapping", "ambient_occlusion", "grid"):
        raise KeyError(name)
    return _replace(settings, **{name: value})


def with_edges(settings: ViewerSettings, shown: bool) -> ViewerSettings:
    """Show the edges, or let the model decide: off does not force the edges off."""
    return _replace(settings, edges=True if shown else None)


def defaults_keeping_view(settings: ViewerSettings, defaults: ViewerSettings) -> ViewerSettings:
    """Return the default preferences, keeping the grid and the edges of the View menu.

    Args:
        settings: The current preferences.
        defaults: The default preferences (``AppState.default_settings``).

    Returns:
        A new ``ViewerSettings``: ``defaults``, with the grid and the edges of ``settings``.
    """
    return defaults.model_copy(update={"grid": settings.grid, "edges": settings.edges})


@dataclass(frozen=True)
class Controls:
    """What the controls of the preferences page show for some settings.

    Attributes:
        background: The background color (the controls round it to 16 bits per channel).
        skybox: Row of the skybox combo box (-1: none).
        antialiasing: Row of the anti-aliasing combo box (-1: none).
        up_axis: Row of the up axis combo box (-1 for a vector that is on none of the six axes).
        hdri_ambient: Whether the HDRI lights the model.
        tone_mapping: Whether tone mapping is on.
        ambient_occlusion: Whether ambient occlusion is on.
        light_intensity: The stored intensity, possibly above ``LIGHT_INTENSITY_MAX``: the slider
            shows its own maximum then, and the stored value stays until the slider is moved.
        hdri_name: File name of the HDRI image, or an empty string.
        hdri_path: Full path of the HDRI image, or an empty string.
    """

    background: Color
    skybox: int
    antialiasing: int
    up_axis: int
    hdri_ambient: bool
    tone_mapping: bool
    ambient_occlusion: bool
    light_intensity: float
    hdri_name: str
    hdri_path: str


def controls_for(settings: ViewerSettings) -> Controls:
    """Return what the preferences page shows for ``settings``."""
    hdri = settings.hdri_file
    return Controls(
        background=settings.background_color,
        skybox=index_of(SKYBOXES, settings.skybox),
        antialiasing=index_of(ANTIALIASING, settings.antialiasing),
        up_axis=up_axis_index(settings.up_direction),
        hdri_ambient=settings.hdri_ambient,
        tone_mapping=settings.tone_mapping,
        ambient_occlusion=settings.ambient_occlusion,
        light_intensity=settings.light_intensity,
        hdri_name="" if hdri is None else hdri.name,
        hdri_path="" if hdri is None else str(hdri),
    )
