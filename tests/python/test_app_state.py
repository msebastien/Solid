"""Tests of solid_common.AppState (shared by both frontends), i18n and the Qt error kinds."""

from __future__ import annotations

import json
from collections.abc import Callable
from pathlib import Path

import pytest

import libsolid
from conftest import SHIPPED_DEFAULTS
from solid_common import (
    AppState,
    UiState,
    describe_kind,
    kind_from_int,
    load_settings,
    load_ui_state,
)
from solid_common import i18n
from solid_common.load_errors import QT_LOAD_ERROR_KINDS


class FakeScheduler:
    """A timer that fires when the test says so."""

    def __init__(self) -> None:
        self.pending: dict[int, Callable[[], None]] = {}
        self.scheduled = 0
        self.cancelled = 0
        self._next = 1

    def schedule(self, delay_ms: int, callback: Callable[[], None]) -> object:
        handle = self._next
        self._next += 1
        self.pending[handle] = callback
        self.scheduled += 1
        return handle

    def cancel(self, handle: object) -> None:
        assert isinstance(handle, int) and handle in self.pending, "cancelled a fired timer"
        del self.pending[handle]
        self.cancelled += 1

    def fire(self) -> None:
        for handle, callback in list(self.pending.items()):
            del self.pending[handle]
            callback()


class Fixture:
    """An AppState on files of a temporary directory."""

    def __init__(self, directory: Path) -> None:
        self.scheduler = FakeScheduler()
        self.errors: list[OSError] = []
        self.settings_path = directory / "config" / "settings.json"
        self.state_path = directory / "state" / "state.json"
        self.default_settings_path = directory / "share" / "default-settings.json"
        self.state = AppState(
            self.scheduler,
            self.errors.append,
            self.settings_path,
            self.state_path,
            default_settings_path=self.default_settings_path,
        )


@pytest.fixture
def fixture(tmp_path: Path) -> Fixture:
    return Fixture(tmp_path)


def test_missing_files_give_defaults_and_no_error(fixture: Fixture) -> None:
    fixture.state.load()
    assert fixture.state.settings == libsolid.ViewerSettings()
    assert fixture.state.ui_state == UiState()
    assert fixture.state.take_startup_error() is None


def test_invalid_file_gives_defaults_and_the_error_once(fixture: Fixture) -> None:
    fixture.settings_path.parent.mkdir(parents=True)
    fixture.settings_path.write_text("{not json", encoding="utf-8")
    fixture.state.load()
    assert fixture.state.settings == libsolid.ViewerSettings()
    error = fixture.state.take_startup_error()
    assert error is not None and "settings.json" in error
    assert fixture.state.take_startup_error() is None  # only the first window shows it


def ship_defaults(fixture: Fixture) -> libsolid.ViewerSettings:
    """Put the shipped default settings in place and return what they hold (not the code ones)."""
    fixture.default_settings_path.parent.mkdir(parents=True)
    fixture.default_settings_path.write_bytes(SHIPPED_DEFAULTS.read_bytes())
    shipped = libsolid.ViewerSettings.model_validate_json(SHIPPED_DEFAULTS.read_text("utf-8"))
    assert shipped != libsolid.ViewerSettings(), "the fixture must differ from the code defaults"
    return shipped


def test_default_settings_are_the_code_defaults_without_a_shipped_file(
    fixture: Fixture,
) -> None:
    assert fixture.state.default_settings == libsolid.ViewerSettings()  # before load()
    fixture.state.load()  # the file does not exist
    assert fixture.state.default_settings == libsolid.ViewerSettings()
    assert fixture.state.take_startup_error() is None
    source_tree = AppState(FakeScheduler(), fixture.errors.append, fixture.settings_path)
    source_tree.load()
    assert source_tree.default_settings == libsolid.ViewerSettings()


def test_shipped_defaults_are_the_settings_of_a_first_start(fixture: Fixture) -> None:
    shipped = ship_defaults(fixture)
    assert fixture.state.default_settings == libsolid.ViewerSettings()  # read by load() only
    fixture.state.load()
    assert fixture.state.default_settings == shipped
    assert fixture.state.settings == shipped  # there is no preferences file
    assert fixture.state.take_startup_error() is None
    assert not fixture.settings_path.exists()  # nothing is written until the user changes one


def test_default_settings_are_a_copy(fixture: Fixture) -> None:
    shipped = ship_defaults(fixture)
    fixture.state.load()
    fixture.state.default_settings.light_intensity = 0.1  # on the copy it returned
    assert fixture.state.default_settings == shipped
    assert fixture.state.default_settings is not fixture.state.settings


