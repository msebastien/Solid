"""Lifetime, closing and garbage collection of engines, proxies and viewers."""

from __future__ import annotations

import gc
import os
import subprocess
import sys
import textwrap
import threading
import time
import weakref
from pathlib import Path

import pytest

import libsolid
from conftest import attach_offscreen, data_file, make_offscreen, settle


def test_engine_context_manager_closes() -> None:
    with libsolid.Engine.create_headless() as engine:
        assert not engine.closed
        settings = engine.settings
        settings.grid = True
    assert engine.closed
    with pytest.raises(libsolid.Error, match="closed"):
        settings.grid = False
    engine.close()  # idempotent


def test_proxies_fail_cleanly_after_the_engine_is_closed() -> None:
    engine = make_offscreen(64, 64)
    engine.open(data_file("asym.obj"))
    camera = engine.camera
    settings = engine.settings
    engine.close()

    operations = [
        lambda: camera.scroll(1.0),
        lambda: camera.pose,
        lambda: camera.reset_view(),
        lambda: setattr(camera, "orthographic", True),
        lambda: camera.begin_gesture(libsolid.GestureKind.PAN, 1.0, 1.0),
        lambda: settings.skybox,
        lambda: settings.get("render.grid.enable"),
        lambda: settings.add_light(libsolid.LightState()),
        lambda: settings.lights,
        lambda: engine.camera,
        lambda: engine.open(data_file("cube.obj")),
        lambda: engine.snapshot(),
        engine.render,
        engine.scene_model,
    ]
    for operation in operations:
        with pytest.raises(libsolid.Error) as excinfo:
            operation()
        assert type(excinfo.value) is libsolid.Error
        assert "closed" in str(excinfo.value)
    assert engine.closed


def test_proxies_keep_the_engine_alive_after_the_python_engine_is_dropped() -> None:
    engine = libsolid.Engine.create_headless()
    settings = engine.settings
    reference = weakref.ref(engine)
    del engine
    gc.collect()
    assert reference() is None
    settings.light_intensity = 2.0  # the state is shared: no dangling pointer
    assert settings.light_intensity == 2.0
    del settings
    gc.collect()


def test_closing_an_engine_while_another_thread_uses_it_is_safe() -> None:
    engine = libsolid.Engine.create_headless()
    settings = engine.settings
    started = threading.Event()
    failures: list[BaseException] = []
    outcome: list[str] = []

    def use() -> None:
        try:
            started.set()
            while True:
                settings.light_intensity = 1.5
                assert settings.light_intensity == 1.5
        except libsolid.Error:
            outcome.append("clean error")  # closed meanwhile: the expected outcome
        except BaseException as error:
            failures.append(error)

    thread = threading.Thread(target=use)
    thread.start()
    started.wait()
    time.sleep(0.05)
    engine.close()
    thread.join(60)
    assert not thread.is_alive() and not failures
    assert outcome == ["clean error"]


def test_viewer_without_close_is_collected() -> None:
    viewer = libsolid.Viewer()
    reference = weakref.ref(viewer)
    del viewer
    assert reference() is None, "no cycle: reference counting alone frees it"


def test_viewer_with_a_self_referencing_notifier_is_collected() -> None:
    def build() -> weakref.ref[libsolid.Viewer]:
        viewer = libsolid.Viewer()
        viewer.set_notifier(lambda: viewer.drain_events())  # Viewer -> callable -> Viewer
        return weakref.ref(viewer)

    reference = build()
    gc.collect()
    assert reference() is None, "the cycle through the notifier is visible to the GC"


def test_collected_viewer_with_an_attached_engine_does_not_crash(tmp_path: Path) -> None:
    viewer = libsolid.Viewer()
    attach_offscreen(viewer)
    viewer.request_open(data_file("asym.obj"))
    settle(viewer)
    reference = weakref.ref(viewer)
    del viewer
    gc.collect()
    assert reference() is None


def test_notifier_keeps_working_after_the_viewer_was_collected() -> None:
    calls: list[int] = []
    viewer = libsolid.Viewer()
    viewer.set_notifier(lambda: calls.append(1))
    viewer.request_open(data_file("cube.obj"))
    assert calls == [1]
    del viewer
    gc.collect()
    assert calls == [1]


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


def test_interpreter_shutdown_with_a_live_viewer_is_clean() -> None:
    data = str(data_file("cube.obj"))
    result = run_script(f"""
        import libsolid
        viewer = libsolid.Viewer()
        viewer.set_notifier(lambda: viewer.drain_events())  # global, cyclic, never closed
        viewer.attach_engine(libsolid.Engine.create_headless())
        viewer.request_open({data!r})
        assert viewer.wait_until_idle(60)
        engine = libsolid.Engine.create_headless()
        settings = engine.settings
        """)
    assert result.returncode == 0, result.stderr
    assert "Traceback" not in result.stderr and "Fatal" not in result.stderr, result.stderr


def test_notifier_firing_while_the_interpreter_exits_does_not_hang_or_crash() -> None:
    data = str(data_file("cube.obj"))
    result = run_script(f"""
        import threading, time
        import libsolid
        viewer = libsolid.Viewer()
        viewer.set_notifier(lambda: None)
        started = threading.Event()

        def keep_requesting():
            started.set()
            while True:
                viewer.request_open({data!r})

        thread = threading.Thread(target=keep_requesting, daemon=True)
        thread.start()
        started.wait()
        time.sleep(0.2)
        """)
    assert result.returncode == 0, result.stderr
    assert "Fatal" not in result.stderr, result.stderr


def test_close_racing_with_attach_never_leaves_an_engine_in_a_closed_viewer() -> None:
    """close() and attach_engine() from two threads: a closed viewer holds no engine."""
    rounds = 400
    leaked: list[int] = []
    for round_number in range(rounds):
        viewer = libsolid.Viewer()
        engine = libsolid.Engine.create_headless()
        barrier = threading.Barrier(2)
        refused: list[BaseException] = []

        def attach(
            viewer: libsolid.Viewer = viewer,
            engine: libsolid.Engine = engine,
            barrier: threading.Barrier = barrier,
            refused: list[BaseException] = refused,
        ) -> None:
            barrier.wait()
            try:
                viewer.attach_engine(engine)
            except libsolid.Error as error:
                refused.append(error)

        def close(viewer: libsolid.Viewer = viewer, barrier: threading.Barrier = barrier) -> None:
            barrier.wait()
            viewer.close()

        threads = [threading.Thread(target=attach), threading.Thread(target=close)]
        for thread in threads:
            thread.start()
        for thread in threads:
            thread.join(30)
        assert not any(thread.is_alive() for thread in threads), "deadlock"
        assert viewer.closed
        # An attach that won is being released: that completes on its own.
        viewer.wait_until_idle(30)
        if viewer.has_graphics:
            leaked.append(round_number)
        for error in refused:
            assert "closed" in str(error)
        engine.close()
    assert not leaked, f"closed viewers that still held an engine, in rounds {leaked}"
