"""Translations of the Python strings: gettext, one catalog for both frontends.

The catalog is ``translations/solid.pot``, compiled to ``<locale dir>/<language>/LC_MESSAGES/
solid.mo``. The GTK frontend also reads it through GtkBuilder (the C library), which is why
:func:`setup` binds the domain in the C library as well as in Python. The Qt frontend reads the
same file from QML through KI18n.
"""

from __future__ import annotations

import gettext
import locale

__all__ = ["DOMAIN", "dgettext", "dngettext", "dpgettext", "setup"]

DOMAIN = "solid"
"""Name of the message catalog."""


def setup(domain: str = DOMAIN, locale_dir: str | None = None) -> None:
    """Bind the catalog. Call once, before any widget is built.

    Args:
        domain: Name of the catalog.
        locale_dir: Directory holding ``<language>/LC_MESSAGES/<domain>.mo``, or ``None`` for the
            system default.
    """
    try:
        locale.setlocale(locale.LC_ALL, "")
    except locale.Error:
        pass  # an unsupported locale only means untranslated text
    if locale_dir is not None:
        locale.bindtextdomain(domain, locale_dir)
        gettext.bindtextdomain(domain, locale_dir)
    locale.textdomain(domain)
    gettext.textdomain(domain)
    if hasattr(locale, "bind_textdomain_codeset"):
        locale.bind_textdomain_codeset(domain, "UTF-8")


def dgettext(message: str, domain: str = DOMAIN) -> str:
    """Translate a message of the catalog ``domain``."""
    return gettext.dgettext(domain, message)


def dpgettext(context: str, message: str, domain: str = DOMAIN) -> str:
    """Translate a message of the catalog ``domain`` that needs a context.

    The same word can need different translations (a gender, a plural) in different places: the
    context, a short description of where the message is shown, tells them apart.
    """
    return gettext.dpgettext(domain, context, message)


def dngettext(singular: str, plural: str, count: int, domain: str = DOMAIN) -> str:
    """Translate a message that depends on a count."""
    return gettext.dngettext(domain, singular, plural, count)
