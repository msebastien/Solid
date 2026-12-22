"""The preferences dialog: edits a ``ViewerSettings`` and applies every change at once.

The layout is in ``data/ui/preferences.ui``. Each control reports to :meth:`on_changed`, which
rebuilds the settings from all the controls, so there is no per-control wiring to keep in sync.
"""

from __future__ import annotations

import math
from pathlib import Path
from typing import Any, Protocol

import gi

gi.require_version("Gtk", "4.0")
gi.require_version("Gdk", "4.0")
gi.require_version("Adw", "1")

from gi.repository import Adw, Gdk, Gio, GLib, Gtk  # noqa: E402
from pydantic import ValidationError  # noqa: E402

import libsolid  # noqa: E402
from solid_common import host_path  # noqa: E402

from ._config import RESOURCE_PREFIX  # noqa: E402
from .i18n import _, pgettext  # noqa: E402

__all__ = ["PreferencesHost", "SolidPreferencesDialog"]

UP_AXES: tuple[tuple[float, float, float], ...] = (
    (0.0, 1.0, 0.0),
    (0.0, 0.0, 1.0),
    (0.0, -1.0, 0.0),
    (0.0, 0.0, -1.0),
    (1.0, 0.0, 0.0),
    (-1.0, 0.0, 0.0),
)
"""Up directions offered, in the order of the rows of the combo."""

SKYBOXES = (libsolid.Skybox.DISABLED, libsolid.Skybox.ENABLED, libsolid.Skybox.BLURRED)
ANTIALIASING = (
    libsolid.Antialiasing.NONE,
    libsolid.Antialiasing.FXAA,
    libsolid.Antialiasing.SSAA,
    libsolid.Antialiasing.TAA,
)
HDRI_SUFFIXES = ("hdr", "exr", "png", "jpg", "jpeg")


class PreferencesHost(Protocol):
    """What the dialog needs from the application."""

    @property
    def settings(self) -> libsolid.ViewerSettings:
        """The current preferences."""

    @property
    def default_settings(self) -> libsolid.ViewerSettings:
        """The preferences that "Restore Defaults" goes back to."""

    def update_settings(self, settings: libsolid.ViewerSettings) -> None:
        """Adopt new preferences."""


def _index_of[T](items: tuple[T, ...], value: T) -> int:
    """Return the position of ``value`` in ``items``, or GTK's invalid position."""
    try:
        return items.index(value)
    except ValueError:
        return int(Gtk.INVALID_LIST_POSITION)


