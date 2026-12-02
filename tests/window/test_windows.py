"""Real window tests: libsolid rendering from Python in GTK4 and Qt Quick windows.

Each app (gtk_window.py, qt_window.py) runs in its own subprocess, so GTK and Qt are never
loaded together, with a hard timeout. The apps do the 8 steps of spikes/PLAN.md ("Window
tests") and report them on one ``RESULT`` line. A window briefly appears on the desktop.

A test is skipped, with the reason, only when the display server or the toolkit (with its
Python bindings) is missing. A skip is NOT a pass: the gate is ``ctest -L window`` with
nothing skipped.

The apps run with the first interpreter that provides the toolkit: ``SOLID_WINDOW_PYTHON``, the
interpreter running pytest, then ``/usr/bin/python3``. The toolkits are system packages and a
virtual environment normally does not see them; the interpreter must also provide numpy and
pydantic, and the environment (PYTHONPATH) must lead to the built libsolid.
"""

from __future__ import annotations

import functools
import json
import os
import re
import signal
import socket
import subprocess
import sys
from pathlib import Path
from typing import Any

import pytest

HERE = Path(__file__).resolve().parent
HARD_TIMEOUT = 120.0
"""Seconds after which an app is killed. The app has its own, shorter, timeout."""
APP_TIMEOUT = 45.0

TOOLKIT_PROBES = {
    "gtk": (
        "import gi; gi.require_version('Gtk', '4.0'); gi.require_version('Gdk', '4.0'); "
        "gi.require_version('Graphene', '1.0'); gi.require_version('Adw', '1'); "
        "from gi.repository import Gtk, Gdk, Graphene, Adw"
    ),
    "qt": "import shiboken6; from PySide6 import QtGui, QtQml, QtQuick, QtOpenGL",
}

# Messages that fail a run even if the app exited with status 0.
FORBIDDEN_OUTPUT = (
    "libsolid: warning",  # an engine was leaked: released without its context current
    "nanobind: leaked",  # a libsolid object outlived the interpreter
    "Traceback (most recent call last)",
    "-CRITICAL **",  # GLib/GTK criticals
    "QObject::",  # Qt: destroyed/moved across threads, bad timers...
    "QQuickWindow",  # Qt Quick scene graph errors
    "OpenGL error",
    "ReferenceError",
)


def _environment(extra: dict[str, str]) -> dict[str, str]:
    """Environment of an app: the inherited one without any toolkit override, plus ``extra``."""
    env = {
        name: value
        for name, value in os.environ.items()
        if not name.startswith(("GDK_", "GSK_", "QT_", "QSG_", "QML"))
        and name not in ("LD_PRELOAD", "PYTHONSTARTUP")
    }
    env.setdefault("GLIBC_TUNABLES", "glibc.rtld.optional_static_tls=4096")
    env["PYTHONDONTWRITEBYTECODE"] = "1"
    env["PYTHONUNBUFFERED"] = "1"
    stagings = [
        os.environ[name]
        for name in ("SOLID_PYTHON_STAGING", "SOLID_COMMON_STAGING", "SOLID_GTK_STAGING")
        if os.environ.get(name)
    ]
    if stagings:
        env["PYTHONPATH"] = os.pathsep.join(
            part for part in (*stagings, env.get("PYTHONPATH", "")) if part
        )
    env.update(extra)
    return env


@functools.cache
def _find_python(toolkit: str) -> tuple[str | None, str]:
    """Return the first interpreter that imports the toolkit, or None with the reason."""
    candidates: list[str] = []
    for candidate in (os.environ.get("SOLID_WINDOW_PYTHON"), sys.executable, "/usr/bin/python3"):
        if candidate and candidate not in candidates and Path(candidate).exists():
            candidates.append(candidate)
    failures: list[str] = []
    for candidate in candidates:
        probe = subprocess.run(
            [candidate, "-c", TOOLKIT_PROBES[toolkit]],
            env=_environment({}),
            capture_output=True,
            text=True,
            timeout=60,
            check=False,
        )
        if probe.returncode == 0:
            return candidate, ""
        last_line = (probe.stderr.strip().splitlines() or ["no output"])[-1]
        failures.append(f"{candidate}: {last_line}")
    return None, "; ".join(failures) or "no interpreter found"


def _wayland_unavailable() -> str | None:
    name = os.environ.get("WAYLAND_DISPLAY")
    if not name:
        return "WAYLAND_DISPLAY is not set (no Wayland session)"
    path = (
        Path(name) if name.startswith("/") else Path(os.environ.get("XDG_RUNTIME_DIR", "")) / name
    )
    if not path.is_socket():
        return f"the Wayland socket {path} does not exist"
    return None


