"""Pointer and touch input arithmetic, free of GTK so that it is unit-tested.

libsolid takes device pixels with the origin at the top left, wheel steps where a positive
value zooms in, and incremental pinch factors and rotation angles. GTK gives logical pixels,
scroll deltas where a positive value scrolls down, and cumulative zoom and rotation values.
"""

from __future__ import annotations

import math

from libsolid import GestureKind

SURFACE_STEP_PX = 50.0
"""Touchpad scroll distance (surface units, about logical pixels) that makes one wheel step."""

MIDDLE_BUTTON = 2
SECONDARY_BUTTON = 3


def device_ratio(device_px: int, logical_px: int) -> float:
    """Return how many device pixels one logical pixel covers along one axis.

    The ratio of the real framebuffer size to the widget size is more robust than the integer
    scale factor under fractional scaling.

    Args:
        device_px: Size reported by the ``resize`` signal of the GL area.
        logical_px: Size of the widget in logical pixels.

    Returns:
        The ratio, or 1.0 while either size is not known yet.
    """
    if device_px <= 0 or logical_px <= 0:
        return 1.0
    return device_px / logical_px


def drag_kind(button: int, *, shift: bool = False, control: bool = False) -> GestureKind:
    """Choose what a drag does.

    Left drag orbits, middle drag or Shift+left pans, right drag or Ctrl+left dollies. A touch
    drag is reported as the primary button and so orbits.

    Args:
        button: GDK button number (0 or 1 primary, 2 middle, 3 secondary).
        shift: Whether Shift is held.
        control: Whether Control is held.

    Returns:
        The gesture to start.
    """
    if button == MIDDLE_BUTTON:
        return GestureKind.PAN
    if button == SECONDARY_BUTTON:
        return GestureKind.DOLLY
    if shift:
        return GestureKind.PAN
    if control:
        return GestureKind.DOLLY
    return GestureKind.ORBIT


def scroll_steps(delta_y: float, *, wheel: bool) -> float:
    """Convert a scroll delta to the wheel steps of ``Viewer.scroll``.

    Args:
        delta_y: Vertical delta of ``EventControllerScroll``: positive scrolls down.
        wheel: Whether the unit is ``WHEEL`` (notches) and not ``SURFACE`` (touchpad pixels).

    Returns:
        Steps, positive to zoom in (scrolling up zooms in).
    """
    if not math.isfinite(delta_y):
        return 0.0
    return -delta_y if wheel else -delta_y / SURFACE_STEP_PX


class PinchTracker:
    """Turns the cumulative scale of ``GestureZoom`` into factors relative to the last event."""

    def __init__(self) -> None:
        """Create a tracker at scale 1."""
        self._last = 1.0

    def begin(self) -> None:
        """Start a new pinch."""
        self._last = 1.0

    def update(self, scale: float) -> float | None:
        """Return the factor since the previous event.

        Args:
            scale: Cumulative scale since the pinch began.

        Returns:
            A positive factor, or ``None`` for a scale that cannot be used.
        """
        if not math.isfinite(scale) or scale <= 0.0:
            return None
        factor = scale / self._last
        self._last = scale
        return factor


class TwistTracker:
    """Turns the cumulative angle of ``GestureRotate`` into increments in degrees."""

    def __init__(self) -> None:
        """Create a tracker at angle 0."""
        self._last = 0.0

    def begin(self) -> None:
        """Start a new twist."""
        self._last = 0.0

    def update(self, delta_radians: float) -> float | None:
        """Return the rotation since the previous event.

        Args:
            delta_radians: Cumulative angle since the twist began.

        Returns:
            The increment in degrees, within [-180, 180], or ``None`` for a non-finite angle.
        """
        if not math.isfinite(delta_radians):
            return None
        step = (delta_radians - self._last + math.pi) % math.tau - math.pi
        self._last = delta_radians
        return math.degrees(step)