@Gtk.Template(resource_path=f"{RESOURCE_PREFIX}/ui/preferences.ui")
class SolidPreferencesDialog(Adw.PreferencesDialog):  # type: ignore[misc]
    """Edits the render preferences of the application."""

    __gtype_name__ = "SolidPreferencesDialog"

    background_color = Gtk.Template.Child()
    skybox = Gtk.Template.Child()
    hdri_row = Gtk.Template.Child()
    hdri_ambient = Gtk.Template.Child()
    light_intensity = Gtk.Template.Child()
    tone_mapping = Gtk.Template.Child()
    antialiasing = Gtk.Template.Child()
    ambient_occlusion = Gtk.Template.Child()
    up_direction = Gtk.Template.Child()

    def __init__(self, host: PreferencesHost) -> None:
        """Create the dialog showing the current preferences.

        Args:
            host: Where the preferences live.
        """
        super().__init__()
        self._host = host
        self._loading = False
        self._hdri: Path | None = None
        self._cancellable = Gio.Cancellable()
        self.connect("closed", lambda *_args: self._cancellable.cancel())
        self._up: tuple[float, float, float] = (0.0, 1.0, 0.0)
        self._load(host.settings)

    def _load(self, settings: libsolid.ViewerSettings) -> None:
        """Show ``settings`` without reporting the changes back."""
        self._loading = True
        try:
            red, green, blue = settings.background_color
            self.background_color.set_rgba(Gdk.RGBA(red=red, green=green, blue=blue, alpha=1.0))
            self.skybox.set_selected(_index_of(SKYBOXES, settings.skybox))
            self.hdri_ambient.set_active(settings.hdri_ambient)
            self.light_intensity.set_value(settings.light_intensity)
            self.tone_mapping.set_active(settings.tone_mapping)
            self.antialiasing.set_selected(_index_of(ANTIALIASING, settings.antialiasing))
            self.ambient_occlusion.set_active(settings.ambient_occlusion)
            self._up = settings.up_direction
            self.up_direction.set_selected(_index_of(UP_AXES, self._normalized(self._up)))
            self._show_hdri(settings.hdri_file)
        finally:
            self._loading = False

    @staticmethod
    def _normalized(vector: tuple[float, float, float]) -> tuple[float, float, float]:
        """Scale a vector to unit length so that (0, 2, 0) matches the +Y row."""
        length = math.hypot(*vector)
        if length == 0.0:
            return vector
        return (vector[0] / length, vector[1] / length, vector[2] / length)

    def _show_hdri(self, path: Path | None) -> None:
        self._hdri = path
        self.hdri_row.set_subtitle(pgettext("HDRI image", "None") if path is None else path.name)
        self.hdri_row.set_tooltip_text(None if path is None else str(path))

    @staticmethod
    def _pick[T](row: Any, items: tuple[T, ...], fallback: T) -> T:
        """Return the item chosen in a combo row, or ``fallback`` if nothing valid is chosen."""
        selected = int(row.get_selected())
        return items[selected] if selected < len(items) else fallback

    def _intensity(self, current: libsolid.ViewerSettings) -> float:
        """Return the light intensity, keeping a stored value that the spin row had to clamp."""
        upper = self.light_intensity.get_adjustment().get_upper()
        value = float(self.light_intensity.get_value())
        if math.isclose(value, min(current.light_intensity, upper), abs_tol=1e-6):
            return current.light_intensity
        return value

    def _collect(self) -> libsolid.ViewerSettings | None:
        """Build the settings from the controls, or ``None`` if they do not validate."""
        rgba = self.background_color.get_rgba()
        current = self._host.settings
        # Gdk.RGBA holds float32: keep the stored color when the control still shows it, so that
        # opening the dialog never rewrites it with a rounded copy.
        shown = Gdk.RGBA(*current.background_color, 1.0)
        color = (
            current.background_color
            if rgba.equal(shown)
            else tuple(min(max(c, 0.0), 1.0) for c in (rgba.red, rgba.green, rgba.blue))
        )
        try:
            return libsolid.ViewerSettings.model_validate(
                {
                    "hdri_file": self._hdri,
                    "hdri_ambient": self.hdri_ambient.get_active(),
                    "skybox": self._pick(self.skybox, SKYBOXES, current.skybox),
                    "background_color": color,
                    "light_intensity": self._intensity(current),
                    "tone_mapping": self.tone_mapping.get_active(),
                    "antialiasing": self._pick(
                        self.antialiasing, ANTIALIASING, current.antialiasing
                    ),
                    "ambient_occlusion": self.ambient_occlusion.get_active(),
                    "grid": current.grid,
                    "edges": current.edges,
                    "up_direction": self._up,
                }
            )
        except ValidationError:
            return None

    # -- signal handlers (named in preferences.ui) --------------------------------------------

    @Gtk.Template.Callback()
    def on_changed(self, *_args: Any) -> None:
        """Apply the controls as new preferences."""
        if self._loading:
            return
        settings = self._collect()
        if settings is not None:
            self._host.update_settings(settings)

    @Gtk.Template.Callback()
    def on_up_selected(self, *_args: Any) -> None:
        """Remember the axis the user chose, then apply."""
        if self._loading:
            return
        selected = int(self.up_direction.get_selected())
        if selected < len(UP_AXES):
            self._up = UP_AXES[selected]
        self.on_changed()

    @Gtk.Template.Callback()
    def on_hdri_clear(self, *_args: Any) -> None:
        """Remove the HDRI image."""
        self._show_hdri(None)
        self.on_changed()

    @Gtk.Template.Callback()
    def on_hdri_choose(self, *_args: Any) -> None:
        """Let the user pick an HDRI image."""
        dialog = Gtk.FileDialog()
        dialog.set_title(_("Choose an HDRI Image"))
        images = Gtk.FileFilter()
        images.set_name(_("HDRI Images"))
        for suffix in HDRI_SUFFIXES:
            images.add_suffix(suffix)
        filters = Gio.ListStore.new(Gtk.FileFilter)
        filters.append(images)
        dialog.set_filters(filters)
        root = self.get_root()
        dialog.open(
            root if isinstance(root, Gtk.Window) else None, self._cancellable, self._on_hdri_chosen
        )

    def _on_hdri_chosen(self, dialog: Gtk.FileDialog, result: Gio.AsyncResult) -> None:
        try:
            file = dialog.open_finish(result)
        except GLib.Error:
            return  # dismissed, or cancelled because the dialog is gone
        path = file.get_path()
        if path is not None:
            self._show_hdri(host_path(Path(path)))
            self.on_changed()

    @Gtk.Template.Callback()
    def on_restore_defaults(self, *_args: Any) -> None:
        """Go back to the default preferences, keeping the view toggles of the menu."""
        current = self._host.settings
        defaults = self._host.default_settings.model_copy(
            update={"grid": current.grid, "edges": current.edges}
        )
        self._load(defaults)
        self._host.update_settings(defaults)
