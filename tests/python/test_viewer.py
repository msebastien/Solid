"""Viewer: requests, events and the notifier, with headless and offscreen engines."""

from __future__ import annotations

import ctypes
import os
import shutil
import subprocess
import sys
import textwrap
import threading
import time
from collections.abc import Callable
from pathlib import Path

import pytest

import libsolid
from conftest import attach_offscreen, data_file, make_offscreen, settle, write_large_model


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


class ThreadLog:
    """A notifier that records the threads calling it (the render thread among them)."""

    def __init__(self) -> None:
        self._lock = threading.Lock()
        self._idents: list[int] = []

    def __call__(self) -> None:
        with self._lock:
            self._idents.append(threading.get_ident())

    @property
    def idents(self) -> list[int]:
        """The calling thread of every call so far, oldest first."""
        with self._lock:
            return list(self._idents)


class NotifierGate:
    """A notifier that holds the render thread in it until :meth:`open`.

    The calls made on the thread that created the gate (a request notifies at once) pass.
    """

    def __init__(self) -> None:
        self._owner = threading.get_ident()
        self._opened = threading.Event()
        self.entered = threading.Event()

    def __call__(self) -> None:
        if threading.get_ident() != self._owner:
            self.entered.set()
            self._opened.wait(30)

    def open(self) -> None:
        """Let the render thread go, now and from now on."""
        self._opened.set()


def run_script(source: str) -> subprocess.CompletedProcess[str]:
    """Run a Python program in a child process with the environment of the tests."""
    return subprocess.run(
        [sys.executable, "-c", textwrap.dedent(source)],
        env=dict(os.environ),
        capture_output=True,
        text=True,
        timeout=120,
        check=False,
    )


def test_headless_event_flow(tmp_path: Path) -> None:
    models = make_models(tmp_path, 3)
    notified = threading.Event()

    with libsolid.Viewer() as viewer:
        viewer.set_notifier(notified.set)
        viewer.attach_engine(libsolid.Engine.create_headless())
        assert viewer.has_graphics
        viewer.request_open(models[0])
        assert notified.is_set(), "the navigator event notifies immediately"

        settle(viewer)
        assert viewer.present_frame() is False, "a headless engine draws nothing"
        assert not viewer.needs_redraw, "there is nothing to present without a toolkit context"
        events = viewer.drain_events()
        assert viewer.drain_events() == []

        assert isinstance(events[0], libsolid.NavigatorChanged)
        loaded = [event for event in events if isinstance(event, libsolid.ModelLoaded)]
        assert len(loaded) == 1 and loaded[0].info.path == models[0]
        state = viewer.navigator_state
        assert (state.current, state.index, state.count) == (models[0], 0, 3)
        assert viewer.scene_model().model_path == models[0]

        # Requests made without graphics are kept, and coalesced into the last one.
        viewer.release_graphics()
        settle(viewer)
        assert not viewer.has_graphics
        assert viewer.request_next() is True
        assert viewer.request_next() is True
        viewer.drain_events()
        viewer.attach_engine(libsolid.Engine.create_headless())
        settle(viewer)
        loaded = [e for e in viewer.drain_events() if isinstance(e, libsolid.ModelLoaded)]
        # The restored model first, then the only navigation that is left.
        assert [event.info.path for event in loaded] == [models[0], models[2]]
    assert viewer.closed


def test_events_work_with_isinstance_and_match(tmp_path: Path) -> None:
    model = make_models(tmp_path, 1)[0]
    viewer = libsolid.Viewer()
    viewer.request_open(model)
    viewer.request_open(data_file("truncated.ply"))
    viewer.request_set_option("no.such.option", True)
    viewer.attach_engine(libsolid.Engine.create_headless())
    settle(viewer)
    assert not viewer.is_loading, "a failed load is over"

    seen: set[str] = set()
    for event in viewer.drain_events():
        assert isinstance(event, libsolid.ViewerEvent)
        match event:
            case libsolid.NavigatorChanged(state):
                assert state.count >= 1
                seen.add("navigator")
            case libsolid.LoadStarted(path):
                assert path == data_file("truncated.ply")
                assert "failed" not in seen, "published before the outcome"
                seen.add("started")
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
    expected = {"navigator", "started", "failed", "operation"}
    assert seen == expected, "only the last open request is loaded"
    viewer.close()


