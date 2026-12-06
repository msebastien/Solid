"""Tests of solid_common: paths, preferences files, file filters and load error messages."""

from __future__ import annotations

import json
import os
import runpy
from pathlib import Path

import pytest

import libsolid
from solid_common import (
    UiState,
    build_file_filter,
    config_dir,
    describe_load_failure,
    load_settings,
    load_ui_state,
    save_settings,
    save_ui_state,
    settings_file,
    state_file,
)
from solid_common.paths import APP_DIRECTORY

SOURCE_CONFIG = Path(__file__).resolve().parents[2] / "src/common/solid_common/_config.py"

APP_ID = os.environ.get("SOLID_APP_ID") or str(runpy.run_path(str(SOURCE_CONFIG))["APP_ID"])
"""The application ID of the build under test: ctest sets SOLID_APP_ID, otherwise the default of
the source tree applies."""


class Format:
    """A stand-in for libsolid.FormatInfo."""

    def __init__(self, extensions: list[str], mime_types: list[str]) -> None:
        self.extensions = extensions
        self.mime_types = mime_types


def test_the_application_directory_is_named_after_the_application_id() -> None:
    assert APP_DIRECTORY == APP_ID


def test_xdg_directories_follow_the_environment(
    monkeypatch: pytest.MonkeyPatch, tmp_path: Path
) -> None:
    monkeypatch.setenv("XDG_CONFIG_HOME", str(tmp_path / "config"))
    monkeypatch.setenv("XDG_STATE_HOME", str(tmp_path / "state"))
    assert config_dir() == tmp_path / "config" / APP_ID
    assert settings_file() == tmp_path / "config" / APP_ID / "settings.json"
    assert state_file() == tmp_path / "state" / APP_ID / "state.json"


def test_relative_xdg_values_are_ignored(monkeypatch: pytest.MonkeyPatch) -> None:
    monkeypatch.setenv("XDG_CONFIG_HOME", "relative/dir")
    assert config_dir() == Path.home() / ".config" / APP_ID


def test_missing_settings_file_gives_defaults_without_error(tmp_path: Path) -> None:
    loaded = load_settings(tmp_path / "absent.json")
    assert loaded.error is None
    assert loaded.value == libsolid.ViewerSettings()


def test_settings_round_trip_creates_the_directory(tmp_path: Path) -> None:
    path = tmp_path / "nested" / "settings.json"
    settings = libsolid.ViewerSettings(
        background_color=(0.1, 0.2, 0.3), light_intensity=1.5, skybox=libsolid.Skybox.BLURRED
    )
    save_settings(settings, path)
    loaded = load_settings(path)
    assert loaded.error is None
    assert loaded.value == settings
    assert [entry.name for entry in path.parent.iterdir()] == ["settings.json"]


def test_corrupt_settings_give_defaults_and_an_error(tmp_path: Path) -> None:
    path = tmp_path / "settings.json"
    path.write_text("{ not json", encoding="utf-8")
    loaded = load_settings(path)
    assert loaded.value == libsolid.ViewerSettings()
    assert loaded.error is not None and str(path) in loaded.error
    assert path.read_text(encoding="utf-8") == "{ not json"  # left alone until the next save


def test_invalid_settings_value_is_reported_with_its_field(tmp_path: Path) -> None:
    path = tmp_path / "settings.json"
    path.write_text(json.dumps({"light_intensity": -1}), encoding="utf-8")
    loaded = load_settings(path)
    assert loaded.value == libsolid.ViewerSettings()
    assert loaded.error is not None and "light_intensity" in loaded.error


def test_unknown_settings_key_is_rejected(tmp_path: Path) -> None:
    path = tmp_path / "settings.json"
    path.write_text(json.dumps({"colour": 1}), encoding="utf-8")
    assert load_settings(path).error is not None


def test_unreadable_settings_file_is_an_error_not_an_exception(tmp_path: Path) -> None:
    loaded = load_settings(tmp_path)  # a directory
    assert loaded.error is not None
    assert loaded.value == libsolid.ViewerSettings()


def test_failed_save_leaves_the_previous_file_and_no_temporary(tmp_path: Path) -> None:
    path = tmp_path / "settings.json"
    save_settings(libsolid.ViewerSettings(grid=True), path)
    blocked = tmp_path / "blocked"
    blocked.mkdir()
    (blocked / "settings.json").mkdir()  # the target is a directory: os.replace fails
    with pytest.raises(OSError):
        save_settings(libsolid.ViewerSettings(), blocked / "settings.json")
    assert load_settings(path).value.grid is True
    assert sorted(entry.name for entry in blocked.iterdir()) == ["settings.json"]


def test_ui_state_round_trip_and_defaults(tmp_path: Path) -> None:
    path = tmp_path / "state.json"
    assert load_ui_state(path).value == UiState()
    state = UiState(width=1200, height=800, maximized=True, last_folder=tmp_path)
    save_ui_state(state, path)
    assert load_ui_state(path).value == state


def test_ui_state_ignores_unknown_keys_but_rejects_absurd_sizes(tmp_path: Path) -> None:
    path = tmp_path / "state.json"
    path.write_text(json.dumps({"width": 800, "future_key": 1}), encoding="utf-8")
    assert load_ui_state(path).value.width == 800
    path.write_text(json.dumps({"width": 5}), encoding="utf-8")
    loaded = load_ui_state(path)
    assert loaded.error is not None and loaded.value == UiState()


def test_file_filter_merges_lowercases_and_deduplicates() -> None:
    result = build_file_filter(
        [
            Format(["GLB", "gltf"], ["model/gltf-binary"]),
            Format(["obj", "gltf"], ["model/obj", "model/gltf-binary"]),
            Format([""], [""]),
        ]
    )
    assert result.extensions == ("glb", "gltf", "obj")
    assert result.patterns == ("*.glb", "*.gltf", "*.obj")
    assert result.mime_types == ("model/gltf-binary", "model/obj")


def test_file_filter_accept_drops_formats_and_their_mime_types() -> None:
    result = build_file_filter(
        [Format(["png"], ["image/png"]), Format(["obj", "mtl"], ["model/obj"])],
        accept=lambda extension: extension != "png",
    )
    assert result.extensions == ("mtl", "obj")
    assert result.mime_types == ("model/obj",)


def test_file_filter_of_the_real_runtime_excludes_images() -> None:
    libsolid.Runtime.initialize()

    def navigable(extension: str) -> bool:
        return libsolid.Runtime.is_navigable_file_name(f"model.{extension}")

    result = build_file_filter(libsolid.Runtime.supported_formats(), navigable)
    assert "obj" in result.extensions and "glb" in result.extensions
    assert "png" not in result.extensions and "jpg" not in result.extensions
    assert "image/png" not in result.mime_types


@pytest.mark.parametrize("kind", list(libsolid.LoadErrorKind))
def test_every_load_error_kind_has_a_message_naming_the_file(
    kind: libsolid.LoadErrorKind,
) -> None:
    message = describe_load_failure(Path("/some/dir/thing.glb"), libsolid.LoadError("x", kind))
    assert "thing.glb" in message and "/some/dir" not in message


def test_load_error_messages_go_through_the_translator() -> None:
    error = libsolid.LoadError("x", libsolid.LoadErrorKind.NOT_FOUND)
    message = describe_load_failure(Path("a.obj"), error, lambda text: f"[{text}]")
    assert message == "[“{name}” was not found.]".replace("{name}", "a.obj")
