# Translations

One gettext catalog, `solid.pot`, is shared by the GTK and Qt frontends. Each language is a
`<lang>.po` file in this directory, listed in `LINGUAS`; the build compiles it to
`<build>/share/locale/<lang>/LC_MESSAGES/solid.mo`.

| File | Role |
| --- | --- |
| `POTFILES.in` | The files with translatable strings, relative to the project root. |
| `solid.pot` | The template, generated: do not edit it by hand. |
| `LINGUAS` | The languages that are compiled and installed, separated by whitespace. |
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

It also depends on the ITS rules that tell xgettext and msgfmt which text of the metainfo is
translatable. They come from the installed packages (`appstream`, the older `appstream-glib`, and
gettext's own fallback), the rules of the first package that matches the file name win, in the
order in which the directory is listed, and the three do not agree on everything: `appstream`
marks `<developer><name>`, `<keywords>` and the description of a release as translatable, the
others do not. Today they give the same result. Text that must never be translated, such as a
name, carries `translate="no"` in the metainfo file, which `appstream` honours and the others
never translate anyway. Adding `<keywords>`, a release description or a screenshot caption to the
metainfo needs a check on the CI image and a machine with the other packages.

## The desktop entry and the metainfo

They are not read from a catalog at run time: at build time, `msgfmt` merges the translations of
every language of `LINGUAS` into them (`Name[fr]=` lines for the desktop entry, `xml:lang="fr"`
elements for the metainfo). The desktop entry is built twice, for the build tree and for the file
that the install completes; the metainfo once. Only the GTK desktop entry is in `POTFILES.in`: the Qt one must have the same `Name`,
`GenericName`, `Comment` and `Keywords` lines (the test `potfiles` checks it). The rule is `solid_translate_file()` in `cmake/SolidTranslations.cmake`, and the work is
done by `cmake/TranslateFile.cmake`. msgfmt reads the `.po` files and `LINGUAS` of this directory
itself, which is why a comment of `LINGUAS` must be a line of its own. Without `msgfmt`, or
without a language, the files are copies of the templates, in English. gettext 1.0 ships a rule for
`*.metainfo.xml` itself, so `appstream` is not needed to build; with a gettext that has none and
without `appstream`, the build fails with "cannot locate ITS rules". A translation that holds
a `@PLACEHOLDER@` that the template does not have as many times is refused: the build fills those
in. A `&` in the translation of a text of the metainfo is refused too, before msgfmt runs: `msgfmt
--xml` deletes it without a word (`R&D` becomes `RD`) or leaves it unescaped, and an entity
(`&amp;`) would show as it is in the desktop entry, which shares most of these messages. Write the
text without it. A message that is only in the windows may have one, and so may a fuzzy entry or
a language that `LINGUAS` does not list: none of them is merged. Only the strings that a `.po` file
translates are merged (not a fuzzy or an empty one). The metainfo template is configured first,
and its copy is named `*.metainfo.xml.in` because msgfmt finds the rules by the name of the file.

A comment block that starts with `TRANSLATORS:`, right above a translatable string in the code, is
copied whole to the template for the translators, up to the string: do not put a note for
developers after it. No other comment of the code is. In a `.ui` file, the attribute
`comments="..."` is always copied, so it is for translators only.

## Add a language

```sh
msginit --no-translator -i translations/solid.pot -l <lang> -o translations/<lang>.po
```

Translate the messages, add `<lang>` on a line of `LINGUAS` (languages are separated by
whitespace; a comment is a line that starts with `#`), then update `STATUS.md` with
`cmake --build build --target solid-translation-status` and commit it with the new language: the
test `translations.status` fails otherwise.

## Update a language

After the template changed:

```sh
msgmerge --update translations/<lang>.po translations/solid.pot
```

Then review the messages marked `fuzzy`, and update `STATUS.md` with
`cmake --build build --target solid-translation-status` (the test `translations.status` fails
when it is out of date). `msgfmt --check --statistics -o /dev/null
translations/<lang>.po` reports what is left to translate.