def test_invalid_user_file_gives_the_shipped_defaults_and_the_error(fixture: Fixture) -> None:
    shipped = ship_defaults(fixture)
    fixture.settings_path.parent.mkdir(parents=True)
    fixture.settings_path.write_text("{not json", encoding="utf-8")
    fixture.state.load()
    assert fixture.state.settings == shipped
    error = fixture.state.take_startup_error()
    assert error is not None and "settings.json" in error and "default-settings" not in error


def test_the_user_file_wins_over_the_shipped_defaults(fixture: Fixture) -> None:
    shipped = ship_defaults(fixture)
    fixture.settings_path.parent.mkdir(parents=True)
    fixture.settings_path.write_text('{"light_intensity": 0.5}', encoding="utf-8")
    fixture.state.load()
    # The file only holds what the user changed: everything else is still the shipped default.
    assert fixture.state.settings == shipped.model_copy(update={"light_intensity": 0.5})
    assert fixture.state.default_settings == shipped  # what Restore Defaults will use
    assert fixture.state.take_startup_error() is None


def test_invalid_shipped_file_gives_the_code_defaults_and_the_error(fixture: Fixture) -> None:
    fixture.default_settings_path.parent.mkdir(parents=True)
    fixture.default_settings_path.write_text('{"light_intensity": -1}', encoding="utf-8")
    fixture.state.load()
    assert fixture.state.default_settings == libsolid.ViewerSettings()
    assert fixture.state.settings == libsolid.ViewerSettings()
    error = fixture.state.take_startup_error()
    assert error is not None and "default-settings.json" in error and "light_intensity" in error


def test_every_bad_file_is_in_the_startup_error(fixture: Fixture) -> None:
    fixture.default_settings_path.parent.mkdir(parents=True)
    fixture.default_settings_path.write_text("{not json", encoding="utf-8")
    for path in (fixture.settings_path, fixture.state_path):
        path.parent.mkdir(parents=True)
        path.write_text("{not json", encoding="utf-8")
    fixture.state.load()
    error = fixture.state.take_startup_error()
    assert error is not None
    lines = error.splitlines()
    assert len(lines) == 3
    # In the order of loading: the shipped defaults, the preferences, the window state.
    assert "default-settings.json" in lines[0]
    assert "settings.json" in lines[1] and "default" not in lines[1]
    assert "state.json" in lines[2]


def test_shipped_defaults_are_read_once(fixture: Fixture) -> None:
    shipped = ship_defaults(fixture)
    fixture.state.load()
    fixture.default_settings_path.write_text("{}", encoding="utf-8")  # changed under its feet
    assert fixture.state.default_settings == shipped


def test_update_settings_returns_only_the_changed_options(fixture: Fixture) -> None:
    fixture.state.load()
    changed = fixture.state.update_settings(libsolid.ViewerSettings(light_intensity=2.0))
    assert changed == {"render.light.intensity"}
    assert fixture.state.settings.light_intensity == 2.0
    assert fixture.state.update_settings(fixture.state.settings) == set()


def test_changes_are_written_once_after_the_delay(fixture: Fixture) -> None:
    fixture.state.load()
    for intensity in (1.5, 2.0, 2.5):  # dragging a slider
        fixture.state.update_settings(libsolid.ViewerSettings(light_intensity=intensity))
    assert not fixture.settings_path.exists()
    assert len(fixture.scheduler.pending) == 1  # each change replaced the pending timer
    fixture.scheduler.fire()
    assert load_settings(fixture.settings_path).value.light_intensity == 2.5


def test_a_new_default_reaches_the_user_who_did_not_change_that_preference(
    fixture: Fixture,
) -> None:
    shipped = ship_defaults(fixture)
    fixture.state.load()
    fixture.state.update_settings(fixture.state.settings.model_copy(update={"grid": True}))
    fixture.scheduler.fire()
    assert json.loads(fixture.settings_path.read_text(encoding="utf-8")) == {"grid": True}
    # A new version ships another default for a preference that the user left alone.
    upgraded = shipped.model_copy(update={"light_intensity": shipped.light_intensity + 1.0})
    fixture.default_settings_path.write_text(upgraded.model_dump_json(), encoding="utf-8")
    later = AppState(
        FakeScheduler(),
        fixture.errors.append,
        fixture.settings_path,
        fixture.state_path,
        default_settings_path=fixture.default_settings_path,
    )
    later.load()
    assert later.settings == upgraded.model_copy(update={"grid": True})