def _x11_unavailable() -> str | None:
    display = os.environ.get("DISPLAY")
    if not display:
        return "DISPLAY is not set (no X11 or XWayland server)"
    match = re.fullmatch(r"[^:]*:(\d+)(\.\d+)?", display)
    if match is None:
        return f"cannot parse DISPLAY={display!r}"
    path = f"/tmp/.X11-unix/X{match.group(1)}"
    for address in (path, "\0" + path):
        with socket.socket(socket.AF_UNIX) as connection:
            connection.settimeout(2)
            try:
                connection.connect(address)
            except OSError:
                continue
            return None
    return f"cannot connect to the X11 socket {path} of DISPLAY={display}"


DISPLAY_CHECKS = {"wayland": _wayland_unavailable, "x11": _x11_unavailable}


def _run_app(
    toolkit: str, script: str, display: str, env: dict[str, str], extra: tuple[str, ...] = ()
) -> tuple[dict[str, Any], str, str, int]:
    """Run one app, or skip with the reason. Returns the result, stdout, stderr, status."""
    reason = DISPLAY_CHECKS[display]()
    if reason is not None:
        pytest.skip(f"no {display} display for the {toolkit} window test: {reason}")
    python, why_not = _find_python(toolkit)
    if python is None:
        pytest.skip(f"{toolkit} is not available to Python: {why_not}")

    command = [
        python,
        "-X",
        "faulthandler",
        str(HERE / script),
        "--timeout",
        str(APP_TIMEOUT),
        *extra,
    ]
    process = subprocess.Popen(
        command,
        env=_environment(env),
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        text=True,
        start_new_session=True,  # the whole group is killed on timeout: no stray window
    )
    try:
        stdout, stderr = process.communicate(timeout=HARD_TIMEOUT)
    except subprocess.TimeoutExpired:
        os.killpg(process.pid, signal.SIGKILL)
        stdout, stderr = process.communicate()
        pytest.fail(
            f"{script} did not exit within {HARD_TIMEOUT:.0f} s (killed)\n"
            f"stdout:\n{stdout}\nstderr:\n{stderr}"
        )
    finally:
        try:  # nothing may outlive the test, whatever happened
            os.killpg(process.pid, signal.SIGKILL)
        except ProcessLookupError:
            pass

    lines = [line for line in stdout.splitlines() if line.startswith("RESULT ")]
    result: dict[str, Any] = json.loads(lines[-1][len("RESULT ") :]) if lines else {}
    return result, stdout, stderr, process.returncode


COMMON_STEPS = frozenset(
    {
        "1.context",
        "3.model_loaded_on_gui_thread",
        "5.frame",
        "6.resized",
        "7.released",
        "7.attached_again",
        "7.recreated",
        "8.clean_close",
    }
)
"""Steps of the window test apps (gtk_window.py, qt_window.py)."""


def _check(
    result: dict[str, Any],
    stdout: str,
    stderr: str,
    status: int,
    script: str,
    expected: frozenset[str] | None = None,
) -> None:
    """Assert that the app passed every step and printed nothing alarming."""
    log = f"\nstdout:\n{stdout}\nstderr:\n{stderr}"
    assert result, f"{script} printed no RESULT line (status {status}){log}"
    failed = {name: result["details"].get(name) for name, ok in result["steps"].items() if not ok}
    assert not failed, f"{script} failed steps: {json.dumps(failed, default=str, indent=1)}{log}"
    assert status == 0, f"{script} exited with status {status}{log}"
    assert result["ok"] is True, f"{script} reported failure{log}"
    for needle in FORBIDDEN_OUTPUT:
        assert needle not in stderr and needle not in stdout.replace(
            "RESULT", ""
        ), f"{script} printed {needle!r}{log}"
    wanted = COMMON_STEPS if expected is None else expected
    assert wanted <= set(result["steps"]), f"missing steps {wanted - set(result['steps'])}"


GTK_CELLS = [
    pytest.param("wayland", {"GDK_BACKEND": "wayland"}, 1, id="wayland"),
    pytest.param("x11", {"GDK_BACKEND": "x11"}, 1, id="x11"),
    # GDK_SCALE is honored on X11 only (Wayland takes the scale from the compositor).
    pytest.param("x11", {"GDK_BACKEND": "x11", "GDK_SCALE": "2"}, 2, id="x11-scale2"),
]
QT_CELLS = [
    pytest.param("wayland", {"QT_QPA_PLATFORM": "wayland"}, 1, id="wayland"),
    pytest.param("x11", {"QT_QPA_PLATFORM": "xcb"}, 1, id="xcb"),
    pytest.param(
        "wayland", {"QT_QPA_PLATFORM": "wayland", "QT_SCALE_FACTOR": "2"}, 2, id="wayland-scale2"
    ),
    pytest.param("x11", {"QT_QPA_PLATFORM": "xcb", "QT_SCALE_FACTOR": "2"}, 2, id="xcb-scale2"),
]


