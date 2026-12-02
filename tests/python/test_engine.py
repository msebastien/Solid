"""Engine: loading, errors, snapshots (needs EGL for the rendering tests)."""

from __future__ import annotations

import gc
import pickle
import threading
import time
from pathlib import Path

import numpy as np
import numpy.typing as npt
import pytest

import libsolid
from conftest import data_file, make_offscreen, plain_rendering

SIZE = 160


def foreground_count(image: npt.NDArray[np.uint8], top: int, bottom: int) -> int:
    """Pixels of the rows [top, bottom) that differ from the top left (background) pixel."""
    rows = image[top:bottom, :, :3].astype(int)
    background = image[0, 0, :3].astype(int)
    return int((np.abs(rows - background).sum(axis=2) > 24).sum())


# --- loading and error mapping (no GPU: a headless engine loads scenes too) ------------------


def test_open_reports_model_information(headless: libsolid.Engine) -> None:
    assert headless.is_headless
    assert headless.model_info is None
    info = headless.open(data_file("cube.obj"))
    assert isinstance(info, libsolid.ModelInfo)
    assert info.path == data_file("cube.obj")
    assert info.number_of_files == 1 and info.number_of_points > 0
    assert headless.model_info == info
    assert "cube.obj" in repr(info)
    assert headless.scene_model().model_path == info.path


def test_open_failure_kinds_raise_load_error(headless: libsolid.Engine, tmp_path: Path) -> None:
    unknown = tmp_path / "model.unknownext"
    unknown.write_text("x")
    cases = {
        tmp_path / "missing.obj": libsolid.LoadErrorKind.NOT_FOUND,
        unknown: libsolid.LoadErrorKind.UNSUPPORTED_FORMAT,
        data_file("broken.glb"): libsolid.LoadErrorKind.UNSUPPORTED_CONTENT,
        data_file("truncated.ply"): libsolid.LoadErrorKind.READER_FAILED,
    }
    for path, kind in cases.items():
        with pytest.raises(libsolid.LoadError) as excinfo:
            headless.open(path)
        error = excinfo.value
        assert error.kind == kind, (path, error)
        assert str(error) == error.message and error.message
        assert isinstance(error, libsolid.Error)
        assert type(error) is libsolid.LoadError
    assert headless.model_info is None


def test_failed_open_keeps_the_previous_model(headless: libsolid.Engine) -> None:
    good = headless.open(data_file("cube.obj"))
    with pytest.raises(libsolid.LoadError):
        headless.open(data_file("broken.glb"))
    assert headless.model_info == good


def test_every_cpp_exception_is_a_libsolid_error(headless: libsolid.Engine, tmp_path: Path) -> None:
    for call in (
        headless.render,
        headless.snapshot,
        lambda: headless.resize(10, 10),
        lambda: headless.camera,
        lambda: libsolid.Engine.create_offscreen(0, 10),
        lambda: headless.settings.remove_light(12345),
    ):
        with pytest.raises(libsolid.Error) as excinfo:
            call()
        assert type(excinfo.value) is libsolid.Error
        assert not isinstance(excinfo.value, (libsolid.LoadError, libsolid.OptionError))
    with pytest.raises(libsolid.Error):
        headless.save_snapshot(tmp_path / "out.png")


def test_scene_model_restore_round_trip(headless: libsolid.Engine, tmp_path: Path) -> None:
    headless.open(data_file("cube.obj"))
    headless.settings.light_intensity = 2.0
    headless.settings.add_light(libsolid.LightState(intensity=0.25))
    saved = headless.scene_model()
    assert saved.options == {"render.light.intensity": 2.0}
    assert len(saved.lights) == 1

    with libsolid.Engine.create_headless() as other:
        other.restore(saved)
        assert other.scene_model() == saved
        assert other.model_info == headless.model_info

    vanished = libsolid.SceneModel(
        model_path=tmp_path / "vanished.obj", options={"render.light.intensity": 3.0}
    )
    with pytest.raises(libsolid.LoadError) as excinfo:
        headless.restore(vanished)
    assert excinfo.value.kind == libsolid.LoadErrorKind.NOT_FOUND
    assert headless.settings.light_intensity == 3.0  # the rest was restored anyway


