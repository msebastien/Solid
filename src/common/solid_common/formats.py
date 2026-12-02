"""File filters built from the formats that libsolid can load."""

from __future__ import annotations

from collections.abc import Callable, Iterable
from dataclasses import dataclass
from typing import Protocol


class FormatLike(Protocol):
    """The part of ``libsolid.FormatInfo`` that this module reads."""

    @property
    def extensions(self) -> list[str]:
        """Extensions without the leading dot."""

    @property
    def mime_types(self) -> list[str]:
        """MIME types, possibly empty."""


@dataclass(frozen=True)
class FileFilter:
    """What a file dialog needs to offer the supported models.

    Attributes:
        extensions: Lowercase extensions without the dot (``glb``), sorted. Match them without
            regard to case (``Gtk.FileFilter.add_suffix`` does).
        mime_types: Sorted, deduplicated MIME types.
    """

    extensions: tuple[str, ...]
    mime_types: tuple[str, ...]

    @property
    def patterns(self) -> tuple[str, ...]:
        """Glob patterns such as ``*.glb`` (case-sensitive: prefer :attr:`extensions`)."""
        return tuple(f"*.{extension}" for extension in self.extensions)


def build_file_filter(
    formats: Iterable[FormatLike], accept: Callable[[str], bool] | None = None
) -> FileFilter:
    """Merge the formats into one filter.

    Args:
        formats: The result of ``libsolid.Runtime.supported_formats()``.
        accept: Tells whether a lowercase extension (without the dot) is offered. Frontends pass
            ``Runtime.is_navigable_file_name`` so that raster images (textures, HDRIs) are not
            listed as models. A format keeps its MIME types only if one of its extensions is
            accepted.

    Returns:
        The lowercase extensions and the MIME types, without duplicates.
    """
    extensions: set[str] = set()
    mime_types: set[str] = set()
    for item in formats:
        wanted = {extension.lower().lstrip(".") for extension in item.extensions}
        if accept is not None:
            wanted = {extension for extension in wanted if extension and accept(extension)}
            if not wanted:
                continue
        extensions.update(wanted)
        mime_types.update(item.mime_types)
    extensions.discard("")
    mime_types.discard("")
    return FileFilter(
        extensions=tuple(sorted(extensions)),
        mime_types=tuple(sorted(mime_types)),
    )
