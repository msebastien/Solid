# Screenshots

Screenshots of Solid in each frontend (`solid-gtk_*` for GTK4 and libadwaita, `solid-qt_*` for Qt6 and
Kirigami), taken in the Flatpaks.

The AppStream metainfo of each frontend lists some of them, in `src/gtk/data/screenshots.xml` and
`src/qt/data/screenshots.xml`, which software centres show as a preview:

| Frontend | Listed | Not listed |
| --- | --- | --- |
| GTK | `solid-gtk_screenshot2.png` (the model), `3` and `4` (the two tabs of the preferences) | `1` (empty window), `5` (keyboard shortcuts), `6` (About) |
| Qt | `solid-qt_screenshot2.png` (the model), `3` (the preferences) | `1` (empty window), `4` (keyboard shortcuts), `5` (About) |

The metainfo points at these files on `main` (`raw.githubusercontent.com`): renaming or moving one
means updating the fragments, or the next build of the Flatpaks loses its screenshots without an error.

## Credits

The model shown in `solid-gtk_screenshot2.png` to `solid-gtk_screenshot6.png` and in
`solid-qt_screenshot2.png` is **"Desk"** by **dook**, from
[Poly Pizza](https://poly.pizza/m/EtJlOllzbf), under the
[Creative Commons Attribution 3.0](https://creativecommons.org/licenses/by/3.0/) licence (CC BY 3.0).
The model itself is not part of this repository.
