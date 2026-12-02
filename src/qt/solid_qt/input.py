"""Pointer input arithmetic of the Qt frontend, free of Qt so that it is unit-tested.

The view takes wheel steps where a positive value zooms in, and one of three gesture kinds.
Qt Quick gives button and modifier masks and wheel deltas. The rules are the ones of the GTK
frontend (``solid_gtk/gestures.py``): left drag orbits, middle drag or Shift+left pans, right
drag or Ctrl+left dollies; a button wins over a modifier and Shift wins over Control.
"""

from __future__ import annotations

import math

LEFT_BUTTON = 0x1
RIGHT_BUTTON = 0x2
MIDDLE_BUTTON = 0x4
"""``Qt::MouseButton`` values."""

SHIFT_MODIFIER = 0x02000000
CONTROL_MODIFIER = 0x04000000
"""``Qt::KeyboardModifier`` values."""

GESTURE_ORBIT = 0
GESTURE_PAN = 1
GESTURE_DOLLY = 2
"""``SolidView.GestureKind`` values (the plugin takes them as integers)."""

NOTCH_ANGLE = 120.0
"""``angleDelta`` of one wheel notch, in eighths of a degree (15 degrees)."""

SURFACE_STEP_PX = 50.0
"""Touchpad scroll distance, in pixels, that makes one wheel step (as in the GTK frontend)."""


def drag_kind(buttons: int, modifiers: int) -> int:
    """Choose what a drag does.

    A touch drag is reported as the left button and so orbits.

    Args:
        buttons: The ``Qt::MouseButtons`` mask held when the drag began.
        modifiers: The ``Qt::KeyboardModifiers`` mask held when the drag began.

    Returns:
        A ``SolidView.GestureKind`` value.
    """
    if buttons & MIDDLE_BUTTON:
        return GESTURE_PAN
    if buttons & RIGHT_BUTTON:
        return GESTURE_DOLLY
    if modifiers & SHIFT_MODIFIER:
        return GESTURE_PAN
    if modifiers & CONTROL_MODIFIER:
        return GESTURE_DOLLY
    return GESTURE_ORBIT


def wheel_steps(angle_delta_y: float, pixel_delta_y: float) -> float:
    """Convert a Qt wheel event to the wheel steps of ``SolidView.scroll``.

    A touchpad gives a pixel delta and a mouse wheel only an angle delta. Scrolling up (a
    positive delta) zooms in. The system has already applied the user's natural scrolling
    setting, so the sign is not inverted again (the GTK frontend does the same).

    Args:
        angle_delta_y: ``WheelEvent.angleDelta.y``.
        pixel_delta_y: ``WheelEvent.pixelDelta.y``, zero when the device has none.

    Returns:
        Steps, positive to zoom in; zero for a value that is not finite.
    """
    if pixel_delta_y and math.isfinite(pixel_delta_y):
        return pixel_delta_y / SURFACE_STEP_PX
    if not math.isfinite(angle_delta_y):
        return 0.0
    return angle_delta_y / NOTCH_ANGLE
