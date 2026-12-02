"""ViewerSettings: validation, defaults, JSON round-trip, and the link with RenderSettings."""

from __future__ import annotations

import json
import math
from pathlib import Path
from collections.abc import Iterator
from typing import Any

import pytest
from pydantic import ValidationError

import libsolid
from conftest import make_offscreen
from libsolid import Antialiasing, Skybox, ViewerSettings


def customized() -> ViewerSettings:
    """Return preferences that differ from the defaults in every field."""
    return ViewerSettings(
        hdri_file=Path("/somewhere/sky.hdr"),
        hdri_ambient=True,
        skybox=Skybox.BLURRED,
        background_color=(0.25, 0.5, 0.75),
        light_intensity=2.5,
        tone_mapping=False,
        antialiasing=Antialiasing.SSAA,
        ambient_occlusion=True,
        grid=True,
        edges=True,
        up_direction=(0.0, 0.0, 1.0),
    )


def test_defaults_are_those_of_a_fresh_engine(headless: libsolid.Engine) -> None:
    assert ViewerSettings.from_render_settings(headless.settings) == ViewerSettings()


def test_applying_the_defaults_is_idempotent_and_keeps_the_effective_values(
    headless: libsolid.Engine,
) -> None:
    ViewerSettings().apply(headless.settings)
    first = headless.scene_model().options
    ViewerSettings().apply(headless.settings)
    assert headless.scene_model().options == first
    assert ViewerSettings.from_render_settings(headless.settings) == ViewerSettings()


def test_apply_then_read_back(headless: libsolid.Engine) -> None:
    wanted = customized()
    wanted.apply(headless.settings)
    assert headless.settings.skybox == Skybox.BLURRED
    assert headless.settings.background_color == [0.25, 0.5, 0.75]
    assert ViewerSettings.from_render_settings(headless.settings) == wanted


def test_apply_can_unset_the_optional_values(headless: libsolid.Engine) -> None:
    customized().apply(headless.settings)
    ViewerSettings().apply(headless.settings)
    assert headless.settings.hdri_file is None
    assert headless.settings.edges is None
    assert ViewerSettings.from_render_settings(headless.settings) == ViewerSettings()


def test_apply_on_a_closed_engine_raises() -> None:
    engine = libsolid.Engine.create_headless()
    settings = engine.settings
    engine.close()
    with pytest.raises(libsolid.Error):
        ViewerSettings().apply(settings)
    with pytest.raises(libsolid.Error):
        ViewerSettings.from_render_settings(settings)


def test_json_round_trip() -> None:
    wanted = customized()
    text = wanted.model_dump_json()
    assert ViewerSettings.model_validate_json(text) == wanted
    defaults = ViewerSettings()
    assert ViewerSettings.model_validate_json(defaults.model_dump_json()) == defaults


def test_json_uses_readable_names() -> None:
    data: dict[str, Any] = json.loads(customized().model_dump_json())
    assert data["skybox"] == "blurred"
    assert data["antialiasing"] == "ssaa"
    assert data["hdri_file"] == "/somewhere/sky.hdr"
    assert data["background_color"] == [0.25, 0.5, 0.75]
    assert data["edges"] is True
    assert json.loads(ViewerSettings().model_dump_json())["edges"] is None


def test_enum_names_are_case_insensitive() -> None:
    settings = ViewerSettings.model_validate({"skybox": "Enabled", "antialiasing": " TAA "})
    assert settings.skybox == Skybox.ENABLED
    assert settings.antialiasing == Antialiasing.TAA


def test_partial_documents_use_the_defaults() -> None:
    settings = ViewerSettings.model_validate_json('{"grid": true}')
    assert settings.grid is True
    assert settings.model_copy(update={"grid": False}) == ViewerSettings()


def test_unknown_keys_are_rejected() -> None:
    with pytest.raises(ValidationError, match="extra_forbidden"):
        ViewerSettings.model_validate({"gird": True})


@pytest.mark.parametrize(
    "field, value",
    [
        ("skybox", "cubemap"),
        ("antialiasing", "msaa"),
        ("light_intensity", -0.1),
        ("light_intensity", math.inf),
        ("light_intensity", math.nan),
        ("background_color", (0.0, 0.0)),
        ("background_color", (0.0, 0.0, 1.5)),
        ("background_color", (-0.1, 0.0, 0.0)),
        ("up_direction", (0.0, 0.0, 0.0)),
        ("up_direction", (0.0, math.inf, 0.0)),
        ("up_direction", (0.0, 1.0)),
        ("tone_mapping", "maybe"),
        ("edges", "sometimes"),
    ],
)
def test_invalid_values_are_rejected(field: str, value: object) -> None:
    with pytest.raises(ValidationError):
        ViewerSettings.model_validate({field: value})


def test_assignment_is_validated() -> None:
    settings = ViewerSettings()
    settings.light_intensity = 3.0
    assert settings.light_intensity == 3.0
    with pytest.raises(ValidationError):
        settings.light_intensity = -1.0
    assert settings.light_intensity == 3.0
    settings.skybox = "blurred"  # type: ignore[assignment]
    assert settings.skybox == Skybox.BLURRED


def test_the_up_direction_need_not_be_normalized() -> None:
    assert ViewerSettings(up_direction=(0.0, 3.0, 0.0)).up_direction == (0.0, 3.0, 0.0)


