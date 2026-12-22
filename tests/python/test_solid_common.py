"""Tests of solid_common: paths, preferences files, file filters and load error messages."""

from __future__ import annotations

import errno
import importlib
import json
import os
import runpy
from collections.abc import Callable
from pathlib import Path
from typing import Any

import pytest

import libsolid
from conftest import SHIPPED_DEFAULTS
from solid_common import (
    UiState,
    build_file_filter,
    config_dir,
    describe_load_failure,
    host_path,
    load_default_settings,
    load_settings,
    load_ui_state,
    save_settings,
    save_ui_state,
    settings_file,
    state_file,
)
from solid_common.paths import APP_DIRECTORY
from solid_common.portal_paths import HOST_PATH_ATTRIBUTE

SOURCE_CONFIG = Path(__file__).resolve().parents[2] / "src/common/solid_common/_config.py"
TOOLS_DIR = Path(__file__).resolve().parents[2] / "src/common/tools"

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


def test_missing_settings_file_gives_the_given_defaults_without_error(
    tmp_path: Path, shipped_defaults: libsolid.ViewerSettings
) -> None:
    loaded = load_settings(tmp_path / "absent.json", shipped_defaults)
    assert loaded.error is None
    assert loaded.value == shipped_defaults != libsolid.ViewerSettings()
    assert loaded.value is not shipped_defaults  # a copy: the defaults are never shared


@pytest.mark.parametrize("content", ["{ not json", json.dumps({"light_intensity": -1})])
def test_invalid_settings_file_gives_the_given_defaults_and_an_error(
    tmp_path: Path, shipped_defaults: libsolid.ViewerSettings, content: str
) -> None:
    path = tmp_path / "settings.json"
    path.write_text(content, encoding="utf-8")
    loaded = load_settings(path, shipped_defaults)
    assert loaded.value == shipped_defaults != libsolid.ViewerSettings()
    assert loaded.error is not None and str(path) in loaded.error


def test_a_settings_file_wins_over_the_given_defaults(
    tmp_path: Path, shipped_defaults: libsolid.ViewerSettings
) -> None:
    path = tmp_path / "settings.json"
    save_settings(libsolid.ViewerSettings(light_intensity=0.5), path)
    loaded = load_settings(path, shipped_defaults)
    assert loaded.error is None
    # The file is a complete document (saved without defaults): nothing of the defaults leaks in.
    assert loaded.value == libsolid.ViewerSettings(light_intensity=0.5)


def test_a_key_that_the_file_lacks_takes_the_given_default(
    tmp_path: Path, shipped_defaults: libsolid.ViewerSettings
) -> None:
    path = tmp_path / "settings.json"
    path.write_text(json.dumps({"light_intensity": 0.5}), encoding="utf-8")
    loaded = load_settings(path, shipped_defaults)
    assert loaded.error is None
    assert loaded.value == shipped_defaults.model_copy(update={"light_intensity": 0.5})
    assert loaded.value != libsolid.ViewerSettings(light_intensity=0.5)


def test_an_invalid_value_over_the_defaults_is_still_reported(
    tmp_path: Path, shipped_defaults: libsolid.ViewerSettings
) -> None:
    path = tmp_path / "settings.json"
    path.write_text(json.dumps({"light_intensity": -1}), encoding="utf-8")
    loaded = load_settings(path, shipped_defaults)
    assert loaded.value == shipped_defaults
    assert loaded.error is not None and "light_intensity" in loaded.error


def test_only_what_differs_from_the_defaults_is_saved(
    tmp_path: Path, shipped_defaults: libsolid.ViewerSettings
) -> None:
    path = tmp_path / "settings.json"
    changed = shipped_defaults.model_copy(update={"light_intensity": 0.5})
    save_settings(changed, path, shipped_defaults)
    assert json.loads(path.read_text(encoding="utf-8")) == {"light_intensity": 0.5}
    assert load_settings(path, shipped_defaults).value == changed
    save_settings(shipped_defaults, path, shipped_defaults)  # restored: nothing is pinned
    assert json.loads(path.read_text(encoding="utf-8")) == {}
    assert load_settings(path, shipped_defaults).value == shipped_defaults


