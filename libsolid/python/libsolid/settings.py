"""Persistent viewer preferences, validated with Pydantic and applicable to an engine.

:class:`ViewerSettings` holds the typed render settings of :class:`libsolid.RenderSettings`.
Both graphical frontends store the user preferences through it, so that they stay at parity:
the model is dumped to and loaded from JSON, validated on load and on assignment, and applied
to a live :class:`~libsolid.RenderSettings` with :meth:`ViewerSettings.apply`.

The defaults are those of a fresh engine (the Solid presets included), so applying a default
``ViewerSettings`` leaves the effective rendering unchanged. It does record every option as an
explicit override of the engine (visible in ``scene_model().options``), even at its default value.

Example:
    >>> settings = ViewerSettings(skybox=Skybox.BLURRED, light_intensity=1.5)
    >>> restored = ViewerSettings.model_validate_json(settings.model_dump_json())
    >>> restored == settings
    True
"""

from __future__ import annotations

import enum
import math
from pathlib import Path
from typing import TYPE_CHECKING, Annotated, Self, TypeVar

from pydantic import (
    BaseModel,
    BeforeValidator,
    ConfigDict,
    Field,
    PlainSerializer,
    WithJsonSchema,
    field_validator,
)

from ._core import Antialiasing, RenderSettings, Skybox

if TYPE_CHECKING:
    from . import OptionValue

__all__ = ["ViewerSettings"]

_E = TypeVar("_E", bound=enum.Enum)


def _enum_by_name(kind: type[_E]) -> BeforeValidator:
    """Build a validator that accepts a member or its case-insensitive name, e.g. ``"fxaa"``.

    Args:
        kind: The enumeration to look the names up in.

    Returns:
        A validator that runs before the validation of the member itself. It converts a string
        to a member, raises ``ValueError`` for an unknown name, and passes any other value on.
    """

    def parse(value: object) -> object:
        if isinstance(value, str):
            try:
                return kind[value.strip().upper()]
            except KeyError:
                expected = ", ".join(member.name.lower() for member in kind)
                raise ValueError(
                    f"unknown {kind.__name__} {value!r}, expected one of {expected}"
                ) from None
        return value

    return BeforeValidator(parse)


def _enum_name(member: enum.Enum) -> str:
    """Serialize an enum member as its lowercase name, the text that the JSON file holds.

    Args:
        member: The member to serialize.

    Returns:
        The lowercase name of the member.
    """
    return member.name.lower()


def _enum_schema(kind: type[enum.Enum]) -> WithJsonSchema:
    """Describe the lowercase names that :func:`_enum_name` produces.

    Args:
        kind: The enumeration to describe.

    Returns:
        A JSON schema override listing the names as the allowed strings.
    """
    return WithJsonSchema({"type": "string", "enum": [member.name.lower() for member in kind]})


SkyboxMode = Annotated[
    Skybox, _enum_by_name(Skybox), PlainSerializer(_enum_name), _enum_schema(Skybox)
]
"""A :class:`~libsolid.Skybox`, written as ``"disabled"``, ``"enabled"`` or ``"blurred"``."""

AntialiasingMode = Annotated[
    Antialiasing,
    _enum_by_name(Antialiasing),
    PlainSerializer(_enum_name),
    _enum_schema(Antialiasing),
]
"""An :class:`~libsolid.Antialiasing`: ``"none"``, ``"fxaa"``, ``"ssaa"`` or ``"taa"``."""

Unit = Annotated[float, Field(ge=0.0, le=1.0, allow_inf_nan=False)]
"""A finite float in ``[0, 1]``."""

Coordinate = Annotated[float, Field(allow_inf_nan=False)]
"""A finite float."""