def test_scene_model_is_a_value_type() -> None:
    camera = libsolid.CameraPose(focal_point=(1, 2, 3), distance=4.0, azimuth_deg=10.0)
    model = libsolid.SceneModel(
        model_path="a.obj",
        options={"render.light.intensity": 2.0},
        camera=camera,
        lights=[libsolid.Light(1, libsolid.LightState())],
    )
    assert model == libsolid.SceneModel(
        model_path=Path("a.obj"),
        options={"render.light.intensity": 2.0},
        camera=libsolid.CameraPose(focal_point=[1.0, 2.0, 3.0], distance=4.0, azimuth_deg=10.0),
        lights=[libsolid.Light(1, libsolid.LightState())],
    )
    assert model != libsolid.SceneModel()
    assert model != 3
    assert model.camera == camera


# --- rendering (EGL) ---------------------------------------------------------------------------


def test_snapshot_is_a_top_down_rgba_array(offscreen: libsolid.Engine) -> None:
    plain_rendering(offscreen)
    offscreen.open(data_file("asym.obj"))
    image = offscreen.snapshot()

    assert isinstance(image, np.ndarray)
    assert image.shape == (SIZE, SIZE, 4)
    assert image.dtype == np.uint8
    assert image.flags.c_contiguous
    assert tuple(image[0, 0]) == (0, 0, 0, 255)

    # asym.obj: a large triangle on top and a tiny one at the bottom.
    top = foreground_count(image, 0, SIZE // 2)
    bottom = foreground_count(image, SIZE // 2, SIZE)
    assert bottom > 0
    assert top > 10 * bottom, (top, bottom)


def test_snapshot_channel_order_and_transparency(offscreen: libsolid.Engine) -> None:
    offscreen.open(data_file("asym.obj"))
    offscreen.settings.background_color = [1.0, 0.0, 0.0]
    assert tuple(offscreen.snapshot()[0, 0]) == (255, 0, 0, 255)
    assert offscreen.snapshot(transparent_background=True)[0, 0, 3] == 0


def test_resize_changes_the_snapshot_shape(offscreen: libsolid.Engine) -> None:
    offscreen.open(data_file("asym.obj"))
    offscreen.render()
    offscreen.resize(120, 80)
    assert offscreen.snapshot().shape == (80, 120, 4)
    with pytest.raises(libsolid.Error):
        offscreen.resize(0, 80)


def test_snapshot_owns_its_memory(offscreen: libsolid.Engine) -> None:
    plain_rendering(offscreen)
    offscreen.open(data_file("asym.obj"))
    first = offscreen.snapshot()
    expected = first.copy()
    second = offscreen.snapshot()

    offscreen.close()
    del offscreen
    gc.collect()
    first[:] = 7  # writable, and independent of every other array
    assert (second == expected).all()
    assert second.ctypes.data != first.ctypes.data
    view = second[10:20, 10:20]
    del second
    gc.collect()
    assert (view == expected[10:20, 10:20]).all(), "a view keeps the pixels alive"


def test_save_snapshot_writes_a_png(offscreen: libsolid.Engine, tmp_path: Path) -> None:
    offscreen.open(data_file("asym.obj"))
    target = tmp_path / "snapshot.png"
    offscreen.save_snapshot(target)
    assert target.read_bytes().startswith(b"\x89PNG")
    with pytest.raises(libsolid.Error):
        offscreen.save_snapshot("/proc/solid/forbidden.png")


def test_camera_orbit_and_views(offscreen: libsolid.Engine) -> None:
    offscreen.open(data_file("asym.obj"))
    camera = offscreen.camera
    start = camera.pose
    assert isinstance(start, libsolid.CameraPose)

    camera.begin_gesture(libsolid.GestureKind.ORBIT, 100.0, 100.0)
    camera.update_gesture(150.0, 120.0)
    assert camera.pose.azimuth_deg == pytest.approx(-50.0 * 180.0 / SIZE)
    camera.end_gesture()
    assert camera.pose != start

    camera.set_standard_view(libsolid.StandardView.RIGHT)
    assert camera.pose.azimuth_deg == pytest.approx(90.0)
    camera.rotate(15.0)
    assert camera.pose.azimuth_deg == pytest.approx(105.0)
    camera.reset_view()
    assert camera.pose.azimuth_deg == pytest.approx(0.0)

    before = camera.pose.distance
    camera.scroll(2.0)
    assert before / camera.pose.distance == pytest.approx(1.1**2)

    assert camera.orthographic is False
    camera.orthographic = True
    assert camera.orthographic is True
    assert camera.pose.orthographic_half_height is not None
    camera.orthographic = False

    camera.pose = start
    assert camera.pose.distance == pytest.approx(start.distance)
    invalid = libsolid.CameraPose(distance=-1.0)
    with pytest.raises(libsolid.Error):
        camera.pose = invalid


def test_hundred_orbit_steps_do_not_roll(offscreen: libsolid.Engine) -> None:
    plain_rendering(offscreen)
    offscreen.open(data_file("asym.obj"))
    camera = offscreen.camera
    camera.begin_gesture(libsolid.GestureKind.ORBIT, 80.0, 80.0)
    x = y = 80.0
    for step in range(100):
        x += 0.9 * np.sin(step * 0.7) + 0.2
        y += 0.7 * np.cos(step * 1.3)
        camera.update_gesture(float(x), float(y))
    camera.end_gesture()
    pose = camera.pose
    orbited = offscreen.snapshot()

    with make_offscreen(SIZE, SIZE) as reference:
        plain_rendering(reference)
        reference.open(data_file("asym.obj"))
        reference.camera.pose = pose
        different = int(
            (np.abs(orbited.astype(int) - reference.snapshot().astype(int)) > 2).any(axis=2).sum()
        )
    assert different <= 5


# --- the GIL is released around blocking engine calls ---------------------------------------


def test_snapshot_releases_the_gil() -> None:
    make_offscreen(8, 8).close()  # skips the test when EGL is unavailable
    ready = threading.Event()
    done = threading.Event()
    failures: list[BaseException] = []
    duration = 0.0

    def render() -> None:
        # An engine is confined to the thread owning its OpenGL context: it lives and dies here.
        nonlocal duration
        try:
            with libsolid.Engine.create_offscreen(3000, 3000) as engine:
                engine.open(data_file("asym.obj"))
                engine.snapshot()  # warm-up
                ready.set()
                started = time.perf_counter()
                for _ in range(3):
                    engine.snapshot()
                duration = time.perf_counter() - started
        except BaseException as error:
            failures.append(error)
        finally:
            ready.set()
            done.set()

    thread = threading.Thread(target=render)
    thread.start()
    ready.wait(120)
    largest_gap = 0.0
    last = time.perf_counter()
    while not done.is_set():
        now = time.perf_counter()
        largest_gap = max(largest_gap, now - last)
        last = now
        time.sleep(0.0005)
    thread.join()
    assert not failures, failures
    if duration < 0.2:
        pytest.skip(f"rendering is too fast ({duration:.3f} s) to observe the GIL")
    assert largest_gap < duration / 3, (largest_gap, duration)


def test_load_error_survives_pickling() -> None:
    error = libsolid.LoadError("gone", libsolid.LoadErrorKind.MODEL_CLEARED)
    assert pickle.loads(pickle.dumps(error)).kind == libsolid.LoadErrorKind.MODEL_CLEARED
