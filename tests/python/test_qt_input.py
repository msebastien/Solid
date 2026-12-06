"""Tests of the Qt frontend's toolkit-free logic: pointer input, shortcuts and preferences."""

from __future__ import annotations

import math

import pytest

import libsolid
from solid_qt import input as qt_input
from solid_qt import preferences, shortcuts

NONE = 0
SHIFT = qt_input.SHIFT_MODIFIER
CTRL = qt_input.CONTROL_MODIFIER
LEFT, RIGHT, MIDDLE = qt_input.LEFT_BUTTON, qt_input.RIGHT_BUTTON, qt_input.MIDDLE_BUTTON


@pytest.mark.parametrize(
    "buttons, modifiers, expected",
    [
        (LEFT, NONE, libsolid.GestureKind.ORBIT),
        (NONE, NONE, libsolid.GestureKind.ORBIT),  # touch
        (LEFT, SHIFT, libsolid.GestureKind.PAN),
        (LEFT, CTRL, libsolid.GestureKind.DOLLY),
        (MIDDLE, NONE, libsolid.GestureKind.PAN),
        (RIGHT, NONE, libsolid.GestureKind.DOLLY),
        (MIDDLE, CTRL, libsolid.GestureKind.PAN),  # a button wins over a modifier
        (RIGHT, SHIFT, libsolid.GestureKind.DOLLY),
        (LEFT, SHIFT | CTRL, libsolid.GestureKind.PAN),  # Shift wins over Control
    ],
)
def test_drag_kind(buttons: int, modifiers: int, expected: libsolid.GestureKind) -> None:
    assert qt_input.drag_kind(buttons, modifiers) == expected.value


def test_the_gesture_values_are_the_ones_of_the_engine() -> None:
    assert qt_input.GESTURE_ORBIT == libsolid.GestureKind.ORBIT.value
    assert qt_input.GESTURE_PAN == libsolid.GestureKind.PAN.value
    assert qt_input.GESTURE_DOLLY == libsolid.GestureKind.DOLLY.value


def test_a_wheel_notch_is_one_step_and_scrolling_up_zooms_in() -> None:
    assert qt_input.wheel_steps(120.0, 0.0) == 1.0
    assert qt_input.wheel_steps(-240.0, 0.0) == -2.0


def test_a_touchpad_uses_its_pixel_delta() -> None:
    assert qt_input.wheel_steps(7.0, 25.0) == 0.5
    assert qt_input.wheel_steps(7.0, -100.0) == -2.0


@pytest.mark.parametrize("value", [math.nan, math.inf, -math.inf])
def test_a_wheel_value_that_is_not_finite_does_nothing(value: float) -> None:
    assert qt_input.wheel_steps(value, 0.0) == 0.0
    assert qt_input.wheel_steps(0.0, value) == 0.0


# -- shortcuts ----------------------------------------------------------------------------------


def test_every_key_sequence_is_declared_once() -> None:
    seen: dict[str, str] = {}
    for entry in shortcuts.ENTRIES:
        for sequence in entry.sequences:
            assert sequence not in seen, f"{sequence}: {entry.id} and {seen[sequence]}"
            seen[sequence] = entry.id


def test_entry_ids_are_unique_and_pointer_rows_describe_themselves() -> None:
    ids = [entry.id for entry in shortcuts.ENTRIES]
    assert len(ids) == len(set(ids))
    for entry in shortcuts.ENTRIES:
        assert entry.sequences or entry.description, entry.id


def test_sequences_of_an_entry() -> None:
    assert shortcuts.sequences("next") == ("Right", "PgDown")
    with pytest.raises(KeyError):
        shortcuts.sequences("nothing")


# -- preferences --------------------------------------------------------------------------------


def test_up_axis_is_matched_after_normalizing() -> None:
    assert preferences.up_axis_index((0.0, 1.0, 0.0)) == 0
    assert preferences.up_axis_index((0.0, 2.0, 0.0)) == 0
    assert preferences.up_axis_index((0.0, 0.0, -3.0)) == 3
    assert preferences.up_axis_index((1.0, 1.0, 0.0)) == -1
    assert preferences.up_axis_index((0.0, 0.0, 0.0)) == -1


def test_a_choice_outside_the_rows_changes_nothing() -> None:
    settings = libsolid.ViewerSettings()
    for change in (
        preferences.with_skybox,
        preferences.with_antialiasing,
        preferences.with_up_axis,
    ):
        assert change(settings, -1) is settings
        assert change(settings, 99) is settings


def test_choices_are_applied() -> None:
    settings = libsolid.ViewerSettings()
    assert preferences.with_skybox(settings, 2).skybox == libsolid.Skybox.BLURRED
    assert preferences.with_antialiasing(settings, 3).antialiasing == libsolid.Antialiasing.TAA
    assert preferences.with_up_axis(settings, 1).up_direction == (0.0, 0.0, 1.0)


def test_the_stored_color_is_kept_when_the_control_only_shows_it() -> None:
    stored = libsolid.ViewerSettings(background_color=(0.123456789, 0.5, 0.25))
    rounded = (round(0.123456789 * 65535) / 65535, 0.5, 0.25)
    assert preferences.with_background(stored, rounded) is stored
    changed = preferences.with_background(stored, (1.0, 0.0, 0.0))
    assert changed.background_color == (1.0, 0.0, 0.0)


def test_a_color_outside_the_range_is_clamped() -> None:
    settings = preferences.with_background(libsolid.ViewerSettings(), (1.5, -0.2, 0.5))
    assert settings.background_color == (1.0, 0.0, 0.5)


def test_an_invalid_value_leaves_the_settings_alone() -> None:
    settings = libsolid.ViewerSettings()
    assert preferences.with_light_intensity(settings, -1.0) is settings
    assert preferences.with_light_intensity(settings, math.nan) is settings
    assert preferences.with_light_intensity(settings, 2.5).light_intensity == 2.5


def test_flags_and_edges() -> None:
    settings = libsolid.ViewerSettings()
    assert preferences.with_flag(settings, "tone_mapping", False).tone_mapping is False
    with pytest.raises(KeyError):
        preferences.with_flag(settings, "edges", True)
    assert preferences.with_edges(settings, True).edges is True
    assert preferences.with_edges(preferences.with_edges(settings, True), False).edges is None


def test_defaults_keep_the_view_toggles(shipped_defaults: libsolid.ViewerSettings) -> None:
    settings = libsolid.ViewerSettings(
        grid=True, edges=True, tone_mapping=True, light_intensity=3.0
    )
    restored = preferences.defaults_keeping_view(settings, shipped_defaults)
    assert restored.grid is True and restored.edges is True
    # Everything else is the shipped defaults, which differ from the code defaults.
    assert restored.tone_mapping is False and restored.light_intensity == 2.0
    assert restored == shipped_defaults.model_copy(update={"grid": True, "edges": True})
    assert restored is not shipped_defaults
    assert shipped_defaults.grid is False and shipped_defaults.edges is None  # not modified


def test_defaults_without_a_shipped_file_are_the_code_defaults() -> None:
    settings = libsolid.ViewerSettings(grid=True, edges=None, light_intensity=3.0)
    restored = preferences.defaults_keeping_view(settings, libsolid.ViewerSettings())
    assert restored == libsolid.ViewerSettings(grid=True)
