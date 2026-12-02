"""Viewer: requests, events and the notifier, with headless and offscreen engines."""

from __future__ import annotations

import ctypes
import shutil
import sys
import threading
import time
from collections.abc import Callable
from pathlib import Path

import pytest

import libsolid
from conftest import data_file, make_offscreen


def make_models(directory: Path, count: int) -> list[Path]:
    """Copy cube.obj `count` times into `directory`."""
    models = []
    for index in range(count):
        target = directory / f"model{index}.obj"
        shutil.copy(data_file("cube.obj"), target)
        models.append(target)
    return models


def run_on_native_thread(function: Callable[[], object]) -> None:
    """Run `function` on a thread created by pthread_create, which Python knows nothing about."""
    libc = ctypes.CDLL(None)
    callback_type = ctypes.CFUNCTYPE(ctypes.c_void_p, ctypes.c_void_p)
    errors: list[BaseException] = []

    def entry(_argument: int | None) -> None:
        try:
            function()
        except BaseException as error:  # reported to the test thread
            errors.append(error)

    callback = callback_type(entry)
    thread = ctypes.c_ulong()
    assert libc.pthread_create(ctypes.byref(thread), None, callback, None) == 0
    libc.pthread_join.argtypes = [ctypes.c_ulong, ctypes.c_void_p]
    assert libc.pthread_join(thread, None) == 0
    if errors:
        raise errors[0]


def test_headless_event_flow(tmp_path: Path) -> None:
    models = make_models(tmp_path, 3)
    notified = threading.Event()
    calls: list[int] = []

    def notifier() -> None:
        calls.append(threading.get_ident())
        notified.set()

    with libsolid.Viewer() as viewer:
        viewer.set_notifier(notifier)
        viewer.attach_engine(libsolid.Engine.create_headless())
        assert viewer.has_graphics
        viewer.request_open(models[0])
        assert notified.is_set(), "the navigator event notifies immediately"

        assert viewer.needs_redraw
        assert viewer.render_frame() is False, "a headless engine draws nothing"
        assert not viewer.needs_redraw
        events = viewer.drain_events()
        assert viewer.drain_events() == []

        assert isinstance(events[0], libsolid.NavigatorChanged)
        loaded = [event for event in events if isinstance(event, libsolid.ModelLoaded)]
        assert len(loaded) == 1 and loaded[0].info.path == models[0]
        state = viewer.navigator_state
        assert (state.current, state.index, state.count) == (models[0], 0, 3)
        assert viewer.scene_model().model_path == models[0]

        assert viewer.request_next() is True
        assert viewer.request_next() is True
        viewer.render_frame()  # the two navigations are coalesced into the last one
        events = viewer.drain_events()
        loaded = [event for event in events if isinstance(event, libsolid.ModelLoaded)]
        assert [event.info.path for event in loaded] == [models[2]]
    assert viewer.closed


def test_events_work_with_isinstance_and_match(tmp_path: Path) -> None:
    model = make_models(tmp_path, 1)[0]
    viewer = libsolid.Viewer()
    viewer.attach_engine(libsolid.Engine.create_headless())
    viewer.request_open(model)
    viewer.request_open(data_file("truncated.ply"))
    viewer.request_set_option("no.such.option", True)
    viewer.render_frame()

    seen: set[str] = set()
    for event in viewer.drain_events():
        assert isinstance(event, libsolid.ViewerEvent)
        match event:
            case libsolid.NavigatorChanged(state):
                assert state.count >= 1
                seen.add("navigator")
            case libsolid.ModelLoaded(info):
                seen.add("loaded")
                assert info.path
            case libsolid.LoadFailed(path, error):
                assert path == data_file("truncated.ply")
                assert isinstance(error, libsolid.LoadError)
                assert error.kind == libsolid.LoadErrorKind.READER_FAILED
                seen.add("failed")
            case libsolid.OperationFailed(message):
                assert "no.such.option" in message
                seen.add("operation")
            case _:
                raise AssertionError(f"unexpected event {event!r}")
    assert seen == {"navigator", "failed", "operation"}, "only the last open request is loaded"
    viewer.close()


def test_a_missing_file_does_not_become_its_neighbor(tmp_path: Path) -> None:
    """The navigator shows the model that is loaded, not a neighbor of the file that is not."""
    a, c = make_models(tmp_path, 2)
    missing = tmp_path / "model0b.obj"  # sorts between model0.obj and model1.obj
    assert a.name < missing.name < c.name
    with libsolid.Viewer() as viewer:
        viewer.attach_engine(libsolid.Engine.create_headless())
        viewer.request_open(a)
        viewer.render_frame()
        viewer.drain_events()

        viewer.request_open(missing)
        viewer.render_frame()
        events = viewer.drain_events()
        failures = [event for event in events if isinstance(event, libsolid.LoadFailed)]
        assert [event.path for event in failures] == [missing]
        assert failures[0].error.kind == libsolid.LoadErrorKind.NOT_FOUND
        state = viewer.navigator_state
        assert (state.current, state.index, state.count) == (a, 0, 2)
        changes = [event for event in events if isinstance(event, libsolid.NavigatorChanged)]
        assert changes[-1].state == state
        assert viewer.scene_model().model_path == a

        assert viewer.request_next() is True
        viewer.render_frame()
        loaded = [e for e in viewer.drain_events() if isinstance(e, libsolid.ModelLoaded)]
        assert [event.info.path for event in loaded] == [c], "the successor is not skipped"
        assert viewer.navigator_state.current == c


