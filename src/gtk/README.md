# Solid app: GTK4 & libadwaita GUI/Frontend

The GNOME frontend of Solid. It is written in Python (PyGObject) on top of the `libsolid` Python
binding. Layouts are defined in `.ui` files, never in Python source. The GTK frontend and the Qt
frontend must offer the same features.

## Integration

The frontend embeds libsolid in a `Gtk.GLArea` subclass, which is the reference pattern of the
window test (`tests/window/gtk_window.py` and `gtk_window.ui`):

- Request a desktop OpenGL 3.2 context, with a depth buffer. Do not allow GLES.
- Attach graphics in `realize` (after `make_current()`), render in `render`, and release them in
  `unrealize` (after `make_current()`, because GTK destroys the context right after that handler).
- The `resize` signal gives device pixels: pass them to `Viewer.request_resize()`.
- Schedule the event drain with `GLib.idle_add` from the notifier, which can run on any thread.
- On shutdown, clear the notifier and drop the viewer.

The full recipe, with code, is in [libsolid/README.md](../../libsolid/README.md#gtk-recipe).
The verified facts behind it (EGL on Wayland and X11, locale handling, headless limits, teardown)
are in [Integration notes](../../libsolid/README.md#integration-notes).

Run the GTK window test with `ctest --test-dir build -L window` on a graphical session. The
`window.gtk.*` cells must run, not skip. See [Running the tests](../../libsolid/README.md#running-the-tests).
