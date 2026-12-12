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

## Update the template

```sh
cmake --build build --target solid-pot
```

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

Then review the messages marked `fuzzy`. `msgfmt --check --statistics -o /dev/null
translations/<lang>.po` reports what is left to translate.