def test_a_value_equal_to_the_code_default_is_kept_when_the_shipped_one_differs(
    tmp_path: Path, shipped_defaults: libsolid.ViewerSettings
) -> None:
    path = tmp_path / "settings.json"
    code = libsolid.ViewerSettings()
    assert shipped_defaults.light_intensity != code.light_intensity
    wanted = shipped_defaults.model_copy(update={"light_intensity": code.light_intensity})
    save_settings(wanted, path, shipped_defaults)
    assert load_settings(path, shipped_defaults).value == wanted


def test_a_file_nested_too_deeply_is_an_error_not_an_exception(
    tmp_path: Path, shipped_defaults: libsolid.ViewerSettings
) -> None:
    path = tmp_path / "settings.json"
    path.write_text("[" * 100_000 + "]" * 100_000, encoding="utf-8")
    loaded = load_settings(path, shipped_defaults)
    assert loaded.value == shipped_defaults
    assert loaded.error is not None and str(path) in loaded.error


def test_a_path_that_is_not_utf8_is_a_save_error_and_leaves_the_file_alone(
    tmp_path: Path,
) -> None:
    path = tmp_path / "settings.json"
    save_settings(libsolid.ViewerSettings(grid=True), path)
    before = path.read_bytes()
    broken = libsolid.ViewerSettings(hdri_file=Path(os.fsdecode(b"/models/\xff.hdr")))
    with pytest.raises(OSError, match="UTF-8"):
        save_settings(broken, path)
    assert path.read_bytes() == before
    assert [entry.name for entry in tmp_path.iterdir()] == ["settings.json"]
    assert load_settings(path).value.grid is True


def test_non_ascii_text_round_trips(tmp_path: Path) -> None:
    path = tmp_path / "settings.json"
    settings = libsolid.ViewerSettings(hdri_file=Path("/modèles/ciel é.hdr"))
    save_settings(settings, path)
    assert load_settings(path).value == settings


def test_settings_saved_without_defaults_are_complete(tmp_path: Path) -> None:
    path = tmp_path / "settings.json"
    save_settings(libsolid.ViewerSettings(), path)
    assert set(json.loads(path.read_text(encoding="utf-8"))) == set(
        libsolid.ViewerSettings.model_fields
    )


def test_default_settings_of_a_source_tree_are_the_code_defaults() -> None:
    loaded = load_default_settings(None)
    assert loaded.error is None
    assert loaded.value == libsolid.ViewerSettings()


def test_missing_default_settings_file_gives_the_code_defaults_without_error(
    tmp_path: Path,
) -> None:
    loaded = load_default_settings(tmp_path / "absent.json")
    assert loaded.error is None
    assert loaded.value == libsolid.ViewerSettings()


def test_default_settings_file_is_read(shipped_defaults: libsolid.ViewerSettings) -> None:
    loaded = load_default_settings(SHIPPED_DEFAULTS)
    assert loaded.error is None
    assert loaded.value == shipped_defaults
    assert loaded.value.light_intensity == 2.0


@pytest.mark.parametrize(
    "content, field",
    [
        ("{ not json", "document"),
        (json.dumps({"light_intensity": -1}), "light_intensity"),
        (json.dumps({"colour": 1}), "colour"),
    ],
)
def test_invalid_default_settings_give_the_code_defaults_and_an_error(
    tmp_path: Path, content: str, field: str
) -> None:
    path = tmp_path / "default-settings.json"
    path.write_text(content, encoding="utf-8")
    loaded = load_default_settings(path)
    assert loaded.value == libsolid.ViewerSettings()
    assert loaded.error is not None and str(path) in loaded.error and field in loaded.error


def test_unreadable_default_settings_are_an_error_not_an_exception(tmp_path: Path) -> None:
    loaded = load_default_settings(tmp_path)  # a directory
    assert loaded.error is not None
    assert loaded.value == libsolid.ViewerSettings()


def test_the_default_settings_tool_writes_the_code_defaults(tmp_path: Path) -> None:
    tool = runpy.run_path(str(TOOLS_DIR / "make_default_settings.py"))
    output = tmp_path / "share" / "app" / "default-settings.json"
    assert tool["main"]([str(output)]) == 0
    assert output.read_text(encoding="utf-8").endswith("}\n")
    loaded = load_default_settings(output)
    assert loaded.error is None
    assert loaded.value == libsolid.ViewerSettings()
    assert json.loads(output.read_text(encoding="utf-8")).keys() == (
        libsolid.ViewerSettings.model_fields.keys()
    ), "every field is written, so that a later change of a default is visible in the file"
    assert [entry.name for entry in output.parent.iterdir()] == [output.name]  # no temporary
    assert tool["main"]([]) == 2  # usage


