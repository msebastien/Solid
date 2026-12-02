"""Tests of the GTK frontend's input arithmetic (solid_gtk.gestures), which needs no GTK."""

from __future__ import annotations

import math

import pytest

import libsolid
from solid_gtk import gestures


def test_device_ratio_uses_the_framebuffer_to_widget_size() -> None:
    assert gestures.device_ratio(800, 400) == 2.0
    assert gestures.device_ratio(1500, 1000) == 1.5  # fractional scaling


@pytest.mark.parametrize("device, logical", [(0, 100), (100, 0), (-1, 10), (10, -1)])
def test_device_ratio_is_neutral_until_sizes_are_known(device: int, logical: int) -> None:
    assert gestures.device_ratio(device, logical) == 1.0


@pytest.mark.parametrize(
    "button, shift, control, expected",
    [
        (1, False, False, libsolid.GestureKind.ORBIT),
        (0, False, False, libsolid.GestureKind.ORBIT),  # touch
        (1, True, False, libsolid.GestureKind.PAN),
        (1, False, True, libsolid.GestureKind.DOLLY),
        (2, False, False, libsolid.GestureKind.PAN),
        (3, False, False, libsolid.GestureKind.DOLLY),
        (2, False, True, libsolid.GestureKind.PAN),  # the button wins over the modifier
    ],
)
def test_drag_kind(button: int, shift: bool, control: bool, expected: libsolid.GestureKind) -> None:
    assert gestures.drag_kind(button, shift=shift, control=control) == expected


def test_scroll_up_zooms_in_and_down_zooms_out() -> None:
    assert gestures.scroll_steps(-1.0, wheel=True) == 1.0
    assert gestures.scroll_steps(2.0, wheel=True) == -2.0


def test_touchpad_scroll_is_scaled_to_wheel_steps() -> None:
    assert gestures.scroll_steps(-gestures.SURFACE_STEP_PX, wheel=False) == pytest.approx(1.0)
    assert gestures.scroll_steps(5.0, wheel=False) == pytest.approx(-5.0 / gestures.SURFACE_STEP_PX)


@pytest.mark.parametrize("value", [math.nan, math.inf, -math.inf])
def test_non_finite_scroll_is_ignored(value: float) -> None:
    assert gestures.scroll_steps(value, wheel=True) == 0.0


def test_pinch_gives_factors_relative_to_the_last_event() -> None:
    tracker = gestures.PinchTracker()
    assert tracker.update(1.5) == pytest.approx(1.5)
    assert tracker.update(3.0) == pytest.approx(2.0)  # cumulative 3.0 after 1.5
    assert tracker.update(1.5) == pytest.approx(0.5)


def test_pinch_restarts_at_one() -> None:
    tracker = gestures.PinchTracker()
    tracker.update(4.0)
    tracker.begin()
    assert tracker.update(2.0) == pytest.approx(2.0)


@pytest.mark.parametrize("scale", [0.0, -1.0, math.nan, math.inf])
def test_pinch_rejects_unusable_scales(scale: float) -> None:
    assert gestures.PinchTracker().update(scale) is None


def test_twist_gives_increments_in_degrees() -> None:
    tracker = gestures.TwistTracker()
    assert tracker.update(math.radians(10)) == pytest.approx(10.0)
    assert tracker.update(math.radians(25)) == pytest.approx(15.0)
    assert tracker.update(math.radians(5)) == pytest.approx(-20.0)


def test_twist_wraps_across_the_half_turn() -> None:
    tracker = gestures.TwistTracker()
    tracker.update(math.radians(170))
    # The cumulative angle jumps from +170 to -170 degrees: that is a 20 degree step.
    assert tracker.update(math.radians(-170)) == pytest.approx(20.0)


def test_twist_restarts_at_zero() -> None:
    tracker = gestures.TwistTracker()
    tracker.update(1.0)
    tracker.begin()
    assert tracker.update(math.radians(30)) == pytest.approx(30.0)


def test_twist_rejects_non_finite_angles() -> None:
    assert gestures.TwistTracker().update(math.nan) is None