def test_is_loading_lasts_from_the_request_to_the_outcome(tmp_path: Path) -> None:
    """Also while detached; a release ends it, an attach with a model to restore begins it."""
    model = make_models(tmp_path, 1)[0]
    outcome_types = (libsolid.LoadStarted, libsolid.ModelLoaded)
    with libsolid.Viewer() as viewer:
        assert not viewer.is_loading
        viewer.request_open(model)
        assert viewer.is_loading, "a request queued before the first attach counts"
        viewer.attach_engine(libsolid.Engine.create_headless())
        settle(viewer)
        assert not viewer.is_loading
        started, loaded = [e for e in viewer.drain_events() if isinstance(e, outcome_types)]
        assert isinstance(started, libsolid.LoadStarted) and started.path == model
        assert isinstance(loaded, libsolid.ModelLoaded) and loaded.info.path == model
        assert str(model) in repr(started)

        viewer.release_graphics()
        assert not viewer.is_loading
        settle(viewer)

        gate = NotifierGate()  # holds the render thread before it restores the model
        viewer.set_notifier(gate)
        try:
            viewer.attach_engine(libsolid.Engine.create_headless())
            assert viewer.is_loading, "the model is going to be restored"
        finally:
            gate.open()
        settle(viewer)
        assert not viewer.is_loading
        restored = [type(e) for e in viewer.drain_events() if isinstance(e, outcome_types)]
        assert restored == [libsolid.LoadStarted, libsolid.ModelLoaded]


def test_is_loading_has_no_gap_between_consecutive_loads(tmp_path: Path) -> None:
    first, second = make_models(tmp_path, 2)
    outcomes: list[tuple[Path, bool]] = []
    viewer = libsolid.Viewer()

    def notifier() -> None:
        for event in viewer.drain_events():
            match event:
                case libsolid.LoadStarted(path) if path == first:
                    viewer.request_open(second)  # while the first one is being loaded
                case libsolid.ModelLoaded(info):
                    outcomes.append((info.path, viewer.is_loading))

    viewer.set_notifier(notifier)
    viewer.request_open(first)
    viewer.attach_engine(libsolid.Engine.create_headless())
    settle(viewer)
    assert outcomes == [(first, True), (second, False)]
    viewer.close()


def test_is_loading_is_false_once_the_graphics_failed(tmp_path: Path) -> None:
    model = make_models(tmp_path, 1)[0]
    viewer = libsolid.Viewer()
    viewer.request_open(model)
    assert viewer.is_loading
    viewer.attach_offscreen(0, 0)  # the engine cannot be created
    assert viewer.wait_until_idle(30) is False
    assert viewer.graphics_error is not None and not viewer.is_loading
    viewer.request_open(model)
    assert not viewer.is_loading, "nothing is ever going to load it"
    viewer.close()


def test_a_missing_file_does_not_become_its_neighbor(tmp_path: Path) -> None:
    """The navigator shows the model that is loaded, not a neighbor of the file that is not."""
    a, c = make_models(tmp_path, 2)
    missing = tmp_path / "model0b.obj"  # sorts between model0.obj and model1.obj
    assert a.name < missing.name < c.name
    with libsolid.Viewer() as viewer:
        viewer.attach_engine(libsolid.Engine.create_headless())
        viewer.request_open(a)
        settle(viewer)
        viewer.drain_events()

        viewer.request_open(missing)
        settle(viewer)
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
        settle(viewer)
        loaded = [e for e in viewer.drain_events() if isinstance(e, libsolid.ModelLoaded)]
        assert [event.info.path for event in loaded] == [c], "the successor is not skipped"
        assert viewer.navigator_state.current == c