@pytest.mark.window
@pytest.mark.parametrize("display, env, scale", GTK_CELLS)
def test_gtk_window(display: str, env: dict[str, str], scale: int) -> None:
    result, stdout, stderr, status = _run_app("gtk", "gtk_window.py", display, env)
    _check(result, stdout, stderr, status, "gtk_window.py")
    assert GTK_STEPS <= set(result["steps"]), f"missing steps {GTK_STEPS - set(result['steps'])}"
    context = result["details"]["1.context"]
    assert context["backend"] == "egl", "GtkGLArea uses EGL on Wayland and on X11"
    assert context["scale"] == scale, f"expected a scale factor of {scale}: {context}"


GTK_STEPS = {"settings.applied_through_request_set_option", "settings.restored"}
"""Steps only the GTK app has beyond the common ones."""

QT_STEPS = {
    "runtime_not_initialized_by_import",
    "0.graphics_configured",
    "runtime_initialized_by_plugin",
    "2.options_accepted",
    "2.render_off_gui_thread",
    "libsolid_mapped_once",
    "runtime_shared",
    "camera_invokables",
    "5.frame.device_pixels",
    "6.after_resizes",
    "6.resizes_survived",
    "7.cycles_did_not_block",
    "settings.applied_through_set_option",
    "settings.restored",
    "settings.unknown_option_reported",
    "item_recreated_1",
    "item_recreated.renderers_released",
}
"""Steps only the Qt app has: a check that silently did not run must not read as a pass."""


@pytest.mark.window
@pytest.mark.parametrize("display, env, scale", QT_CELLS)
def test_qt_window(display: str, env: dict[str, str], scale: int) -> None:
    if not os.environ.get("SOLID_QML_IMPORT_PATH"):
        pytest.skip(
            "SOLID_QML_IMPORT_PATH is not set: the build has no Qt plugin (SOLID_FRONTEND=qt)"
        )
    result, stdout, stderr, status = _run_app("qt", "qt_window.py", display, env)
    _check(result, stdout, stderr, status, "qt_window.py")
    context = result["details"]["1.context"]
    expected = {"wayland": "egl", "xcb": "glx"}[env["QT_QPA_PLATFORM"]]
    assert context["backends"][0] == expected, f"Qt draws with {expected} on this platform"
    assert context["device_pixel_ratio"] == scale, f"expected a scale of {scale}: {context}"
    assert QT_STEPS <= set(result["steps"]), f"missing steps {QT_STEPS - set(result['steps'])}"


GTK_APP_STEPS = frozenset(
    {
        "app.window_created",
        "open.empty_page_first",
        "open.model_loaded",
        "open.info_filled",
        "open.frame",
        "navigate.broken_files_toast",
        "navigate.frame",
        "view.actions_change_the_picture",
        "view.no_operation_failed",
        "settings.applied",
        "settings.dialog_round_trip",
        "settings.grid_toggle_is_shared",
        "settings.saved",
        "input.orbit_changes_the_picture",
        "input.scroll_changes_the_picture",
        "input.pinch_changes_the_picture",
        "input.twist_changes_the_picture",
        "input.double_click_resets",
        "shortcuts.plain_keys_are_bubble_phase",
        "windows.settings_reach_every_window",
        "windows.first_survives_closing_the_second",
        "ui.shortcuts_dialog_builds",
        "quit.exit_status",
        "quit.no_window_left",
    }
)
"""Steps of the real GTK frontend: a check that silently did not run must not read as a pass."""


@pytest.mark.window
@pytest.mark.parametrize("display, env, scale", GTK_CELLS)
def test_gtk_app(display: str, env: dict[str, str], scale: int, tmp_path: Path) -> None:
    _gtk_app(display, env, tmp_path, "quit")


@pytest.mark.window
@pytest.mark.parametrize("display, env, scale", GTK_CELLS[:1])
def test_gtk_app_close(display: str, env: dict[str, str], scale: int, tmp_path: Path) -> None:
    """Closing every window with win.close ends the application by itself."""
    _gtk_app(display, env, tmp_path, "close")


def _gtk_app(display: str, env: dict[str, str], tmp_path: Path, exit_mode: str) -> None:
    if not os.environ.get("SOLID_GTK_STAGING"):
        pytest.skip(
            "SOLID_GTK_STAGING is not set: the build has no GTK frontend (SOLID_FRONTEND=gtk)"
        )
    # The application keeps its preferences in the XDG directories: never the user's own.
    isolated = {
        **env,
        "XDG_CONFIG_HOME": str(tmp_path / "config"),
        "XDG_STATE_HOME": str(tmp_path / "state"),
    }
    result, stdout, stderr, status = _run_app(
        "gtk", "gtk_app.py", display, isolated, ("--exit", exit_mode)
    )
    _check(result, stdout, stderr, status, "gtk_app.py", GTK_APP_STEPS)