def test_the_build_ships_the_default_settings_of_the_code() -> None:
    package = os.environ.get("SOLID_FRONTEND", "none")
    if package == "none":
        pytest.skip("no frontend is built: nothing ships the default settings")
    config = importlib.import_module(f"solid_{package}._config")
    assert config.DEFAULT_SETTINGS_FILE is not None
    shipped = Path(config.DEFAULT_SETTINGS_FILE)
    assert shipped.name == "default-settings.json" and shipped.parent.name == APP_ID
    assert shipped.is_file(), "the build generates the file (target ALL)"
    loaded = load_default_settings(shipped)
    assert loaded.error is None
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


# -- document portal ----------------------------------------------------------------------

RUNTIME_DIR = "/run/user/1000"
HOST_FILE = "/nonexistent-host/Models/a.glb"
_REAL_STAT = os.stat


class FakePortal:
    """Stand-ins for ``os.getxattr`` and ``os.access``: the portal file has a host path.

    Attributes:
        value: What the attribute holds, or the error that reading it raises.
        attribute_reads: The paths whose extended attribute was read.
        readable: The host paths that ``os.access`` accepts.
        sizes: The size that ``os.stat`` reports for a path (100 when it is not listed).
    """

    def __init__(self, value: bytes | OSError) -> None:
        self.value = value
        self.attribute_reads: list[str] = []
        self.readable: set[str] = {HOST_FILE}
        self.sizes: dict[str, int] = {}

    def getxattr(self, path: str, attribute: str) -> bytes:
        assert attribute == HOST_PATH_ATTRIBUTE
        self.attribute_reads.append(path)
        if isinstance(self.value, OSError):
            raise self.value
        return self.value

    def access(self, path: str, mode: int) -> bool:
        assert mode == os.R_OK
        return path in self.readable

    def stat(self, path: str | Path, **kwargs: Any) -> os.stat_result:
        """Give the portal file and the host file the same size, unless ``sizes`` says otherwise.

        Every other path (pytest's own) is looked up for real.
        """
        name = os.fspath(path)
        if not name.startswith("/nonexistent-host/") and "/doc/" not in name:
            return _REAL_STAT(name, **kwargs)
        size = self.sizes.get(name, 100)
        return os.stat_result((0o100644, 0, 0, 1, 0, 0, size, 0, 0, 0))


@pytest.fixture
def portal(monkeypatch: pytest.MonkeyPatch) -> Callable[[bytes | OSError], FakePortal]:
    """Return a factory that installs a fake document portal (``XDG_RUNTIME_DIR`` is set)."""

    def install(value: bytes | OSError) -> FakePortal:
        fake = FakePortal(value)
        monkeypatch.setenv("XDG_RUNTIME_DIR", RUNTIME_DIR)
        monkeypatch.setattr(os, "getxattr", fake.getxattr)
        monkeypatch.setattr(os, "access", fake.access)
        monkeypatch.setattr(os, "stat", fake.stat)
        return fake

    return install


@pytest.mark.parametrize(
    "path",
    [
        f"{RUNTIME_DIR}/doc/AbC123/a.glb",
        "/run/flatpak/doc/AbC123/a.glb",
        f"{RUNTIME_DIR}/doc//AbC123/./a.glb",
        f"{RUNTIME_DIR}/doc/AbC123/sub/../a.glb",
    ],
)
def test_a_document_portal_file_becomes_its_host_path(
    portal: Callable[[bytes | OSError], FakePortal], path: str
) -> None:
    fake = portal(HOST_FILE.encode())
    assert host_path(Path(path)) == Path(HOST_FILE)
    assert len(fake.attribute_reads) == 1 and fake.attribute_reads[0].endswith("/AbC123/a.glb")


def test_the_host_path_may_be_non_ascii_and_end_with_nul_bytes(
    portal: Callable[[bytes | OSError], FakePortal],
) -> None:
    fake = portal("/nonexistent-host/Téléchargements/a.glb".encode() + b"\0\0")
    fake.readable = {"/nonexistent-host/Téléchargements/a.glb"}
    assert host_path(Path(f"{RUNTIME_DIR}/doc/AbC123/a.glb")) == Path(
        "/nonexistent-host/Téléchargements/a.glb"
    )