def test_requests_are_kept_while_detached(tmp_path: Path) -> None:
    model = make_models(tmp_path, 1)[0]
    viewer = libsolid.Viewer()
    viewer.request_open(model)
    viewer.request_resize(64, 64)
    assert viewer.present_frame() is False
    assert not viewer.has_graphics
    assert not viewer.needs_redraw
    assert viewer.wait_until_idle(0) is False, "nothing applies the requests"
    viewer.attach_engine(libsolid.Engine.create_headless())
    settle(viewer)
    assert any(isinstance(event, libsolid.ModelLoaded) for event in viewer.drain_events())
    viewer.close()


def test_notifier_called_from_the_requesting_and_the_render_thread(tmp_path: Path) -> None:
    model = make_models(tmp_path, 1)[0]
    log = ThreadLog()
    viewer = libsolid.Viewer()
    viewer.set_notifier(log)
    viewer.attach_engine(libsolid.Engine.create_headless())

    worker = threading.Thread(target=viewer.request_open, args=(model,))
    worker.start()
    worker.join(30)
    assert not worker.is_alive()
    settle(viewer)

    idents = set(log.idents)
    assert worker.ident in idents, "the navigator event, on the requesting thread"
    assert idents - {worker.ident, threading.get_ident()}, "the load, on the render thread"
    assert threading.get_ident() not in idents
    assert any(isinstance(event, libsolid.ModelLoaded) for event in viewer.drain_events())
    viewer.close()


def test_notifier_called_from_a_thread_python_did_not_create(tmp_path: Path) -> None:
    models = make_models(tmp_path, 2)
    log = ThreadLog()
    native: list[int] = []
    viewer = libsolid.Viewer()
    viewer.set_notifier(log)
    viewer.attach_engine(libsolid.Engine.create_headless())

    def request() -> None:
        native.append(threading.get_ident())
        viewer.request_open(models[0])

    run_on_native_thread(request)
    settle(viewer)

    idents = set(log.idents)
    assert native[0] != threading.get_ident() and native[0] in idents
    # The render thread of libsolid was not created by Python either.
    assert idents - {native[0], threading.get_ident()}
    assert any(isinstance(event, libsolid.ModelLoaded) for event in viewer.drain_events())
    viewer.close()


def test_exceptions_in_the_notifier_are_reported_and_swallowed(
    monkeypatch: pytest.MonkeyPatch, tmp_path: Path
) -> None:
    model = make_models(tmp_path, 1)[0]
    unraisable: list[BaseException | None] = []

    def hook(arguments: "sys.UnraisableHookArgs") -> None:
        unraisable.append(arguments.exc_value)  # list.append is atomic

    monkeypatch.setattr(sys, "unraisablehook", hook)

    def failing() -> None:
        raise ValueError("notifier failure")

    viewer = libsolid.Viewer()
    viewer.set_notifier(failing)
    viewer.request_open(model)  # must not raise
    viewer.attach_engine(libsolid.Engine.create_headless())
    settle(viewer)  # the render thread survives its notifier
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
            viewer.present_frame()

    threads = [threading.Thread(target=gui) for _ in range(3)] + [threading.Thread(target=gl)]
    for thread in threads:
        thread.start()
    time.sleep(1.5)
    stop.set()
    for thread in threads:
        thread.join(30)
    assert not any(thread.is_alive() for thread in threads), "deadlock"
    settle(viewer)
    assert delivered
    viewer.close()


