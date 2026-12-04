"""Tests of the GDK_DISABLE handling of the GTK frontend (solid_gtk.opengl), which needs no GTK."""

from __future__ import annotations

import importlib
import os
import sys
import types

import pytest

import solid_gtk
from solid_gtk import opengl


@pytest.mark.parametrize(
    "value, expected",
    [
        (None, "gles-api"),
        ("", "gles-api"),
        (" \t", "gles-api"),
        ("vulkan", "vulkan:gles-api"),
        ("vulkan,", "vulkan:gles-api"),
        ("vulkan, glx", "vulkan:glx:gles-api"),
    ],
)
def test_gles_api_is_added(value: str | None, expected: str) -> None:
    assert opengl.merged_gdk_disable(value) == expected


@pytest.mark.parametrize(
    "value", ["gles-api", "GLES-API", "vulkan:gles-api", "gles-api;glx", "all", "ALL,glx"]
)
def test_value_is_kept(value: str) -> None:
    assert opengl.merged_gdk_disable(value) == value


def test_environment_is_changed(monkeypatch: pytest.MonkeyPatch) -> None:
    monkeypatch.delitem(sys.modules, "gi.repository.Gtk", raising=False)
    environ = {"GDK_DISABLE": "vulkan"}
    opengl.disable_opengl_es(environ)
    assert environ == {"GDK_DISABLE": "vulkan:gles-api"}


def test_process_environment_is_the_default(monkeypatch: pytest.MonkeyPatch) -> None:
    monkeypatch.delitem(sys.modules, "gi.repository.Gtk", raising=False)
    monkeypatch.setenv("GDK_DISABLE", "vulkan")  # restores the variable afterwards
    opengl.disable_opengl_es()
    assert os.environ["GDK_DISABLE"] == "vulkan:gles-api"


def test_refuses_once_gtk_is_imported(monkeypatch: pytest.MonkeyPatch) -> None:
    monkeypatch.setitem(sys.modules, "gi.repository.Gtk", types.ModuleType("Gtk"))
    environ: dict[str, str] = {}
    with pytest.raises(RuntimeError):
        opengl.disable_opengl_es(environ)
    assert environ == {}


def test_entry_point_disables_opengl_es_first(monkeypatch: pytest.MonkeyPatch) -> None:
    calls: list[str] = []

    def prepare() -> None:
        calls.append("prepare")
        raise RuntimeError("stop before GTK")

    # The real bootstrap module needs gi, which the test interpreter may not have.
    bootstrap = types.ModuleType("solid_gtk.bootstrap")
    bootstrap.__dict__["prepare"] = prepare
    monkeypatch.setitem(sys.modules, "solid_gtk.bootstrap", bootstrap)
    monkeypatch.setattr(solid_gtk, "bootstrap", bootstrap, raising=False)
    # The import below holds the stub: record the absence of the module, so that it is restored even
    # when the test fails.
    monkeypatch.setitem(sys.modules, "solid_gtk.__main__", None)
    monkeypatch.delitem(sys.modules, "solid_gtk.__main__")
    monkeypatch.setattr(solid_gtk, "__main__", None, raising=False)
    monkeypatch.setattr(opengl, "disable_opengl_es", lambda: calls.append("disable"))
    entry_point = importlib.import_module("solid_gtk.__main__")
    assert entry_point.main([]) == 1
    assert calls == ["disable", "prepare"]
