"""Translations: one catalog for Python strings and for the strings of the ``.ui`` files.

GtkBuilder looks strings up through the C library, so the domain must be bound with
``locale.bindtextdomain`` as well as with Python's ``gettext``.
"""

from __future__ import annotations

import gettext
import locale

from ._config import GETTEXT_DOMAIN, LOCALE_DIR


def setup() -> None:
    """Bind the catalog. Call once, before any widget is built."""
    try:
        locale.setlocale(locale.LC_ALL, "")
    except locale.Error:
        pass  # an unsupported locale only means untranslated text
    if LOCALE_DIR is not None:
        locale.bindtextdomain(GETTEXT_DOMAIN, LOCALE_DIR)
        gettext.bindtextdomain(GETTEXT_DOMAIN, LOCALE_DIR)
    locale.textdomain(GETTEXT_DOMAIN)
    gettext.textdomain(GETTEXT_DOMAIN)
    if hasattr(locale, "bind_textdomain_codeset"):
        locale.bind_textdomain_codeset(GETTEXT_DOMAIN, "UTF-8")


def _(message: str) -> str:
    """Translate a message of the Solid catalog."""
    return gettext.dgettext(GETTEXT_DOMAIN, message)


def ngettext(singular: str, plural: str, count: int) -> str:
    """Translate a message that depends on a count."""
    return gettext.dngettext(GETTEXT_DOMAIN, singular, plural, count)
