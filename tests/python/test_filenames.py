"""File names that are not valid UTF-8 must never turn into a bare RuntimeError.

POSIX file names are bytes. Python decodes them with the surrogateescape error handler (so
b"\\xff" becomes "\\udcff"), and libsolid must do the same wherever a name reaches Python: in
exception messages, in event fields and in repr().
"""

from __future__ import annotations

import os
import shutil
import stat
from collections.abc import Iterator
from pathlib import Path

import pytest

import libsolid
from conftest import data_file

BAD_NAME = b"\xff.obj"
BAD_TEXT = os.fsdecode(BAD_NAME)
MISSING_BYTES = b"\xfe-missing.obj"


def bad_path(directory: Path, name: bytes) -> Path:
    """Return directory / name, where name is raw bytes."""
    return Path(os.fsdecode(os.fsencode(directory) + b"/" + name))


@pytest.fixture
def bad_model(tmp_path: Path) -> Path:
    """A loadable model whose name is not valid UTF-8 (skipped if the file system refuses)."""
    target = bad_path(tmp_path, BAD_NAME)
    try:
        shutil.copy(data_file("cube.obj"), target)
    except OSError as error:
        pytest.skip(f"this file system refuses non-UTF-8 file names: {error}")
    return target


def test_open_loads_a_file_with_a_non_utf8_name(bad_model: Path) -> None:
    with libsolid.Engine.create_headless() as engine:
        info = engine.open(bad_model)
    assert info.path == bad_model
    text = repr(info)
    assert text.startswith("ModelInfo(path='") and BAD_TEXT in text


def test_load_error_for_a_missing_non_utf8_file_is_a_load_error(tmp_path: Path) -> None:
    missing = bad_path(tmp_path, MISSING_BYTES)
    with libsolid.Engine.create_headless() as engine:
        with pytest.raises(libsolid.LoadError) as raised:
            engine.open(missing)
    error = raised.value
    assert type(error) is libsolid.LoadError, "not a bare RuntimeError"
    assert error.kind == libsolid.LoadErrorKind.NOT_FOUND
    assert os.fsdecode(MISSING_BYTES) in error.message
    assert os.fsdecode(MISSING_BYTES) in str(error)


def test_viewer_events_and_reprs_with_a_non_utf8_name(tmp_path: Path, bad_model: Path) -> None:
    missing = bad_path(tmp_path, MISSING_BYTES)
    with libsolid.Viewer() as viewer:
        viewer.attach_engine(libsolid.Engine.create_headless())
        viewer.request_open(bad_model)
        viewer.render_frame()
        viewer.request_open(missing)
        viewer.render_frame()
        events = viewer.drain_events()

        loaded = [event for event in events if isinstance(event, libsolid.ModelLoaded)]
        assert [event.info.path for event in loaded] == [bad_model]
        failed = [event for event in events if isinstance(event, libsolid.LoadFailed)]
        assert [event.path for event in failed] == [missing]
        error = failed[0].error  # used to raise UnicodeDecodeError
        assert isinstance(error, libsolid.LoadError)
        assert os.fsdecode(MISSING_BYTES) in error.message
        assert os.fsdecode(MISSING_BYTES) in repr(failed[0])
        for event in events:
            assert repr(event)
        state = viewer.navigator_state
        assert state.current == bad_model
        assert BAD_TEXT in repr(state)


def test_a_non_utf8_option_string_round_trips(tmp_path: Path) -> None:
    path = bad_path(tmp_path, MISSING_BYTES)
    with libsolid.Engine.create_headless() as engine:
        settings = engine.settings
        settings.hdri_file = path
        value = settings.get("render.hdri.file")
        assert isinstance(value, str) and os.fsdecode(MISSING_BYTES) in value
        text = settings.get_string("render.hdri.file")  # used to raise UnicodeDecodeError
        assert text == value
        settings.hdri_file = None
        settings.set("render.hdri.file", value)  # used to raise OptionError (not convertible)
        assert settings.hdri_file == path
        settings.hdri_file = None
        settings.set_string("render.hdri.file", text)
        assert settings.hdri_file == path


@pytest.fixture
def unlistable(tmp_path: Path) -> Iterator[Path]:
    """A directory with a non-UTF-8 name that can be traversed but not listed."""
    if os.geteuid() == 0:
        pytest.skip("root ignores directory permissions")
    directory = bad_path(tmp_path, b"\xfd-dir")
    try:
        os.mkdir(directory)
    except OSError as error:
        pytest.skip(f"this file system refuses non-UTF-8 file names: {error}")
    shutil.copy(data_file("cube.obj"), directory / "cube.obj")
    os.chmod(directory, stat.S_IWUSR | stat.S_IXUSR)
    try:
        try:
            os.listdir(directory)
        except PermissionError:
            yield directory
        else:
            pytest.skip("this file system still lists a directory without read permission")
    finally:
        os.chmod(directory, stat.S_IRWXU)


def test_an_unlistable_directory_is_reported_and_the_file_still_loads(unlistable: Path) -> None:
    model = unlistable / "cube.obj"
    with libsolid.Viewer() as viewer:
        viewer.attach_engine(libsolid.Engine.create_headless())
        viewer.request_open(model)
        viewer.render_frame()
        events = viewer.drain_events()
        loaded = [event for event in events if isinstance(event, libsolid.ModelLoaded)]
        assert [event.info.path for event in loaded] == [model]
        state = viewer.navigator_state
        assert (state.current, state.index, state.count) == (model, 0, 1)
        problems = [event for event in events if isinstance(event, libsolid.OperationFailed)]
        assert len(problems) == 1
        assert "cannot list" in problems[0].message
        assert os.fsdecode(b"\xfd-dir") in problems[0].message
        assert repr(problems[0])
        assert viewer.request_next() is False