def test_attach_graphics_without_a_context_raises_context_error() -> None:
    viewer = libsolid.Viewer()
    viewer.request_open(data_file("cube.obj"))
    assert viewer.is_loading
    with pytest.raises(libsolid.ContextError) as excinfo:
        viewer.attach_graphics()
    assert type(excinfo.value) is libsolid.ContextError
    assert not viewer.has_graphics
    assert not viewer.is_loading, "without a context nothing is going to be loaded"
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
    with pytest.raises(libsolid.Error, match="already attached"):
        viewer.attach_offscreen(32, 32)
    with pytest.raises(libsolid.Error):
        libsolid.Viewer().attach_engine(engine)
    viewer.release_graphics()
    settle(viewer)
    assert not viewer.has_graphics
    viewer.release_graphics()  # no effect
    viewer.close()
    viewer.close()  # idempotent
    with pytest.raises(libsolid.Error, match="closed"):
        viewer.attach_offscreen(32, 32)


def test_attach_engine_refuses_and_keeps_an_engine_with_a_context() -> None:
    engine = make_offscreen(32, 32)
    viewer = libsolid.Viewer()
    with pytest.raises(libsolid.Error, match="only a headless engine"):
        viewer.attach_engine(engine)
    assert not viewer.has_graphics
    engine.open(data_file("asym.obj"))  # still usable on this thread
    engine.close()
    viewer.close()


def test_offscreen_viewer_renders_and_survives_a_re_attach() -> None:
    model = data_file("asym.obj")
    viewer = libsolid.Viewer()
    viewer.request_resize(96, 96)
    viewer.request_open(model)
    viewer.request_set_option("render.light.intensity", 2.0)
    light = viewer.request_add_light(libsolid.LightState(intensity=0.5))
    attach_offscreen(viewer)
    assert viewer.present_frame() is False, "nothing to present without a toolkit context"
    assert not viewer.needs_redraw

    events = viewer.drain_events()
    assert any(isinstance(event, libsolid.ModelLoaded) for event in events)
    scene = viewer.scene_model()
    assert scene.model_path == model
    assert scene.options == {"render.light.intensity": 2.0}
    assert [item.id for item in scene.lights] == [light]
    assert scene.camera is not None

    viewer.set_standard_view(libsolid.StandardView.RIGHT)
    settle(viewer)
    rotated = viewer.scene_model().camera
    assert rotated is not None and rotated.azimuth_deg == pytest.approx(90.0)

    viewer.release_graphics()
    assert viewer.release_requested
    settle(viewer)
    assert not viewer.has_graphics
    assert viewer.scene_model().camera == rotated

    attach_offscreen(viewer)
    assert not viewer.release_requested
    events = viewer.drain_events()
    assert [e.info.path for e in events if isinstance(e, libsolid.ModelLoaded)] == [model]
    again = viewer.scene_model()
    assert again.options == scene.options and again.lights == scene.lights
    assert again.camera == rotated
    viewer.close()


def test_snapshot_runs_on_the_render_thread_after_the_earlier_requests() -> None:
    viewer = libsolid.Viewer()
    with pytest.raises(libsolid.Error, match="no graphics"):
        viewer.snapshot()
    attach_offscreen(viewer, 64, 48)
    viewer.request_set_option("render.background.color", [1.0, 0.0, 0.0])
    viewer.request_set_option("render.effect.tone_mapping", False)
    image = viewer.snapshot()  # no settle: it comes after the options
    assert image.shape == (48, 64, 4)
    assert tuple(image[0, 0]) == (255, 0, 0, 255)
    assert viewer.snapshot(transparent_background=True)[0, 0, 3] == 0
    viewer.release_graphics()
    with pytest.raises(libsolid.Error):
        viewer.snapshot()
    viewer.close()


def test_orbit_input_reaches_the_camera() -> None:
    viewer = libsolid.Viewer()
    viewer.request_resize(100, 100)
    viewer.request_open(data_file("asym.obj"))
    attach_offscreen(viewer)
    before = viewer.scene_model().camera
    viewer.begin_gesture(libsolid.GestureKind.ORBIT, 10.0, 10.0)
    viewer.update_gesture(20.0, 10.0)
    viewer.update_gesture(30.0, 10.0)  # coalesced with the previous update
    viewer.end_gesture()
    settle(viewer)
    after = viewer.scene_model().camera
    assert before is not None and after is not None
    assert after.azimuth_deg != before.azimuth_deg
    viewer.close()