def test_requests_are_kept_while_detached(tmp_path: Path) -> None:
    model = make_models(tmp_path, 1)[0]
    viewer = libsolid.Viewer()
    viewer.request_open(model)
    viewer.request_resize(64, 64)
    assert viewer.render_frame() is False
    assert not viewer.has_graphics
    assert viewer.needs_redraw
    viewer.attach_engine(libsolid.Engine.create_headless())
    viewer.render_frame()
    assert any(isinstance(event, libsolid.ModelLoaded) for event in viewer.drain_events())
    viewer.close()


def test_notifier_called_from_a_python_thread(tmp_path: Path) -> None:
    model = make_models(tmp_path, 1)[0]
    threads: set[int] = set()
    viewer = libsolid.Viewer()
    viewer.set_notifier(lambda: threads.add(threading.get_ident()))
    viewer.attach_engine(libsolid.Engine.create_headless())
    viewer.request_open(model)
    threads.clear()

    worker = threading.Thread(target=viewer.render_frame)
    worker.start()
    worker.join(30)
    assert not worker.is_alive()
    assert threads == {worker.ident}
    assert any(isinstance(event, libsolid.ModelLoaded) for event in viewer.drain_events())
    viewer.close()


def test_notifier_called_from_a_thread_python_did_not_create(tmp_path: Path) -> None:
    models = make_models(tmp_path, 2)
    calls: list[int] = []
    viewer = libsolid.Viewer()
    viewer.set_notifier(lambda: calls.append(threading.get_ident()))
    viewer.attach_engine(libsolid.Engine.create_headless())

    run_on_native_thread(lambda: viewer.request_open(models[0]))
    assert len(calls) == 1 and calls[0] != threading.get_ident()

    run_on_native_thread(
        lambda: viewer.render_frame() and None
    )  # the notifier runs inside render_frame
    assert len(calls) == 2
    assert any(isinstance(event, libsolid.ModelLoaded) for event in viewer.drain_events())
    viewer.close()


def test_exceptions_in_the_notifier_are_reported_and_swallowed(
    monkeypatch: pytest.MonkeyPatch, tmp_path: Path
) -> None:
    model = make_models(tmp_path, 1)[0]
    unraisable: list[BaseException | None] = []

    def hook(arguments: "sys.UnraisableHookArgs") -> None:
        unraisable.append(arguments.exc_value)

    monkeypatch.setattr(sys, "unraisablehook", hook)

    def failing() -> None:
        raise ValueError("notifier failure")

    viewer = libsolid.Viewer()
    viewer.set_notifier(failing)
    viewer.request_open(model)  # must not raise
    viewer.attach_engine(libsolid.Engine.create_headless())
    viewer.render_frame()  # must not raise either
    assert len(unraisable) >= 2
    assert all(isinstance(error, ValueError) for error in unraisable)
    assert any(isinstance(event, libsolid.ModelLoaded) for event in viewer.drain_events())
    viewer.close()


def test_set_notifier_validates_and_replaces(tmp_path: Path) -> None:
    models = make_models(tmp_path, 2)
    first: list[int] = []
    second: list[int] = []
    viewer = libsolid.Viewer()
    with pytest.raises(TypeError):
        viewer.set_notifier(42)  # type: ignore[arg-type]
    viewer.set_notifier(lambda: first.append(1))
    viewer.request_open(models[0])
    viewer.set_notifier(lambda: second.append(1))
    viewer.request_open(models[1])
    viewer.set_notifier(None)
    viewer.request_open(models[0])
    assert (len(first), len(second)) == (1, 1)
    viewer.close()


def test_notifier_may_replace_itself_and_drain_events(tmp_path: Path) -> None:
    models = make_models(tmp_path, 2)
    viewer = libsolid.Viewer()
    drained: list[libsolid.NavigatorChanged] = []

    def notifier() -> None:
        viewer.set_notifier(None)  # drops the very callable that is running
        drained.extend(
            event for event in viewer.drain_events() if isinstance(event, libsolid.NavigatorChanged)
        )

    viewer.set_notifier(notifier)
    viewer.request_open(models[0])
    viewer.request_open(models[1])
    assert len(drained) == 1
    viewer.close()


