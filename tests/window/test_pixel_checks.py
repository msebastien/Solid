"""The pixel checks of the window apps, on synthetic images (no display, no toolkit)."""

from __future__ import annotations

import numpy as np
import pytest

from window_common import (
    BACKGROUND_BYTES,
    MARKER_BYTES,
    Image,
    analyze_frame,
)

VIEW = (0, 0, 200, 150)
MARKER = (10, 10, 74, 50)


def synthetic(upright: bool = True, marker: bool = True, background: bool = True) -> Image:
    """A frame like the app captures: background, a big triangle-ish blob, the overlay."""
    image = np.zeros((150, 200, 4), dtype=np.uint8)
    image[..., :3] = BACKGROUND_BYTES if background else (200, 10, 10)
    image[..., 3] = 255
    blob = image[20:70, 40:160] if upright else image[80:130, 40:160]
    blob[..., :3] = 230
    tiny = image[130:136, 98:102] if upright else image[14:20, 98:102]
    tiny[..., :3] = 230
    if marker:
        image[MARKER[1] : MARKER[3], MARKER[0] : MARKER[2], :3] = MARKER_BYTES
    return image


def test_a_good_frame_passes() -> None:
    report = analyze_frame(synthetic(), VIEW, MARKER)
    assert report.ok, report


def test_a_vertically_flipped_model_is_detected() -> None:
    report = analyze_frame(synthetic(upright=False), VIEW, MARKER)
    assert not report.upright
    assert report.background_ok and report.marker_ok


def test_a_missing_or_altered_overlay_is_detected() -> None:
    assert not analyze_frame(synthetic(marker=False), VIEW, MARKER).marker_ok
    damaged = synthetic()
    damaged[20:45, 20:60, :3] = 0
    assert not analyze_frame(damaged, VIEW, MARKER).marker_ok


def test_a_wrong_background_is_detected() -> None:
    assert not analyze_frame(synthetic(background=False), VIEW, MARKER).background_ok


def test_an_empty_view_is_not_upright() -> None:
    image = synthetic()
    image[..., :3] = BACKGROUND_BYTES
    image[MARKER[1] : MARKER[3], MARKER[0] : MARKER[2], :3] = MARKER_BYTES
    assert not analyze_frame(image, VIEW, MARKER).upright


@pytest.mark.parametrize("shift", [0, 3])
def test_model_pixels_under_the_overlay_are_ignored(shift: int) -> None:
    image = synthetic()
    image[MARKER[1] + shift : MARKER[3], MARKER[0] : MARKER[2], :3] = MARKER_BYTES
    assert analyze_frame(image, VIEW, MARKER).upright
