"""Real window tests: libsolid rendering from Python in GTK4 and Qt Quick windows.

Each app (gtk_window.py, qt_window.py) runs in its own subprocess, so GTK and Qt are never
loaded together, with a hard timeout. The apps do the 8 steps of spikes/PLAN.md ("Window
tests") and report them on one ``RESULT`` line. A window briefly appears on the desktop.

A test is skipped, with the reason, only when the display server or the toolkit (with its
Python bindings) is missing. A skip is NOT a pass: the gate is ``ctest -L window`` with
nothing skipped.

No test runs the system interpreter. The apps run with ``SOLID_WINDOW_PYTHON``, which CMake sets
to the python of ``<build>/test-venv``: a virtual environment of the system interpreter that sees
the system site-packages (the toolkits are system packages, the project ``.venv`` has none), but
not the user ones (PYTHONNOUSERSITE=1). Any other interpreter is rejected, and so is a variable
that is not set (pytest itself may run in the project ``.venv``). The interpreter must also
provide numpy and pydantic, and the environment (PYTHONPATH) must lead to the built libsolid.
"""

from __future__ import annotations

import functools
import json
import os
import re
import signal
import shutil
import socket
import subprocess
import tempfile
from pathlib import Path
from typing import Any

import pytest
from window_common import SWITCHING_FORMATS, qt_stderr_problems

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
    # The real Qt application: also the modules it uses, and what the frontend imports.
    "qt-app": (
        "import shiboken6, numpy, pydantic; "
        "from PySide6 import QtGui, QtQml, QtQuick, QtOpenGL, QtWidgets, QtTest, QtNetwork, "
        "QtQuickControls2"
    ),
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
    env["LANGUAGE"] = "en"  # the checks read English texts, whatever the language of the session
    env["PYTHONDONTWRITEBYTECODE"] = "1"
    env["PYTHONNOUSERSITE"] = "1"  # the apps see the system packages, never ~/.local
    env["PYTHONUNBUFFERED"] = "1"
    stagings = [
        os.environ[name]
        for name in (
            "SOLID_PYTHON_STAGING",
            "SOLID_COMMON_STAGING",
            "SOLID_GTK_STAGING",
            "SOLID_QT_STAGING",
        )
        if os.environ.get(name)
    ]
    if stagings:
        env["PYTHONPATH"] = os.pathsep.join(
            part for part in (*stagings, env.get("PYTHONPATH", "")) if part
        )
    data_dir = os.environ.get("SOLID_QT_DATA_DIR")
    if data_dir:  # the .mo catalogs and the icon of the build tree, then the system ones
        system = env.get("XDG_DATA_DIRS") or "/usr/local/share:/usr/share"
        env["XDG_DATA_DIRS"] = os.pathsep.join((data_dir, system))
    env.update(extra)
    return env


VENV_CHECK = (
    "import sys\n"
    "if sys.prefix == sys.base_prefix:\n"
    "    sys.exit('it is not the interpreter of a virtual environment')\n"
)
"""Run before a probe: the interpreter of an app must belong to a virtual environment."""