@pytest.mark.parametrize(
    "path",
    [
        "/nonexistent-host/Models/a.glb",
        "relative/doc/AbC123/a.glb",
        f"{RUNTIME_DIR}/doc",  # the mount itself
        f"{RUNTIME_DIR}/docs/AbC123/a.glb",  # a sibling that only shares the prefix
        f"{RUNTIME_DIR}/other/doc/AbC123/a.glb",
        "/run/flatpak/docs/AbC123/a.glb",
        f"{RUNTIME_DIR}/doc/../a.glb",  # leaves the mount once normalised
        "/run/flatpak/doc/../../etc/a.glb",
    ],
)
def test_a_path_outside_the_document_portal_is_left_alone_and_never_read(
    portal: Callable[[bytes | OSError], FakePortal], path: str
) -> None:
    fake = portal(HOST_FILE.encode())
    given = Path(path)
    assert host_path(given) is given
    assert fake.attribute_reads == []


def test_only_the_flatpak_mount_counts_without_a_runtime_dir(
    portal: Callable[[bytes | OSError], FakePortal], monkeypatch: pytest.MonkeyPatch
) -> None:
    fake = portal(HOST_FILE.encode())
    monkeypatch.delenv("XDG_RUNTIME_DIR")
    other = Path(f"{RUNTIME_DIR}/doc/AbC123/a.glb")
    assert host_path(other) is other and fake.attribute_reads == []
    assert host_path(Path("/run/flatpak/doc/AbC123/a.glb")) == Path(HOST_FILE)


def test_a_relative_runtime_dir_is_not_a_document_mount(
    portal: Callable[[bytes | OSError], FakePortal], monkeypatch: pytest.MonkeyPatch
) -> None:
    fake = portal(HOST_FILE.encode())
    monkeypatch.setenv("XDG_RUNTIME_DIR", "run/user")
    other = Path("run/user/doc/AbC123/a.glb")
    assert host_path(other) is other and fake.attribute_reads == []


@pytest.mark.parametrize("code", [errno.ENODATA, errno.ENOTSUP, errno.ENOENT, errno.EACCES])
def test_a_file_without_the_attribute_is_left_alone(
    portal: Callable[[bytes | OSError], FakePortal], code: int
) -> None:
    portal(OSError(code, os.strerror(code)))
    given = Path(f"{RUNTIME_DIR}/doc/AbC123/a.glb")
    assert host_path(given) is given


@pytest.mark.parametrize(
    "value",
    [
        b"",
        b"\0",
        b"a.glb",
        b"Models/a.glb",
        b"./a.glb",
        b"/nonexistent-host/a\0b.glb",
        b"/missing.glb",
    ],
)
def test_an_unusable_host_path_is_ignored(
    portal: Callable[[bytes | OSError], FakePortal], value: bytes
) -> None:
    portal(value)
    given = Path(f"{RUNTIME_DIR}/doc/AbC123/a.glb")
    assert host_path(given) is given


def test_an_unreadable_host_file_is_ignored(
    portal: Callable[[bytes | OSError], FakePortal],
) -> None:
    fake = portal(HOST_FILE.encode())
    fake.readable = set()
    given = Path(f"{RUNTIME_DIR}/doc/AbC123/a.glb")
    assert host_path(given) is given


def test_the_host_path_is_normalised(portal: Callable[[bytes | OSError], FakePortal]) -> None:
    portal(b"/nonexistent-host//Models/../Models/a.glb")
    given = Path(f"{RUNTIME_DIR}/doc/AbC123/a.glb")
    assert host_path(given) == Path(HOST_FILE)


def test_another_file_at_the_host_path_is_ignored(
    portal: Callable[[bytes | OSError], FakePortal],
) -> None:
    """The sandbox shows only part of the host: the path may name a file of the runtime."""
    fake = portal(HOST_FILE.encode())
    given = Path(f"{RUNTIME_DIR}/doc/AbC123/a.glb")
    fake.sizes[HOST_FILE] = 7
    assert host_path(given) is given


def test_a_system_without_extended_attributes_is_left_alone(
    monkeypatch: pytest.MonkeyPatch,
) -> None:
    monkeypatch.delattr(os, "getxattr")
    given = Path("/run/flatpak/doc/AbC123/a.glb")
    assert host_path(given) is given


def test_a_real_file_outside_the_portal_is_left_alone(tmp_path: Path) -> None:
    model = tmp_path / "a.glb"
    model.write_bytes(b"")
    assert host_path(model) is model
