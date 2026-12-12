"""Translations: one catalog for Python strings and for the strings of the ``.ui`` files.

GtkBuilder looks strings up through the C library, so the domain must be bound with
``locale.bindtextdomain`` as well as with Python's ``gettext``: ``solid_common.i18n`` does both.
"""

from __future__ import annotations

from solid_common import i18n as _common

from ._config import GETTEXT_DOMAIN, LOCALE_DIR


def setup() -> None:
    """Bind the catalog. Call once, before any widget is built."""
    _common.setup(GETTEXT_DOMAIN, LOCALE_DIR)


def _(message: str) -> str:
    """Translate a message of the Solid catalog."""
    return _common.dgettext(message, GETTEXT_DOMAIN)


def pgettext(context: str, message: str) -> str:
    """Translate a message of the Solid catalog that has a context."""
    return _common.dpgettext(context, message, GETTEXT_DOMAIN)


def ngettext(singular: str, plural: str, count: int) -> str:
    """Translate a message that depends on a count."""
    return _common.dngettext(singular, plural, count, GETTEXT_DOMAIN)