def test_has_graphics_stays_true_until_the_release_is_complete(tmp_path: Path) -> None:
    model = make_models(tmp_path, 1)[0]
    gate = NotifierGate()
    viewer = libsolid.Viewer()
    viewer.set_notifier(gate)
    viewer.attach_engine(libsolid.Engine.create_headless())
    try:
        viewer.request_open(model)
        assert gate.entered.wait(30)  # the render thread is now busy, in the notifier
        assert not viewer.release_requested
        viewer.release_graphics()  # returns without waiting for it
        assert viewer.release_requested
        assert viewer.has_graphics
        assert viewer.wait_until_idle(0.05) is False
    finally:
        gate.open()
    settle(viewer)
    assert not viewer.has_graphics
    assert viewer.scene_model().model_path == model, "the scene was saved"
    viewer.close()


def test_close_while_the_notifier_is_running_returns_at_once(tmp_path: Path) -> None:
    model = make_models(tmp_path, 1)[0]
    gate = NotifierGate()
    viewer = libsolid.Viewer()
    viewer.set_notifier(gate)
    viewer.attach_engine(libsolid.Engine.create_headless())
    try:
        viewer.request_open(model)
        assert gate.entered.wait(30)
        closer = threading.Thread(target=viewer.close)
        closer.start()
        closer.join(10)
        assert not closer.is_alive(), "close() waits for the notifier or the render thread"
    finally:
        gate.open()
    assert viewer.closed
    settle(viewer)
    assert not viewer.has_graphics


def test_closing_while_the_notifier_keeps_firing_does_not_deadlock(tmp_path: Path) -> None:
    """close() races with a notifier that uses the viewer, and closes it too, from any thread."""
    model = make_models(tmp_path, 1)[0]
    for round_number in range(60):
        viewer = libsolid.Viewer()
        main = threading.get_ident()
        fired = threading.Event()

        def notifier(
            viewer: libsolid.Viewer = viewer,
            round_number: int = round_number,
            fired: threading.Event = fired,
        ) -> None:
            fired.set()
            viewer.drain_events()
            viewer.present_frame()  # takes the lock that close() takes
            assert viewer.needs_redraw is False
            if round_number % 2 and threading.get_ident() != main:
                viewer.close()  # from the render thread, against the one below

        viewer.set_notifier(notifier)
        viewer.attach_engine(libsolid.Engine.create_headless())
        viewer.request_open(model)
        assert fired.wait(10)

        closer = threading.Thread(target=viewer.close)
        closer.start()
        for _ in range(20):
            viewer.request_set_option("render.light.intensity", 1.5)
        closer.join(20)
        assert not closer.is_alive(), f"deadlock in round {round_number}"
        assert viewer.closed
        assert viewer.wait_until_idle(20)
        assert not viewer.has_graphics


def test_a_failure_of_the_graphics_is_reported_once_and_latched() -> None:
    log = ThreadLog()
    viewer = libsolid.Viewer()
    viewer.set_notifier(log)
    viewer.attach_offscreen(0, 0)  # the engine cannot be created, whatever the machine has
    assert viewer.wait_until_idle(30) is False
    deadline = time.monotonic() + 30
    while not log.idents and time.monotonic() < deadline:
        time.sleep(0.01)  # the end of a failed thread is announced after its state changed

    events = viewer.drain_events()
    assert len(events) == 1
    match events[0]:
        case libsolid.GraphicsFailed(message):
            assert "size must be positive" in message
        case _:
            raise AssertionError(f"unexpected event {events[0]!r}")
    assert isinstance(events[0], libsolid.ViewerEvent)
    assert viewer.graphics_error == message and message in repr(events[0])
    assert not viewer.has_graphics and not viewer.needs_redraw
    assert viewer.present_frame() is False

    engine = libsolid.Engine.create_headless()
    with pytest.raises(libsolid.Error, match="failed"):
        viewer.attach_engine(engine)
    assert not engine.closed, "a refused engine is kept"
    engine.close()
    with pytest.raises(libsolid.Error, match="failed"):
        viewer.attach_offscreen(32, 32)
    with pytest.raises((libsolid.Error, libsolid.ContextError)):
        viewer.attach_graphics()
    with pytest.raises(libsolid.Error):
        viewer.snapshot()
    assert viewer.drain_events() == [] and viewer.graphics_error == message
    viewer.close()