@functools.cache
def _find_python(toolkit: str) -> tuple[str | None, str]:
    """Return the interpreter of the apps if it imports the toolkit, else None and the reason.

    The only candidate is ``SOLID_WINDOW_PYTHON``, the python of the test virtual environment:
    never the interpreter running pytest nor a system one.
    """
    candidate = os.environ.get("SOLID_WINDOW_PYTHON")
    if not candidate:
        return None, (
            "SOLID_WINDOW_PYTHON is not set: it must name the python of the test virtual "
            "environment (<build>/test-venv/bin/python, see cmake/SolidTestVenv.cmake)"
        )
    if not Path(candidate).exists():
        return None, f"{candidate}: no such interpreter"
    # Where Python looks for pyvenv.cfg. Checked before the interpreter is run, so that a system
    # one never is.
    location = Path(candidate).parent
    if not any((directory / "pyvenv.cfg").is_file() for directory in (location, location.parent)):
        return None, f"{candidate}: it is not the interpreter of a virtual environment"
    probe = subprocess.run(
        [candidate, "-c", VENV_CHECK + TOOLKIT_PROBES[toolkit]],
        env=_environment({}),
        capture_output=True,
        text=True,
        timeout=60,
        check=False,
    )
    if probe.returncode == 0:
        return candidate, ""
    last_line = (probe.stderr.strip().splitlines() or ["no output"])[-1]
    return None, f"{candidate}: {last_line}"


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
    toolkit: str,
    script: str,
    display: str,
    env: dict[str, str],
    extra: tuple[str, ...] = (),
    app_timeout: float = APP_TIMEOUT,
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
        str(app_timeout),
        *extra,
    ]
    hard_timeout = max(HARD_TIMEOUT, app_timeout + 30)
    process = subprocess.Popen(
        command,
        env=_environment(env),
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        text=True,
        start_new_session=True,  # the whole group is killed on timeout: no stray window
    )
    try:
        stdout, stderr = process.communicate(timeout=hard_timeout)
    except subprocess.TimeoutExpired:
        os.killpg(process.pid, signal.SIGKILL)
        stdout, stderr = process.communicate()
        pytest.fail(
            f"{script} did not exit within {hard_timeout:.0f} s (killed)\n"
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
    if "switching.load_too_short" in result["steps"]:
        return  # the other steps did not run: see _skip_if_load_too_short
    wanted = COMMON_STEPS if expected is None else expected
    assert wanted <= set(result["steps"]), f"missing steps {wanted - set(result['steps'])}"


def _skip_if_load_too_short(result: dict[str, Any]) -> None:
    """Skip a "switching" run that could not test anything, once everything else was checked."""
    if "switching.load_too_short" in result["steps"]:
        seconds = result["details"]["switching.load_too_short"]["load_seconds"]
        pytest.skip(f"a model loads in {seconds} s here: too fast to switch during a load")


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


GTK_STEPS = {
    "1.display_context_is_desktop_gl",
    "settings.applied_through_request_set_option",
    "settings.restored",
}
"""Steps only the GTK app has beyond the common ones."""

QT_STEPS = {
    "runtime_not_initialized_by_import",
    "0.graphics_configured",
    "runtime_initialized_by_plugin",
    "2.options_accepted",
    "2.render_off_gui_thread",
    "libsolid_mapped_once",
    "runtime_shared",
    "join_from_python_reaches_the_plugin",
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
        "app.display_context_is_desktop_gl",
        "open.empty_page_first",
        "open.model_loaded",
        "open.info_filled",
        "open.frame",
        "navigate.broken_files_toast",
        "navigate.frame",
        "view.actions_change_the_picture",
        "view.no_operation_failed",
        "settings.first_start_uses_the_shipped_defaults",
        "settings.applied",
        "settings.dialog_round_trip",
        "settings.grid_toggle_is_shared",
        "settings.saved",
        "settings.restore_defaults_keeps_grid_and_edges",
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
        "quit.joined_the_render_threads",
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
    """Closing every window with win.close ends the application by itself.

    Before that, a window opened after the render threads were joined shows the error page.
    """
    _gtk_app(display, env, tmp_path, "close", expected=GTK_APP_STEPS | {"failure.error_page"})


LOADING_STEPS = frozenset(
    {
        "loading.frames_keep_coming",
        "loading.old_picture_kept",
        "loading.large_model_shown",
        "loading.empty_view_is_clean",
        "loading.spinner_over_old_model",
        "loading.spinner_gone_after_load",
        "loading.spinner_over_empty_view",
        "loading.spinner_gone_after_failure",
        "loading.restore_shows_spinner",
        "loading.close_window_returns_at_once",
        "loading.quit_during_a_load",
        "quit.exit_status",
        "quit.no_window_left",
        "quit.joined_the_render_threads",
    }
)
"""Steps of the "loading" scenario of both real frontends."""
LOADING_TIMEOUT = 100.0


@pytest.mark.window
@pytest.mark.parametrize("display, env, scale", GTK_CELLS[:2])
def test_gtk_app_loading(display: str, env: dict[str, str], scale: int, tmp_path: Path) -> None:
    """Large loads in the real GTK application: it stays alive, closing and quitting do not wait."""
    models = tmp_path / "models"
    try:
        result = _gtk_app(
            display,
            env,
            tmp_path,
            "quit",
            ("--scenario", "loading", "--scratch", str(models)),
            LOADING_STEPS,
            LOADING_TIMEOUT,
        )
    finally:
        shutil.rmtree(models, ignore_errors=True)  # large files
    _check_unmapped(result, display)


SWITCHING_STEPS = frozenset(
    {
        "switching.first_model_shown",
        "switching.nothing_failed",
        "quit.exit_status",
        "quit.no_window_left",
        "quit.joined_the_render_threads",
    }
    | {
        f"switching.{burst}.{check}"
        for burst in ("forward", "backward", "there_and_back")
        for check in (
            "picture_is_of_the_last_request",
            "stays_responsive_while_loading",
            "requests_return_at_once",
            "frames_keep_coming",
            "model_stays_under_the_spinner",
            "ends_on_the_last_request",
            "models_in_between_skipped",
        )
    }
)
"""Steps of the "switching" scenario of both real frontends."""
SWITCHING_TIMEOUT = 500.0
"""The scenario loads seven very large models, one after the other: half a minute on a recent
laptop. The margin is for slower machines, as loading speed is not what is tested."""


def _require_switching_tests() -> None:
    """They are optional also when pytest runs this file without ctest."""
    if os.environ.get("SOLID_SWITCHING_TESTS") != "1":
        pytest.skip("optional: configure with -DSOLID_SWITCHING_TESTS=ON, or set it to 1")


@pytest.mark.window
@pytest.mark.parametrize("model_format", SWITCHING_FORMATS)
@pytest.mark.parametrize("display, env, scale", GTK_CELLS[:1])
def test_gtk_app_switching(
    display: str, env: dict[str, str], scale: int, model_format: str, tmp_path: Path
) -> None:
    """Optional: the real GTK application stays responsive while browsing very large models."""
    _require_switching_tests()
    models = tmp_path / "models"
    try:
        _gtk_app(
            display,
            env,
            tmp_path,
            "quit",
            ("--scenario", "switching", "--scratch", str(models), "--format", model_format),
            SWITCHING_STEPS,
            SWITCHING_TIMEOUT,
        )
    finally:
        shutil.rmtree(models, ignore_errors=True)  # large files


def _check_unmapped(result: dict[str, Any], display: str) -> None:
    """On X11 the server was asked about the windows during the quit: it must have been."""
    watched = result["details"]["loading.quit_during_a_load"]["x11_windows_watched"]
    assert (watched > 0) == (display == "x11"), f"{watched} X11 windows watched on {display}"


GTK_APP_VIEW_STEPS = frozenset(
    {
        "app.window_created",
        "app.display_context_is_desktop_gl",
        "app.environment",
        "open.empty_page_first",
        "open.model_loaded",
        "open.info_filled",
        "open.frame",
        "quit.exit_status",
        "quit.no_window_left",
        "quit.joined_the_render_threads",
    }
)
"""Steps of the "view" scenario of the real GTK frontend."""

GTK_APP_NO_GL_STEPS = frozenset(
    {
        "app.window_created",
        "app.environment",
        "no_gl.context_refused",
        "no_gl.error_page",
        "quit.exit_status",
        "quit.no_window_left",
        "quit.joined_the_render_threads",
    }
)
"""Steps of the "no-gl" scenario of the real GTK frontend."""

# GSK renderers to ask GTK for: all three on both displays. Where it was tried, GTK picks Vulkan by
# itself on Wayland and GL on X11: wayland-vulkan and x11-gl record that those work there, even when
# they stop being the default. The expected GType name is written out: GTK falls back to another
# renderer silently.
GTK_RENDERER_CELLS = [
    pytest.param(
        "wayland",
        {"GDK_BACKEND": "wayland", "GSK_RENDERER": "gl"},
        "GskGLRenderer",
        id="wayland-gl",
    ),
    pytest.param(
        "wayland",
        {"GDK_BACKEND": "wayland", "GSK_RENDERER": "vulkan"},
        "GskVulkanRenderer",
        id="wayland-vulkan",
    ),
    pytest.param(
        "wayland",
        {"GDK_BACKEND": "wayland", "GSK_RENDERER": "cairo"},
        "GskCairoRenderer",
        id="wayland-cairo",
    ),
    pytest.param(
        "x11",
        {"GDK_BACKEND": "x11", "GSK_RENDERER": "gl"},
        "GskGLRenderer",
        id="x11-gl",
    ),
    pytest.param(
        "x11",
        {"GDK_BACKEND": "x11", "GSK_RENDERER": "vulkan"},
        "GskVulkanRenderer",
        id="x11-vulkan",
    ),
    pytest.param(
        "x11",
        {"GDK_BACKEND": "x11", "GSK_RENDERER": "cairo"},
        "GskCairoRenderer",
        id="x11-cairo",
    ),
]


@pytest.mark.window
@pytest.mark.parametrize("display, env, renderer", GTK_RENDERER_CELLS)
def test_gtk_app_renderer(display: str, env: dict[str, str], renderer: str, tmp_path: Path) -> None:
    """The 3D view is right under each GSK renderer asked for.

    A renderer that GTK cannot use here is skipped, except the OpenGL ones: without desktop OpenGL
    the application shows no model at all. The checks of the run come first, so a broken view fails
    whatever the renderer.
    """
    found = _gtk_app_environment(display, env, tmp_path, "view", GTK_APP_VIEW_STEPS)
    assert found["gdk_disable"] == "gles-api", found
    if renderer != "GskGLRenderer" and found["renderer"] != renderer:
        pytest.skip(f"GTK cannot use {renderer} here: it uses {found['renderer']}")
    assert found["renderer"] == renderer, f"GTK does not use the renderer asked for: {found}"


@pytest.mark.window
@pytest.mark.parametrize(
    "display, env",
    [
        pytest.param(
            "wayland", {"GDK_BACKEND": "wayland", "GDK_DISABLE": "vulkan"}, id="wayland-vulkan"
        )
    ],
)
def test_gtk_app_user_disable(display: str, env: dict[str, str], tmp_path: Path) -> None:
    """A GDK_DISABLE of the user is kept, gles-api is added to it, and GTK honors both."""
    found = _gtk_app_environment(display, env, tmp_path, "view", GTK_APP_VIEW_STEPS)
    assert found["gdk_disable"] == "vulkan:gles-api", found
    assert found["renderer"] != "GskVulkanRenderer", f"the user disabled Vulkan: {found}"


@pytest.mark.window
@pytest.mark.parametrize(
    "display, env",
    [
        pytest.param("wayland", {"GDK_BACKEND": "wayland", "GDK_DISABLE": "all"}, id="wayland"),
        pytest.param("x11", {"GDK_BACKEND": "x11", "GDK_DISABLE": "all"}, id="x11"),
    ],
)
def test_gtk_app_no_gl(display: str, env: dict[str, str], tmp_path: Path) -> None:
    """``GDK_DISABLE=all`` is kept as it is: no 3D view, but an error page and a clean quit."""
    found = _gtk_app_environment(display, env, tmp_path, "no-gl", GTK_APP_NO_GL_STEPS)
    assert found["gdk_disable"] == "all", found


# What the prime-run script sets: render on the NVIDIA GPU. Set here, so that the script is not
# needed.
PRIME_OFFLOAD = {
    "__NV_PRIME_RENDER_OFFLOAD": "1",
    "__VK_LAYER_NV_optimus": "NVIDIA_only",
    "__GLX_VENDOR_LIBRARY_NAME": "nvidia",
}
NVIDIA_DRIVER = Path("/proc/driver/nvidia/version")
"""Present while the proprietary NVIDIA driver is loaded."""
NVIDIA_PCI_VENDOR = 0x10DE
# Variables of the caller that choose a GPU or a driver: they would undo or fake the offload.
GPU_SELECTION_VARIABLES = (
    "__EGL_VENDOR_LIBRARY_",
    "__GLX_",
    "__NV_",
    "__VK_LAYER_NV_",
    "DRI_PRIME",
    "LIBGL_ALWAYS_SOFTWARE",
    "MESA_LOADER_DRIVER_OVERRIDE",
    "MESA_VK_DEVICE_SELECT",
    "VK_ADD_",
    "VK_DRIVER_FILES",
    "VK_ICD_FILENAMES",
    "VK_LOADER_",
)
# Prints the GL vendor of GTK's own context, without Solid and without a window.
GTK_GL_VENDOR_PROBE = """
import ctypes, gi
gi.require_version("Gtk", "4.0")
gi.require_version("Gdk", "4.0")
from gi.repository import Gdk, Gtk
context = Gdk.Display.get_default().create_gl_context()
context.realize()
context.make_current()
try:
    gl = ctypes.CDLL("libOpenGL.so.0")
except OSError:
    gl = ctypes.CDLL("libGL.so.1")
gl.glGetString.restype = ctypes.c_char_p
print("GL_VENDOR", gl.glGetString(0x1F00).decode(errors="replace"))
"""


def _gtk_gl_vendor(display: str, env: dict[str, str], tmp_path: Path) -> str:
    """The GL vendor GTK itself gets with ``env``, or skip: no display, GTK or OpenGL."""
    reason = DISPLAY_CHECKS[display]()
    if reason is not None:
        pytest.skip(f"no {display} display for the gtk window test: {reason}")
    python, why_not = _find_python("gtk")
    if python is None:
        pytest.skip(f"gtk is not available to Python: {why_not}")
    isolated = {
        **env,
        "GDK_DISABLE": "gles-api",  # as the application: without it the context is OpenGL ES
        "XDG_CONFIG_HOME": str(tmp_path / "config"),
        "XDG_STATE_HOME": str(tmp_path / "state"),
        "XDG_CACHE_HOME": str(tmp_path / "cache"),
    }
    try:
        probe = subprocess.run(
            [python, "-c", GTK_GL_VENDOR_PROBE],
            env=_environment(isolated),
            capture_output=True,
            text=True,
            timeout=60,
            check=False,
        )
    except subprocess.TimeoutExpired:
        pytest.skip("GTK did not create an OpenGL context in time")
    for line in probe.stdout.splitlines():
        if line.startswith("GL_VENDOR "):
            return line.removeprefix("GL_VENDOR ")
    last_line = (probe.stderr.strip().splitlines() or ["no output"])[-1]
    pytest.skip(f"GTK cannot create an OpenGL context here: {last_line}")


def _vulkan_vendor(log: str) -> int | None:
    """The PCI vendor of the Vulkan device that GTK says it uses (``GDK_DEBUG=vulkan``)."""
    used = re.search(r"Using Vulkan device (\d+)", log)
    if used is None:
        return None
    # The block of that device only: it ends where the next one starts.
    pattern = rf"Vulkan Device {used.group(1)}:((?:(?!Vulkan Device \d+:).)*)"
    block = re.search(pattern, log, re.DOTALL)
    if block is None:
        return None
    found = re.search(r"Vendor ID: 0x([0-9A-Fa-f]+)", block.group(1))
    return None if found is None else int(found.group(1), 16)


@pytest.mark.window
@pytest.mark.parametrize(
    "display, renderer",
    [
        pytest.param("wayland", "gl", id="wayland-gl"),
        pytest.param("wayland", "vulkan", id="wayland-vulkan"),
        pytest.param("x11", "gl", id="x11-gl"),
        pytest.param("x11", "vulkan", id="x11-vulkan"),
    ],
)
def test_gtk_app_prime(
    display: str, renderer: str, tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    """The application on the NVIDIA GPU through PRIME offload: where the 3D view got no context.

    Skipped where the offload does not take effect: no NVIDIA driver, or GTK's own OpenGL context
    is not on NVIDIA. Once it is, a 3D view without a context or with a wrong picture fails. For
    Vulkan, also skipped where GTK cannot use it, or does not render with it on NVIDIA.
    """
    if not NVIDIA_DRIVER.exists():
        pytest.skip("no NVIDIA driver is loaded: PRIME offload cannot be tested")
    for name in list(os.environ):
        if name.startswith(GPU_SELECTION_VARIABLES):
            monkeypatch.delenv(name)
    env = {"GDK_BACKEND": display, "GSK_RENDERER": renderer, **PRIME_OFFLOAD}
    vendor_of_gtk = _gtk_gl_vendor(display, env, tmp_path)
    if "NVIDIA" not in vendor_of_gtk:
        pytest.skip(f"PRIME offload does not take effect: GTK draws with {vendor_of_gtk}")
    if renderer == "vulkan":
        env["GDK_DEBUG"] = "vulkan"  # the only way to learn which device GTK renders with
    log: list[str] = []
    found = _gtk_app_environment(display, env, tmp_path, "view", GTK_APP_VIEW_STEPS, log)
    assert "NVIDIA" in str(found["gl_vendor"]), f"the 3D view is not on the NVIDIA GPU: {found}"
    if renderer == "gl":
        assert found["renderer"] == "GskGLRenderer", found
        return
    if found["renderer"] != "GskVulkanRenderer":
        pytest.skip(f"GTK cannot use Vulkan here: it uses {found['renderer']}")
    vendor = _vulkan_vendor(log[0])
    if vendor is None:
        pytest.skip("GTK did not say which Vulkan device it uses")
    if vendor != NVIDIA_PCI_VENDOR:
        pytest.skip(f"PRIME offload does not reach Vulkan: GTK's device has PCI vendor {vendor:#x}")


def _gtk_app_environment(
    display: str,
    env: dict[str, str],
    tmp_path: Path,
    scenario: str,
    expected: frozenset[str],
    log: list[str] | None = None,
) -> dict[str, Any]:
    """Run a scenario and return what the app reported about its environment.

    The output of the app is appended to ``log``, if given.
    """
    result = _gtk_app(display, env, tmp_path, "quit", ("--scenario", scenario), expected, log=log)
    found: dict[str, Any] = result["details"]["app.environment"]
    return found


def _gtk_app(
    display: str,
    env: dict[str, str],
    tmp_path: Path,
    exit_mode: str,
    extra: tuple[str, ...] = (),
    expected: frozenset[str] = GTK_APP_STEPS,
    app_timeout: float = APP_TIMEOUT,
    log: list[str] | None = None,
) -> dict[str, Any]:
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
        "gtk", "gtk_app.py", display, isolated, ("--exit", exit_mode, *extra), app_timeout
    )
    _check(result, stdout, stderr, status, "gtk_app.py", expected)
    if log is not None:
        log.append(stdout + stderr)
    _skip_if_load_too_short(result)
    return result


QT_APP_STEPS = frozenset(
    {
        "app.window_created",
        "settings.first_start_uses_the_shipped_defaults",
        "open.model_loaded",
        "open.remembered_folder",
        "open.context",
        "open.frame",
        "open.background_color",
        "navigate.broken_files_toast",
        "navigate.frame",
        "navigate.previous_past_broken_files",
        "view.actions_change_the_picture",
        "view.no_operation_failed",
        "view.grid_toggle_reaches_every_window",
        "view.edges_toggle_reaches_every_window",
        "input.drag_left_orbits",
        "input.drag_middle_pans",
        "input.drag_shift_left_pans",
        "input.drag_ctrl_left_dollies",
        "input.drag_right_dollies",
        "input.drag_shift_wins_over_ctrl",
        "input.drag_button_wins_over_modifier",
        "input.wheel_notch_up_changes_the_picture",
        "input.wheel_notch_down_changes_the_picture",
        "input.wheel_touchpad_changes_the_picture",
        "input.double_click_resets",
        "window.esc_is_harmless_when_windowed",
        "window.fullscreen_and_esc",
        "info.dialog_blocks_the_actions",
        "info.esc_closes_the_dialog",
        "windows.new_window_is_empty",
        "windows.second_frame",
        "windows.first_survives_closing_the_second",
        "settings.dialog_opens_and_blocks",
        "settings.file_portals_name_their_filters",
        "settings.background_color_is_visible.host",
        "settings.background_color_is_visible.other",
        "settings.saved",
        "settings.skyboxCombo_reaches_the_settings",
        "settings.antialiasingCombo_reaches_the_settings",
        "settings.upAxisCombo_reaches_the_settings",
        "settings.applied_to_every_window",
        "settings.slider_reaches_the_settings",
        "settings.a_click_on_a_switch_flips_it",
        "settings.dialog_round_trip",
        "settings.restore_defaults_keeps_grid_and_edges",
        "settings.dialog_closes",
        "settings.not_saved_before_quit",
        "settings.flushed_at_quit",
        "ui.shortcuts_page_opens_and_closes",
        "ui.about_page_opens_and_closes",
        "quit.windows_before",
        "quit.exit_status",
        "quit.no_window_left",
        "quit.left_by_itself",
        "quit.joined_the_render_threads",
    }
)
"""Steps of the real Qt frontend: a check that silently did not run must not read as a pass."""

QT_APP_CLOSE_STEPS = frozenset(
    {
        "close.first_window_is_empty",
        "close.window_closed_before_its_graphics",
        "close.window_with_graphics_closed",
        "quit.exit_status",
        "quit.no_window_left",
        "quit.left_by_itself",
    }
)

QT_APP_PROCESS_STEPS = frozenset(
    {
        "instance.first_process_listens",
        "instance.first_process_opened_its_file",
        "instance.second_launch_exits_0",
        "instance.second_launch_stderr_clean",
        "instance.first_process_opened_the_file_of_the_second",
        "instance.launch_without_file_exits_0",
        "quit.sigint_exit_status",
        "quit.sigint_stderr_clean",
        "quit.sigint_stdout_empty",
        "quit.sigint_removed_the_socket",
        "quit.sigint_saved_the_state",
    }
)

QT_APP_CELLS = [QT_CELLS[0], QT_CELLS[1], QT_CELLS[3]]
"""wayland, xcb, xcb-scale2: as the GTK application (wayland-scale2 is the bare view's only)."""
QT_APP_TIMEOUT = 170.0
"""The scenario takes 55 to 100 s (the most at a scale of 2): steps wait for the picture."""


@pytest.mark.window
@pytest.mark.parametrize("display, env, scale", QT_APP_CELLS)
def test_qt_app(display: str, env: dict[str, str], scale: int) -> None:
    """The real Qt application: open, browse, view, input, preferences, two windows, Ctrl+Q."""
    result, stdout, stderr = _qt_app(display, env, "app", QT_APP_STEPS)
    context = result["details"]["open.context"]
    expected = {"wayland": "egl", "xcb": "glx"}[env["QT_QPA_PLATFORM"]]
    assert context["context"] == expected, f"Qt draws with {expected} on this platform: {context}"
    assert context["device_pixel_ratio"] == scale, f"expected a scale of {scale}: {context}"


@pytest.mark.window
@pytest.mark.parametrize("display, env, scale", QT_CELLS[:1])
def test_qt_app_close(display: str, env: dict[str, str], scale: int) -> None:
    """Closing every window ends the application by itself, also a window that never drew."""
    _qt_app(display, env, "close", QT_APP_CLOSE_STEPS)


@pytest.mark.window
@pytest.mark.parametrize("display, env, scale", QT_CELLS[:1])
def test_qt_app_processes(display: str, env: dict[str, str], scale: int) -> None:
    """Real processes: a second launch hands its file over, and SIGINT quits like Ctrl+Q."""
    _qt_app(display, env, "processes", QT_APP_PROCESS_STEPS)


@pytest.mark.window
@pytest.mark.parametrize("display, env, scale", QT_CELLS[:2])
def test_qt_app_loading(display: str, env: dict[str, str], scale: int) -> None:
    """Large loads in the real Qt application: it stays alive, closing and quitting do not wait."""
    result = _qt_app(display, env, "loading", LOADING_STEPS)[0]
    _check_unmapped(result, display)


@pytest.mark.window
@pytest.mark.parametrize("model_format", SWITCHING_FORMATS)
@pytest.mark.parametrize("display, env, scale", QT_CELLS[:1])
def test_qt_app_switching(display: str, env: dict[str, str], scale: int, model_format: str) -> None:
    """Optional: the real Qt application stays responsive while browsing very large models."""
    _require_switching_tests()
    extra = ("--format", model_format)
    _qt_app(display, env, "switching", SWITCHING_STEPS, SWITCHING_TIMEOUT, extra)


def _private_runtime_dir(display: str) -> Path:
    """A runtime directory of the test: the single instance socket must not meet the user's own.

    The Wayland socket of the session is linked into it, because Qt looks for the (relative)
    ``WAYLAND_DISPLAY`` there. The directory is short: a socket path is limited to about 100
    bytes, and the application falls back to another place when it does not fit.
    """
    from window_common import QT_SOCKET_NAME

    directory = Path(tempfile.mkdtemp(prefix="solid-run-"))
    if len(str(directory / QT_SOCKET_NAME).encode()) > 100:
        shutil.rmtree(directory)
        directory = Path(tempfile.mkdtemp(prefix="solid-run-", dir="/tmp"))
    name = os.environ.get("WAYLAND_DISPLAY", "")
    if display == "wayland" and name and not name.startswith("/"):
        session = Path(os.environ.get("XDG_RUNTIME_DIR", "")) / name
        (directory / name).symlink_to(session)
    return directory


def _qt_app(
    display: str,
    env: dict[str, str],
    scenario: str,
    expected: frozenset[str],
    app_timeout: float = QT_APP_TIMEOUT,
    extra: tuple[str, ...] = (),
) -> tuple[dict[str, Any], str, str]:
    if not os.environ.get("SOLID_QT_STAGING"):
        pytest.skip(
            "SOLID_QT_STAGING is not set: the build has no Qt application "
            "(SOLID_FRONTEND=qt with -DSOLID_BUILD_PYTHON=ON)"
        )
    runtime = _private_runtime_dir(display)
    scratch = Path(tempfile.mkdtemp(prefix="solid-xdg-"))
    try:
        # The application keeps its preferences in the XDG directories: never the user's own.
        isolated = {
            **env,
            "QT_FORCE_STDERR_LOGGING": "1",  # Qt's messages on stderr, not in the journal
            "XDG_CONFIG_HOME": str(scratch / "config"),
            "XDG_STATE_HOME": str(scratch / "state"),
            # Qt, Mesa and Kirigami write caches and data: none of it goes to ~/.cache or
            # ~/.local/share, whatever the caller exported.
            "XDG_CACHE_HOME": str(scratch / "cache"),
            "XDG_DATA_HOME": str(scratch / "data"),
            "XDG_RUNTIME_DIR": str(runtime),
        }
        result, stdout, stderr, status = _run_app(
            "qt-app",
            "qt_app.py",
            display,
            isolated,
            ("--scenario", scenario, "--scratch", str(scratch / "models"), *extra),
            app_timeout=app_timeout,
        )
    finally:
        shutil.rmtree(runtime, ignore_errors=True)
        shutil.rmtree(scratch, ignore_errors=True)
    problems = qt_stderr_problems(stderr)
    # Only what the allow-list lets through is judged: see window_common.QT_STDERR_ALLOWED.
    _check(result, stdout, "\n".join(problems), status, "qt_app.py", expected)
    assert "qml:" not in "\n".join(problems), f"a QML warning was printed:\n{stderr}"
    assert not problems, "unexpected output on stderr:\n" + "\n".join(problems)
    _skip_if_load_too_short(result)
    return result, stdout, stderr
