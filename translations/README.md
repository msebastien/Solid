# Translations

One gettext catalog, `solid.pot`, is shared by the GTK and Qt frontends. Each language is a
`<lang>.po` file in this directory, listed in `LINGUAS`; the build compiles it to
`<build>/share/locale/<lang>/LC_MESSAGES/solid.mo`.

| File | Role |
| --- | --- |
| `POTFILES.in` | The files with translatable strings, relative to the project root. |
| `solid.pot` | The template, generated: do not edit it by hand. |
| `LINGUAS` | The languages that are compiled and installed, one per line. |
| `<lang>.po` | The translation into one language, for example `fr.po`. |
| `STATUS.md` | The completion of each language, generated: see [STATUS.md](STATUS.md). |

## Update the template

```sh
cmake --build build --target solid-pot
```

The template is committed, and the test `pot.uptodate` (`ctest -L i18n`) fails when it no longer
matches the sources: run the command above and commit `solid.pot` with the change to the strings.
A change of line numbers alone does not fail it. The same command updates `STATUS.md`.

xgettext's output depends a little on its version (the flags it detects, the header), so the
comparison is only reliable with the gettext of the CI image (`.github/ci/Dockerfile`: 1.0 in the
snapshot 2026/12/09). When the snapshot moves to another gettext and the test fails without any
change in the strings, regenerate the template with the new version.

A comment that starts with `TRANSLATORS:`, right above a translatable string in the code, is copied
to the template for the translators. No other comment is.

## Add a language

```sh
msginit --no-translator -i translations/solid.pot -l <lang> -o translations/<lang>.po
```

Translate the messages, then add `<lang>` on a line of `LINGUAS`.

## Update a language

After the template changed:

```sh
msgmerge --update translations/<lang>.po translations/solid.pot
```

Then review the messages marked `fuzzy`, and update `STATUS.md` with
`cmake --build build --target solid-translation-status` (the test `translations.status` fails
when it is out of date). `msgfmt --check --statistics -o /dev/null
translations/<lang>.po` reports what is left to translate.