def test_from_render_settings_rejects_values_outside_the_model(headless: libsolid.Engine) -> None:
    headless.settings.background_color = [2.0, 0.0, 0.0]  # accepted by the engine
    with pytest.raises(ValidationError):
        ViewerSettings.from_render_settings(headless.settings)


def test_json_schema_lists_the_names() -> None:
    schema = ViewerSettings.model_json_schema()
    assert schema["properties"]["skybox"]["enum"] == ["disabled", "enabled", "blurred"]
    assert schema["additionalProperties"] is False


OPTION_NAMES = {
    "render.hdri.file",
    "render.hdri.ambient",
    "render.background.skybox",
    "render.background.color",
    "render.light.intensity",
    "render.effect.tone_mapping",
    "render.effect.antialiasing.mode",
    "render.effect.ambient_occlusion",
    "render.grid.enable",
    "render.show_edges",
    "scene.up_direction",
}


def test_to_options_of_the_defaults() -> None:
    assert ViewerSettings().to_options() == {
        "render.hdri.file": None,
        "render.hdri.ambient": False,
        "render.background.skybox": "disabled",
        "render.background.color": [0.2, 0.2, 0.2],
        "render.light.intensity": 1.0,
        "render.effect.tone_mapping": True,
        "render.effect.antialiasing.mode": "fxaa",
        "render.effect.ambient_occlusion": False,
        "render.grid.enable": False,
        "render.show_edges": None,
        "scene.up_direction": [0.0, 1.0, 0.0],
    }


def test_to_options_of_customized_settings() -> None:
    assert customized().to_options() == {
        "render.hdri.file": "/somewhere/sky.hdr",
        "render.hdri.ambient": True,
        "render.background.skybox": "blurred",
        "render.background.color": [0.25, 0.5, 0.75],
        "render.light.intensity": 2.5,
        "render.effect.tone_mapping": False,
        "render.effect.antialiasing.mode": "ssaa",
        "render.effect.ambient_occlusion": True,
        "render.grid.enable": True,
        "render.show_edges": True,
        "scene.up_direction": [0.0, 0.0, 1.0],
    }


def test_to_options_has_every_option_and_plain_types() -> None:
    options = ViewerSettings(
        light_intensity=2, background_color=(0, 1, 0), up_direction=(0, 0, 3)
    ).to_options()
    assert set(options) == OPTION_NAMES
    assert type(options["render.light.intensity"]) is float
    for name in ("render.background.color", "scene.up_direction"):
        value = options[name]
        assert type(value) is list
        assert all(type(channel) is float for channel in value)
    assert options["scene.up_direction"] == [0.0, 0.0, 3.0]
    json.dumps(options)  # nothing but JSON types: it also crosses into QML
    assert options is not ViewerSettings().to_options()


def test_to_options_returns_a_copy() -> None:
    settings = ViewerSettings()
    settings.to_options()["render.background.color"] = [1.0, 1.0, 1.0]
    assert settings.to_options()["render.background.color"] == [0.2, 0.2, 0.2]


@pytest.mark.parametrize("edges", [None, True, False])
def test_to_options_edges_is_tri_state(edges: bool | None) -> None:
    assert ViewerSettings(edges=edges).to_options()["render.show_edges"] is edges


def set_options(engine: libsolid.Engine, settings: ViewerSettings) -> None:
    """Apply settings the way the frontends do: option by option, through the generic bridge."""
    for name, value in settings.to_options().items():
        engine.settings.set(name, value)


@pytest.fixture(params=["defaults", "customized"])
def preferences(request: pytest.FixtureRequest) -> ViewerSettings:
    return ViewerSettings() if request.param == "defaults" else customized()


def test_to_options_matches_apply_on_a_headless_engine(preferences: ViewerSettings) -> None:
    with (
        libsolid.Engine.create_headless() as applied,
        libsolid.Engine.create_headless() as generic,
    ):
        preferences.apply(applied.settings)
        set_options(generic, preferences)
        assert applied.scene_model().options == generic.scene_model().options
        assert set(applied.scene_model().options) == {
            name for name, value in preferences.to_options().items() if value is not None
        }
        assert ViewerSettings.from_render_settings(generic.settings) == preferences


@pytest.fixture
def two_offscreen() -> Iterator[tuple[libsolid.Engine, libsolid.Engine]]:
    first = make_offscreen()
    try:
        second = make_offscreen()
    except BaseException:
        first.close()
        raise
    try:
        yield first, second
    finally:
        second.close()
        first.close()


def test_to_options_matches_apply_on_an_offscreen_engine(
    two_offscreen: tuple[libsolid.Engine, libsolid.Engine], preferences: ViewerSettings
) -> None:
    applied, generic = two_offscreen
    preferences.apply(applied.settings)
    set_options(generic, preferences)
    options = applied.scene_model().options
    assert options == generic.scene_model().options
    assert options == {
        name: value for name, value in preferences.to_options().items() if value is not None
    }


def test_to_options_unsets_what_apply_unsets(
    two_offscreen: tuple[libsolid.Engine, libsolid.Engine],
) -> None:
    applied, generic = two_offscreen
    for engine in (applied, generic):
        engine.settings.edges = True
    ViewerSettings().apply(applied.settings)
    set_options(generic, ViewerSettings())
    assert "render.show_edges" not in applied.scene_model().options
    assert applied.scene_model().options == generic.scene_model().options