def test_joining_the_render_threads_is_final() -> None:
    """In a child process: nothing can be attached after the join, in the whole process."""
    result = run_script("""
        import libsolid
        attached = libsolid.Viewer()
        attached.attach_engine(libsolid.Engine.create_headless())
        libsolid.Runtime.join_render_threads()
        libsolid.Runtime.join_render_threads()  # idempotent
        assert not attached.has_graphics

        late = libsolid.Viewer()
        late.attach_engine(libsolid.Engine.create_headless())
        assert not late.is_loading
        [event] = late.drain_events()
        assert isinstance(event, libsolid.GraphicsFailed), event
        assert "shutting down" in event.message == late.graphics_error, event
        assert not late.has_graphics
        late.request_open("model.obj")
        assert not late.is_loading
        try:
            late.attach_engine(libsolid.Engine.create_headless())
        except libsolid.Error:
            print("refused")

        # The first attach of a viewer does not raise, but the engine is destroyed.
        engine = libsolid.Engine.create_headless()
        libsolid.Viewer().attach_engine(engine)
        try:
            engine.render()
        except libsolid.Error as error:
            assert "destroyed" in str(error), error
            print("destroyed")
        """)
    assert result.returncode == 0, result.stderr
    assert result.stdout.split() == ["refused", "destroyed"], result.stderr


@pytest.mark.parametrize("kind", ["headless", "offscreen"])
def test_interpreter_exit_with_a_load_in_flight_is_clean(kind: str, tmp_path: Path) -> None:
    """The viewer is not closed and the model still loading: atexit waits for the thread."""
    if kind == "offscreen":
        make_offscreen(8, 8).close()  # skips without EGL
    model = write_large_model(tmp_path / "large.obj")
    large = str(model)
    attach = {
        "headless": "viewer.attach_engine(libsolid.Engine.create_headless())",
        "offscreen": "viewer.attach_offscreen(64, 64)",
    }[kind]
    result = run_script(f"""
        import atexit, time

        def after_the_join():  # registered before libsolid's, so run after it
            print("has_graphics", viewer.has_graphics, flush=True)
            print("waited", time.monotonic() - left > 0.2, flush=True)

        atexit.register(after_the_join)
        import libsolid

        viewer = libsolid.Viewer()
        viewer.set_notifier(lambda: viewer.drain_events())
        viewer.request_resize(64, 64)
        {attach}
        assert viewer.wait_until_idle(60), viewer.graphics_error
        viewer.request_open({large!r})
        time.sleep(0.4)
        print("in flight", not viewer.wait_until_idle(0), flush=True)
        left = time.monotonic()
        """)
    model.unlink()  # large, and pytest keeps the directories of its last runs
    assert result.returncode == 0, result.stderr
    assert result.stdout.split("\n")[:3] == [
        "in flight True",
        "has_graphics False",
        "waited True",
    ], result.stdout
    assert not result.stderr, result.stderr


def test_a_closed_viewer_is_never_notified_again(tmp_path: Path) -> None:
    model = make_models(tmp_path, 1)[0]
    viewer = libsolid.Viewer()
    viewer.close()
    calls: list[int] = []
    with pytest.raises(libsolid.Error, match="closed"):
        viewer.set_notifier(lambda: calls.append(1))
    viewer.set_notifier(None)  # accepted, like a second close()
    viewer.request_open(model)  # notifies on this thread, if there is a notifier
    assert calls == []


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