class ViewerSettings(BaseModel):
    """Validated render preferences of a viewer.

    Unknown keys are rejected (``extra="forbid"``) and assignments are validated too, so an
    instance is always valid. ``hdri_file`` is not checked for existence: a file may disappear
    between two sessions, and the engine reports that when the settings are applied.

    Attributes:
        hdri_file: HDRI environment image, or ``None`` for none.
        hdri_ambient: Whether the HDRI lights the model.
        skybox: How the HDRI is drawn behind the model.
        background_color: Background RGB, each component in ``[0, 1]``.
        light_intensity: Global light intensity multiplier, ``>= 0``.
        tone_mapping: Whether tone mapping is enabled.
        antialiasing: Anti-aliasing technique.
        ambient_occlusion: Whether ambient occlusion is enabled.
        grid: Whether the ground grid is drawn.
        edges: ``True`` or ``False`` to force the edge display, ``None`` to let the model decide.
        up_direction: World up vector (not required to be normalized, but not null).
    """

    model_config = ConfigDict(extra="forbid", validate_assignment=True)

    hdri_file: Path | None = None
    hdri_ambient: bool = False
    skybox: SkyboxMode = Skybox.DISABLED
    background_color: tuple[Unit, Unit, Unit] = (0.2, 0.2, 0.2)
    light_intensity: Annotated[float, Field(ge=0.0, allow_inf_nan=False)] = 1.0
    tone_mapping: bool = True
    antialiasing: AntialiasingMode = Antialiasing.FXAA
    ambient_occlusion: bool = False
    grid: bool = False
    edges: bool | None = None
    up_direction: tuple[Coordinate, Coordinate, Coordinate] = (0.0, 1.0, 0.0)

    @field_validator("up_direction")
    @classmethod
    def _up_direction_is_not_null(
        cls, value: tuple[float, float, float]
    ) -> tuple[float, float, float]:
        """Reject the null vector, which has no direction.

        Args:
            value: The validated up direction.

        Returns:
            The unchanged value.

        Raises:
            ValueError: If every component is zero.
        """
        if math.hypot(*value) == 0.0:
            raise ValueError("the up direction must not be the null vector")
        return value

    def apply(self, settings: RenderSettings) -> None:
        """Apply every preference to a live engine.

        All the options are set, so each one becomes an explicit override of the engine, even
        when it equals the default. Applying is idempotent.

        Args:
            settings: The ``settings`` of an :class:`~libsolid.Engine`.

        Raises:
            libsolid.OptionError: If the engine rejects a value.
            libsolid.Error: If the engine was closed.
        """
        settings.hdri_file = self.hdri_file
        settings.hdri_ambient = self.hdri_ambient
        settings.skybox = self.skybox
        settings.background_color = self.background_color
        settings.light_intensity = self.light_intensity
        settings.tone_mapping = self.tone_mapping
        settings.antialiasing = self.antialiasing
        settings.ambient_occlusion = self.ambient_occlusion
        settings.grid = self.grid
        settings.edges = self.edges
        settings.up_direction = self.up_direction

    def to_options(self) -> dict[str, OptionValue | None]:
        """Return the generic engine options that :meth:`apply` sets.

        The keys are f3d option names and the values what the generic option bridge takes
        (``Viewer.request_set_option`` on the GTK side, ``SolidView.setOption`` on the Qt side),
        so that both frontends apply identical settings. ``None`` means that the option is
        unset (no HDRI, edges decided by the model). Every option is present, as in
        :meth:`apply`. Setting these options on an engine gives the same
        ``scene_model().options`` as :meth:`apply`.

        Returns:
            A new dictionary, ordered like the fields of the model. Floats are real floats
            and vectors are lists, never tuples.
        """
        return {
            "render.hdri.file": None if self.hdri_file is None else str(self.hdri_file),
            "render.hdri.ambient": self.hdri_ambient,
            "render.background.skybox": self.skybox.name.lower(),
            "render.background.color": [float(channel) for channel in self.background_color],
            "render.light.intensity": float(self.light_intensity),
            "render.effect.tone_mapping": self.tone_mapping,
            "render.effect.antialiasing.mode": self.antialiasing.name.lower(),
            "render.effect.ambient_occlusion": self.ambient_occlusion,
            "render.grid.enable": self.grid,
            "render.show_edges": self.edges,
            "scene.up_direction": [float(axis) for axis in self.up_direction],
        }

    @classmethod
    def from_render_settings(cls, settings: RenderSettings) -> Self:
        """Read the current preferences of a live engine.

        Args:
            settings: The ``settings`` of an :class:`~libsolid.Engine`.

        Returns:
            The validated preferences. Values set through the generic option bridge that
            fall outside what this model accepts (for instance a background component
            above 1) raise a validation error rather than being silently altered.

        Raises:
            pydantic.ValidationError: If the engine holds a value this model rejects.
            libsolid.Error: If the engine was closed.
        """
        return cls.model_validate(
            {
                "hdri_file": settings.hdri_file,
                "hdri_ambient": settings.hdri_ambient,
                "skybox": settings.skybox,
                "background_color": tuple(settings.background_color),
                "light_intensity": settings.light_intensity,
                "tone_mapping": settings.tone_mapping,
                "antialiasing": settings.antialiasing,
                "ambient_occlusion": settings.ambient_occlusion,
                "grid": settings.grid,
                "edges": settings.edges,
                "up_direction": tuple(settings.up_direction),
            }
        )