def test_concurrent_requests_and_frames_do_not_deadlock(tmp_path: Path) -> None:
    models = make_models(tmp_path, 4)
    viewer = libsolid.Viewer()
    delivered: list[int] = []
    viewer.set_notifier(lambda: delivered.append(1))
    viewer.attach_engine(libsolid.Engine.create_headless())
    stop = threading.Event()

    def gui() -> None:
        index = 0
        while not stop.is_set():
            viewer.request_open(models[index % len(models)])
            viewer.request_next()
            viewer.scroll(1.0)
            viewer.request_set_option("render.light.intensity", 1.5)
            viewer.drain_events()
            index += 1

    def gl() -> None:
        while not stop.is_set():
            viewer.render_frame()

    threads = [threading.Thread(target=gui) for _ in range(3)] + [threading.Thread(target=gl)]
    for thread in threads:
        thread.start()
    time.sleep(1.5)
    stop.set()
    for thread in threads:
        thread.join(30)
    assert not any(thread.is_alive() for thread in threads), "deadlock"
    assert delivered
    viewer.close()


def test_attach_graphics_without_a_context_raises_context_error() -> None:
    viewer = libsolid.Viewer()
    with pytest.raises(libsolid.ContextError) as excinfo:
        viewer.attach_graphics()
    assert type(excinfo.value) is libsolid.ContextError
    assert not viewer.has_graphics
    viewer.close()
    with pytest.raises(libsolid.Error, match="closed"):
        viewer.attach_graphics()


def test_attach_engine_misuse() -> None:
    viewer = libsolid.Viewer()
    engine = libsolid.Engine.create_headless()
    viewer.attach_engine(engine)
    with pytest.raises(libsolid.Error, match="viewer"):
        engine.settings.grid  # noqa: B018 - the engine now belongs to the viewer
    with pytest.raises(libsolid.Error, match="already attached"):
        viewer.attach_engine(libsolid.Engine.create_headless())
    with pytest.raises(libsolid.Error):
        libsolid.Viewer().attach_engine(engine)
    viewer.release_graphics()
    assert not viewer.has_graphics
    viewer.release_graphics()  # no effect
    viewer.close()
    viewer.close()  # idempotent


def test_offscreen_viewer_renders_and_survives_a_re_attach(tmp_path: Path) -> None:
    model = data_file("asym.obj")
    viewer = libsolid.Viewer()
    viewer.request_resize(96, 96)
    viewer.request_open(model)
    viewer.request_set_option("render.light.intensity", 2.0)
    light = viewer.request_add_light(libsolid.LightState(intensity=0.5))
    viewer.attach_engine(make_offscreen(32, 32))
    assert viewer.render_frame() is True

    events = viewer.drain_events()
    assert any(isinstance(event, libsolid.ModelLoaded) for event in events)
    scene = viewer.scene_model()
    assert scene.model_path == model
    assert scene.options == {"render.light.intensity": 2.0}
    assert [item.id for item in scene.lights] == [light]
    assert scene.camera is not None

    viewer.set_standard_view(libsolid.StandardView.RIGHT)
    viewer.render_frame()
    rotated = viewer.scene_model().camera
    assert rotated is not None and rotated.azimuth_deg == pytest.approx(90.0)

    viewer.release_graphics()
    assert not viewer.has_graphics
    assert viewer.scene_model().camera == rotated

    viewer.attach_engine(make_offscreen(32, 32))
    viewer.render_frame()
    events = viewer.drain_events()
    assert [e.info.path for e in events if isinstance(e, libsolid.ModelLoaded)] == [model]
    again = viewer.scene_model()
    assert again.options == scene.options and again.lights == scene.lights
    assert again.camera == rotated
    viewer.close()


def test_orbit_input_reaches_the_camera() -> None:
    viewer = libsolid.Viewer()
    viewer.request_resize(100, 100)
    viewer.request_open(data_file("asym.obj"))
    viewer.attach_engine(make_offscreen(32, 32))
    viewer.render_frame()
    before = viewer.scene_model().camera
    viewer.begin_gesture(libsolid.GestureKind.ORBIT, 10.0, 10.0)
    viewer.update_gesture(20.0, 10.0)
    viewer.update_gesture(30.0, 10.0)  # coalesced with the previous update
    viewer.end_gesture()
    viewer.render_frame()
    after = viewer.scene_model().camera
    assert before is not None and after is not None
    assert after.azimuth_deg != before.azimuth_deg
    viewer.close()


def test_context_manager_is_not_exceptional() -> None:
    viewer = libsolid.Viewer()
    viewer.__exit__(None, None, None)
    assert viewer.closed


def test_an_engine_adopted_by_a_viewer_is_unusable_directly() -> None:
    engine = libsolid.Engine.create_headless()
    viewer = libsolid.Viewer()
    viewer.attach_engine(engine)
    assert engine.closed
    with pytest.raises(libsolid.Error, match="viewer"):
        engine.open(data_file("cube.obj"))
    viewer.close()