def test_flush_writes_what_is_pending_and_cancels_the_timer(fixture: Fixture) -> None:
    fixture.state.load()
    fixture.state.remember_open(Path("/models/a/cube.obj"))
    fixture.state.flush()
    assert not fixture.scheduler.pending
    assert load_ui_state(fixture.state_path).value.last_folder == Path("/models/a")
    fixture.state.flush()  # nothing pending: no error, no second write needed
    assert not fixture.errors


def test_a_failed_save_is_reported_and_retried(fixture: Fixture) -> None:
    fixture.state.load()
    fixture.settings_path.parent.parent.mkdir(parents=True, exist_ok=True)
    fixture.settings_path.parent.write_text("a file where a directory is needed", encoding="utf-8")
    fixture.state.update_settings(libsolid.ViewerSettings(light_intensity=3.0))
    fixture.scheduler.fire()
    assert len(fixture.errors) == 1
    fixture.settings_path.parent.unlink()
    fixture.state.flush()  # the flag stayed set: the shutdown retries
    assert load_settings(fixture.settings_path).value.light_intensity == 3.0
    assert len(fixture.errors) == 1


def test_last_folder_is_recorded_only_when_it_changes(fixture: Fixture) -> None:
    fixture.state.load()
    fixture.state.remember_open(Path("/models/a/one.obj"))
    scheduled = fixture.scheduler.scheduled
    fixture.state.remember_open(Path("/models/a/two.obj"))
    assert fixture.scheduler.scheduled == scheduled
    assert fixture.state.last_folder == Path("/models/a")


def test_window_size_is_kept_while_maximized_and_ignored_in_fullscreen(
    fixture: Fixture,
) -> None:
    fixture.state.load()
    fixture.state.remember_window(1000, 700, False)
    fixture.state.remember_window(1920, 1080, True)  # maximized: the normal size stays
    assert (fixture.state.ui_state.width, fixture.state.ui_state.height) == (1000, 700)
    assert fixture.state.ui_state.maximized is True
    fixture.state.remember_window(1920, 1080, False, fullscreen=True)  # the screen, not the window
    assert fixture.state.ui_state.maximized is True
    assert (fixture.state.ui_state.width, fixture.state.ui_state.height) == (1000, 700)


def test_an_absurd_window_size_is_ignored(fixture: Fixture) -> None:
    fixture.state.load()
    fixture.state.remember_window(5, 5, False)
    assert fixture.state.ui_state == UiState()


def test_qt_load_error_kinds_follow_the_plugin_order() -> None:
    # SolidView.LoadErrorKind: NotFound, UnsupportedFormat, UnsupportedContent, ReaderFailed,
    # ModelCleared (src/qt/plugin/solid_view.hpp).
    names = [kind.name for kind in QT_LOAD_ERROR_KINDS]
    assert names == [
        "NOT_FOUND",
        "UNSUPPORTED_FORMAT",
        "UNSUPPORTED_CONTENT",
        "READER_FAILED",
        "MODEL_CLEARED",
    ]
    assert [kind_from_int(index) for index in range(5)] == list(QT_LOAD_ERROR_KINDS)
    assert kind_from_int(99) is libsolid.LoadErrorKind.READER_FAILED
    assert kind_from_int(-1) is libsolid.LoadErrorKind.READER_FAILED


def test_describe_kind_names_the_file_and_translates_the_fixed_text() -> None:
    text = describe_kind("a.glb", libsolid.LoadErrorKind.NOT_FOUND, lambda s: f"<{s}>")
    assert text == "<“a.glb” was not found.>"
    plain = describe_kind("b.obj", libsolid.LoadErrorKind.MODEL_CLEARED)
    assert plain == "“b.obj” could not be read and nothing could be restored."


def test_i18n_falls_back_to_the_message_without_a_catalog(tmp_path: Path) -> None:
    i18n.setup("solid-test-absent", str(tmp_path))
    assert i18n.DOMAIN == "solid"
    assert i18n.dgettext("Open a 3D Model", "solid-test-absent") == "Open a 3D Model"
    assert i18n.dpgettext("HDRI image", "None", "solid-test-absent") == "None"
    assert i18n.dngettext("one file", "many files", 1, "solid-test-absent") == "one file"
    assert i18n.dngettext("one file", "many files", 2, "solid-test-absent") == "many files"
