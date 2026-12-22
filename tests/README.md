# Tests

What each test checks, and what it does not prove. The commands, the labels and the environment
are in [libsolid/README.md](../libsolid/README.md#running-the-tests).

| Label | Where | Display | What a pass means |
| --- | --- | --- | --- |
| `unit` | `tests/cpp/` (40 tests) | none | The engine logic is right on headless engines: camera math, model information, errors, the navigator, option handling, the locale guard, the runtime tables. |
| `viewer` | `tests/cpp/viewer_test.cpp` (37 tests) | none | The thread-safe `Viewer` facade queues, coalesces, reports and locks correctly. This is the suite run under ThreadSanitizer. |
| `gpu` | `tests/cpp/gpu_*.cpp`, `viewer_gpu_test.cpp`, `frame_ring_test.cpp`, `shared_gl_context_test.cpp` (113 tests) | EGL | What is drawn is right: pixels of snapshots, camera behaviour, lights, restore, threads. **Skipped when offscreen EGL is unavailable, and a skip is not a pass.** |
| `qt` | `tests/qt/` (47 tests, plus 4 static checks) | offscreen Qt | The QML plugin converts values, behaves as a QML item without any OpenGL, and talks to the FileChooser portal correctly (a mock portal on a private `dbus-daemon`). |
| `python` | `tests/python/` | none | The Python binding, the toolkit-free frontend code and the shared `solid_common` package. |
| `gtk` | `tests/gtk/` (4 checks) | none | The GTK data files are valid and complete. |
| `i18n` | `tests/i18n/` (2 checks) | none | The committed translation template and the status of the languages follow the sources. |
| `window` | `tests/window/` (15 cells with the Qt frontend, 23 with GTK) | graphical session | The real toolkits and the real applications work end to end. |
| `install` | `tests/install/` (up to 13 tests, fewer in a sanitizer build) | none | `cmake --install` puts the expected files, and no others, in the right places. |

Test models are in `tests/data/`: `cube.obj` (6 cells), `asym.obj` (two triangles, one large and
one tiny, so that a flipped or mirrored picture is detected), and the broken files `broken.obj`,
`broken.glb` and `truncated.ply`.

## C++ unit tests (`unit`)

### `camera_math_test.cpp`: the pure camera arithmetic

- `BasisFollowsTheUpDirection`: the front and right vectors for +Y and +Z up, and the fallback
  for a null up vector.
- `PoseRoundTrips`: for five up directions, many azimuths and elevations, a pose turned into a
  camera frame and back gives the same focal point, distance and angles, and the frame has no roll.
- `HundredOrbitStepsDoNotDriftInRoll`: a hundred orbit steps, feeding each result back as the next
  pose, never accumulate roll or change the distance.
- `ElevationIsClamped`: the elevation stops at plus or minus 89 degrees, also for a placement exactly
  on the pole, whose azimuth is kept.
- `AzimuthWrapsAndDollyIsExponential`: angle wrapping, and zoom steps that multiply (a step in and
  a step out cancel).

### `engine_open_test.cpp`: opening models on a headless engine

- `ReportsModelInformation`: path, number of files, points and cells of `asym.obj`; the same
  information through `modelInfo()` and the scene model.
- `ReplacesAndReloadsModels`: opening a second model replaces the first; opening the same file again
  gives the same information.
- `ReportsEveryErrorKindWithoutAPreviousModel`: each failure (not found, unsupported format,
  unsupported content, reader failure) has its own `LoadErrorKind` and a non-empty message, and
  leaves no model.
- `AFailedOpenKeepsThePreviousModel`: f3d clears its scene on a failed load; libsolid reloads the
  previous model and keeps its lights.
- `ReportsModelClearedWhenThePreviousModelVanished`: if the old file disappeared too, the error is
  `ModelCleared` and the engine is empty but still usable.
- `RestoreReplacesTheWholeState`: restoring a scene model replaces model, options and lights, and
  restoring an empty one goes back to the presets.
- `RestoreKeepsSettingsWhenTheFileVanished`: the settings and lights are restored even when the model
  file is gone, and `NotFound` is returned.

### `model_navigator_test.cpp`: browsing the files of a folder

- `NaturalSort.IsNumericAwareAndCaseInsensitive`: `model2` sorts before `model10`, case is ignored,
  and the order is strict and total.
- `SortsFiltersAndWrapsAround`: only model files are listed, `next` and `previous` wrap around.
- `HandlesCompoundExtensionsAndPinsTheOpenedFile`: `brain.nii.gz` is a model; a file the filter would
  reject stays in the list when it is the one that was opened.
- `DeletedCurrentFileGivesWayToItsNeighbor`: after the current file is deleted, `next` goes to the
  successor without skipping it, and at the end it takes the previous file.
- `EmptyOrMissingDirectory`: nothing to navigate, no exception, and a requested file stays current
  even if it does not exist.
- `AMissingRequestedFileStaysCurrentAndKeepsItsNeighbors`: a missing file is current but not
  listed, and its neighbors are not skipped.
- `ADirectoryThatCannotBeListedStillHoldsTheCurrentFile`: a folder that is traversable but not
  readable still lets its file be opened; the incomplete listing is reported once.
- `IndexOfMatchesTheWholePath`: the same file name in another folder is not the same file.
- `ScanErrorsAreTakenOnce`: a failed scan is reported once, then cleared.
- `NavigatingReusesTheListingOfAnUnchangedDirectory`: `next` and `previous` do not list the folder
  again when its modification time did not change, and a changed folder or `refresh()` does.
- `DefaultFilterSkipsTextures`: in a folder with `model.OBJ`, `other.glb`, `texture.png` and `environment.hdr`, only the two models are listed (the extension match ignores case).

### `render_settings_test.cpp`: the options of the renderer

- `SolidPresetsAreNotOverrides`: libsolid's defaults (tone mapping, FXAA, no grid) are not recorded
  as user overrides in the scene model.
- `TypedValuesRoundTrip`: each typed getter and setter (HDRI file with non-ASCII name, skybox,
  colors, intensity, anti-aliasing and so on) gives back what was set.
- `GenericBridgeAndUnsetOptionals`: the by-name option API; an optional option can be unset, and
  that removes it from the scene model.
- `AnEmptyListCanBeSetOnAnIntegerListOption`: an empty list (all that Python and QML can send) is
  accepted for integer list options, and only the empty list.
- `RejectsInvalidValuesWithoutChangingThem`: wrong type, unparsable text or out-of-range values raise
  `OptionError` and leave the option unchanged.
- `UnknownNamesSuggestTheClosestOption`: a misspelled option name gives an error that names the
  closest real option.
- `DescribesDomains`: the type, range, optionality and enumeration of an option.
- `EveryValueSurvivesAGenericRoundTrip`: over 50 options, each one read then set again gives the
  same value.
- `LightsHaveStableIdentifiers`: light identifiers are never reused, and updating or removing an
  unknown one is an error.
- `HeadlessEngineHasNoWindowOperations`: camera, render, resize and snapshot raise on a headless
  engine, but options that only set a flag still work.
- `EngineFactory.ExternalEngineNeedsACurrentContext`: creating an engine for a toolkit context
  fails with `ContextError` when none is current.

### `locale_test.cpp`: comma-decimal locales

- `RawF3dParsingFailsSoTheGuardIsNeeded`: with a comma-decimal locale, f3d alone cannot parse
  `"1.5"`. This proves the problem exists.
- `LibsolidParsesAndFormatsIndependentlyOfTheLocale`: libsolid still reads and writes numbers
  with a point, loads a model, and leaves the application's locale unchanged afterwards.

### `runtime_test.cpp`: process-wide f3d state

- `InitializationIsIdempotent`: a second call is harmless, and a bad plugin directory does not fail.
- `ListsFormats`: the supported formats are listed once and cached; `glb` is among them.
- `MatchesFileNamesBySuffix`: suffix rules (case, compound names, `.obj` alone, `model.obj.bak`)
  and which names are navigable (images are supported but not navigable).
- `ReportsLibraryVersions`: libsolid, f3d (4.x) and VTK versions and the native plugin.

## C++ viewer tests (`viewer`)

All use headless engines and the `Viewer` facade that a GUI thread drives.

- `RequestsAreKeptWhileDetached`: requests made before any engine is attached are kept and applied
  at attach.
- `OpenAndNavigationRequestsAreCoalesced`: ten clicks on "next" move the navigator ten times, tell the
  GUI ten times, but load the model once.
- `NavigationWithoutAnotherFileDoesNothing`: no event, no redraw when there is only one file.
- `FailuresBecomeEvents`: a file that cannot be read becomes a `LoadFailed` event; the previous
  model stays.
- `AMissingRequestedFileDoesNotBecomeItsNeighbor`: asking for a missing file fails with `NotFound`
  and the GUI is told which file is really shown.
- `AFailedOpenInAnotherDirectoryKeepsTheStateOfTheLoadedModel`: a failed open elsewhere does not
  change the folder state of the model that is shown.
- `AFailedFirstOpenPublishesNoCurrentFile`: nothing is current if nothing ever loaded.
- `ABrokenFileInTheMiddleDoesNotStopTheBrowsing`: after a broken file, "next" still reaches the file
  after it.
- `AFileInAnUnlistableDirectoryIsLoadedAndNavigable`: the model loads, and the incomplete listing
  is reported.
- `TheDefaultFilterIsPrimedBeforeAnyLockIsTaken`: f3d is initialized before a viewer lock is held
  (a lock-order rule).
- `SceneSurvivesReleasingTheGraphics`: releasing the graphics keeps the model, options and lights,
  also if released twice before a frame.
- `ReportsAModelThatVanishedWhileDetached`: a file deleted while no graphics were attached is
  reported at the next attach, and the options are kept.
- `NotifierIsCalledWithoutAnyLockHeld`: the GUI notifier can call back into the viewer without
  deadlocking.
- `ARenderThreadThatCannotStartChangesNothing`: with a simulated failure to start the thread, the
  attach raises and the viewer is as before. A real shortage of threads is not provoked.
- `RejectsMisuse`: attaching a null engine, attaching graphics without a context, or twice, raises.
- `GuiAndGraphicsThreadsRunConcurrently`: a GUI thread and a graphics thread run at the same time and
  really interleave; this test exists to give ThreadSanitizer something to find.
- `ViewersOnSeveralThreads.EachGraphicsThreadLoadsAndReleasesItsOwnScene`: several viewers on several
  threads do not mix their scenes (it exercises the process-wide f3d lock under TSan; it does not fail
  without the lock because headless engines have no ImGui).

### Loading state: `LoadStarted` and `isLoading()`

- `LoadStartedIsNotifiedBeforeTheLoadAndAfterTheEarlierEvents`: the thread is held in the
  notification of `LoadStarted`; the earlier events are out and the model is not loaded yet.
- `LoadStartedArrivesWhileTheLoadIsStillRunning`: with a large model, the event can be drained
  before the load ends (it relies on that load taking much longer than the drain).
- `IsLoadingStaysTrueUntilTheOutcomeOfTheLastPendingOpen` and
  `IsLoadingNeverFlickersWhileTheThreadWorksThroughABatch`: no gap between consecutive loads. The
  second one polls, so it shows the absence of a gap only as far as the polling sees it.
- `IsLoadingIsFalseAfterAFailedLoad`, `IsLoadingFollowsTheReleaseAndTheRequestsMadeWhileDetached`,
  `ARestoreIsLoadingFromTheAttach`, `AReAttachDuringALoadStaysLoadingAndTheEndIsNotified` and
  `IsLoadingIsFalseWhenTheGraphicsCannotLoad`: the value across failures, release, re-attach and
  graphics failures. `JoiningTheRenderThreadsWaitsForTheLoadAndIsFinal` covers the shut down.
- `ARestoredModelHasItsFrameBeforeTheNextLoadIsAnnounced` (`viewer_gpu_test.cpp`, EGL and GLX): when
  a restore and a queued open run together, the restored model's frame is ready with its event.

## C++ GPU tests (`gpu`)

Offscreen EGL; pixel counts use a small tolerance.

- **Snapshots:** `IsTopDownRgba` (size, black corner, the large triangle on top and the tiny one at
  the bottom), `HasTheRequestedChannelOrderAndTransparency` (red stays red, transparent snapshots
  have alpha 0), `IsSavedAsPng` (PNG signature, and an unwritable path raises), `RenderAndResize`.
- **Camera:** `HundredOrbitStepsLeaveNoHiddenState` (the picture after 100 orbit steps equals the
  picture of a camera placed on that pose, so no roll accumulated), `DragDirectionsAndStandardViews`,
  `PanFollowsTheCursorInPerspective` and `...InOrthographic`, `ZoomsInPerspective` and
  `...InOrthographic` (two wheel steps in make the object's area grow by the expected factor, the
  distance or half-height changes by exactly the dolly factor, a dolly drag upwards zooms in, and a
  pinch keeps the point under its center in place), `ProjectionAndEdgesCanBeUnset` (the projection
  changes the picture and can be unset).
- **Opening:** `AFailedOpenKeepsThePreviousPictureAndCamera` (for each broken file, the picture and
  the camera are unchanged), `ANewModelIsFramedFromTheFront`.
- **Lights and settings:** `TheGlobalLightIntensityAppliesToThem` (intensity 0 switches libsolid's
  lights off, as in f3d), `HdriSkyboxCanBeSetAndUnset` (a generated greenish sky shows, and unsetting
  it brings the black background back).
- **Restore:** `ReproducesTheSnapshotAfterTeardownWithLights` (a convoluted history, then a restore on
  a new engine, gives the same picture), `KeepsTheCameraOfAVanishedModel`, `RestoresAnOrthographicCamera`.
- **Facade and context:** `TheFrontendFacadeDrawsAndSurvivesReattaching` (a viewer draws, coalesces
  camera updates, and survives release and re-attach); `GpuExternal.DrawsIntoTheToolkitFramebufferAcrossReattaching`
  (the way the frontends use it: drawing into a framebuffer of a context owned by a fake toolkit, over
  several attach cycles) and `GpuExternal.EngineWithoutItsContextIsLeakedInsteadOfDestroyed` (destroying
  an engine without its context leaks it and says so, rather than crashing).
- **Threads:** `EnginesOnDifferentThreadsCreateRenderAndDestroyConcurrently` and
  `ViewersOnDifferentThreadsRenderFramesConcurrently`: engines and viewers on several threads
  create, render and destroy at the same time. Without the process-wide f3d lock these abort in
  ImGui (10 out of 10 runs).

`viewer_gpu_test.cpp`, `AScratchFramebufferThatCannotBeMadeIsAnOperationFailure`: a size beyond
`GL_MAX_RENDERBUFFER_SIZE` at attach is an `OperationFailed`, not a graphics failure, and the model
is still restored.

## Qt plugin tests (`qt`)

`tests/qt/` uses the offscreen Qt platform and no OpenGL, so the rendering is not covered here (the
window tests do that).

- `conversions_test.cpp`: `OptionConversion` (QML values become option values: `null` and invalid
  unset the option, bool is tested before int, integers that fit are ints, floats never become ints,
  strings and URLs, lists are integer lists only if every element is an integer, unsupported types
  are errors, JavaScript values arrive converted), `LightConversion` (defaults for missing keys, all
  keys, invalid maps), `PathConversion` (file URLs and plain paths), `ModelInfoConversion`.
- `file_chooser_portal_test.cpp`: `PortalWire` (the filters marshal as `a(sa(us))` and `(sa(us))`;
  QML objects without a name or a pattern are dropped; the request path of a unique name; the `x11:`
  and `wayland:` parent identifiers; the `current_folder` bytes end with a NUL; the response codes)
  and `PortalExchange`, which runs `FileChooserPortal` against a mock of
  `org.freedesktop.portal.Desktop` on a private `dbus-daemon` (the user's session bus is never
  touched; the test needs the `dbus` package): an accepted file with its parent, title, modality
  and folder; the default filter is exactly the first one (Nautilus compares whole values, and
  xdg-desktop-portal-gtk compares names); a dismissed dialog (no file reported even if the answer lists one); no portal service
  (`unavailable`); the portal vanishing while its dialog is open (`unavailable`, the window is not
  left blocked); an older portal that replies with another request path; a second `open()` while
  one is on screen is ignored; `cancel()` closes the request in flight and a late answer is ignored.
- `view_test.cpp`: the QML type and its enums and invokables exist; the initial state; `modelLoaded`
  reaches the GUI thread as signals and properties; `open()` returns whether the request was queued;
  a graphics failure is one typed event, delivered once, with no `operationFailed`, and a handler may
  delete the item; load failures carry their kind; invalid arguments are reported, not thrown;
  engine-side errors come back as `operationFailed`; options and lights are queued; gestures,
  navigation and views never throw without graphics; destroying the item with queued notifications
  is safe; an exception inside the viewer never leaves an invokable; `SolidGraphics` selects desktop
  OpenGL before a window exists. The `loading` property is true as soon as a request returns, does
  not flicker, is false in the handlers of the outcome and once the item gave up on the graphics,
  and `loadStarted` arrives before the load runs. No test covers the order in which the item drains
  the events and reads `loading`.

## Python tests (`python`)

Run in the project `.venv`, which has no PyGObject and no PySide6, so they test only code that
imports no toolkit.

No test runs the system interpreter, which is the one a build uses by default: these tests, and the
window tests, are registered only when `Python_EXECUTABLE` is the interpreter of a virtual
environment (`-DPython_EXECUTABLE="$PWD/.venv/bin/python"`). CMake warns otherwise.

Tests that need the system toolkits (PyGObject, PySide6) cannot use the `.venv`, and do not use the
system interpreter either: they run in `<build>/test-venv`, created at configure time
(`cmake/SolidTestVenv.cmake`, with `SOLID_BUILD_TESTS` and `SOLID_BUILD_PYTHON`) by
`${SOLID_INSTALL_PYTHON} -m venv --system-site-packages --without-pip`, with a fake home inside the
build tree. Nothing is downloaded or installed; the packages of the system are visible and the user
ones are not (`PYTHONNOUSERSITE=1`). It is created again, with `--clear`, when the interpreter it
was made from is no longer `SOLID_INSTALL_PYTHON`. pytest itself stays in the `.venv`.
`tests/install` receives its interpreter as `SOLID_TEST_VENV_PYTHON` in its generated configuration.

- `test_import.py`: the public names, the exception hierarchy, a failed import with the static TLS
  error is explained (it mentions the `GLIBC_TUNABLES` fix), other import errors are left alone,
  `LoadError` survives pickling, and a real import without the tunable gives the helpful message.
- `test_runtime.py`, `test_navigator.py`, `test_filenames.py`: the runtime and navigator through
  Python, and non-UTF-8 file names everywhere (opening, errors, events, option strings, an
  unlistable folder).
- `test_settings.py` (render options through Python): types map to the right alternatives, optional
  options unset to `None`, vectors are lists, invalid values raise `OptionError` without changing
  state, unknown names suggest the closest, domains are described, every option survives a round trip.
- `test_viewer_settings.py` (the Pydantic model): defaults equal a fresh engine, apply and read back,
  JSON round trip with readable names, unknown keys and invalid values are rejected, assignment is
  validated, and `to_options()` has every option with plain types and gives the same engine state as
  `apply()` on headless and offscreen engines.
- `test_engine.py`, `test_viewer.py`: the same behaviours as the C++ tests through the binding, plus
  what is specific to Python: every C++ exception is a `libsolid.Error`, snapshots are NumPy arrays
  that own their memory, the GIL is released during a snapshot, notifiers may be called from a Python
  thread or one Python did not create, and exceptions in a notifier are reported and swallowed.
  `test_viewer.py` also covers the render thread: release and close return without waiting (also
  while its notifier runs), `GraphicsFailed` stays, `LoadStarted` and `is_loading` (queued while
  detached, no gap between two loads, restore on a new attach, false after a release or a failure of
  the graphics), joining the render threads is final, and the
  interpreter exits cleanly with a load in flight (the last two in subprocesses).
- `test_lifetime.py`: closing, garbage collection and interpreter shutdown: proxies fail cleanly after
  `close()`, a viewer is collected even with a self-referencing notifier, a notifier firing while the
  interpreter exits does not hang, and closing races with attaching.
- `test_stubs.py`: the committed `_core.pyi` equals a freshly generated one, and `py.typed` is shipped.
  It does not check that the stub is right, only that it is current.
- `test_solid_common.py`: XDG directories, settings and state files (defaults, corrupt, invalid,
  unknown keys, a failed save leaves the old file), the file filter (merging, MIME types, no images),
  the load error messages (naming the file, going through the translator), and `host_path`, the real
  path of a file that the document portal of a Flatpak hands over (fake `getxattr`, `access` and
  `stat`: only portal paths are looked at, and every unusable attribute leaves the path unchanged).
- `test_app_state.py`: the delayed saving of `AppState` with a fake scheduler: written once after the
  delay, flushed at shutdown, a failed save is reported and retried, the last folder, window size
  rules (kept while maximized, ignored in fullscreen or when absurd), the Qt error kinds follow the
  plugin order, and translation falls back to the message.
- `test_gestures.py` (GTK only): the input arithmetic of the GTK frontend: device ratio, drag kind
  (buttons beat modifiers), scroll steps, pinch and twist increments.
- `test_gtk_opengl.py` (GTK only): the `GDK_DISABLE` value that disables OpenGL ES, the refusal once
  `Gtk` is imported, and that the entry point sets it first.
- `test_qt_input.py` and `test_qt_options.py` (Qt only): the Qt frontend's input arithmetic
  (same drag rules as GTK, Shift over Ctrl), the shortcut table (no key declared twice), the
  preference edits, the options adapter, the file filter and command-line path rules (symlinks are not
  followed, `file:` URIs, the document-portal path of a file is replaced by its real path), the
  single-instance message (encoding, validation of about twenty malformed
  messages, the server name, the confirmation step) and the About texts.

## Static checks

- GTK (`gtk.*`): `desktop_file` and `metainfo` are validated by `desktop-file-validate` and
  `appstreamcli`; `resources` checks that the compiled bundle holds every `.ui` file and the icon;
  `potfiles` checks that every listed file exists and that every source with translatable strings is
  listed, and that the translated keys of the Qt desktop entry equal those of the GTK one (the only
  one listed).
- Qt (`qt.*`): the same `desktop_file`, `metainfo` and `potfiles`, and `qmllint` over the QML files
  (syntax and type errors; the check fails on a broken file).
- Translations (`pot.uptodate`, label `i18n`, registered when a frontend is configured, as the
  commands that fix them belong to the frontends' build): `translations/solid.pot` is committed, so
  it must follow the sources. The test regenerates it into the build tree with the code of `cmake
  --build <build> --target solid-pot` and compares the two. It compares what a translator sees
  (messages, contexts, plural forms, flags, comments for translators), not the source line numbers
  or the order: moving a string does not fail it, adding, removing or rewording one does. The
  failure shows the difference and the command that fixes it. It does not check the `.po` files: a
  language that lags behind the template is normal. The output of xgettext depends a little on its
  version: the committed template is the one of the gettext of the CI image, and a bump of
  `ARCH_SNAPSHOT` that changes it needs a new template.
- Translations (`translations.status`, label `i18n`, registered like `pot.uptodate`):
  `translations/STATUS.md` lists the completion of every `translations/<lang>.po`. The test
  regenerates it into the build tree (`cmake --build <build> --target solid-translation-status`
  updates the committed file; `solid-pot` does it too) and compares the two. A language that lags
  behind is not a failure, a file that does not say so is. Each `.po` is merged with `solid.pot`
  first, so a message that the template has and the `.po` lacks counts as untranslated, and a fuzzy
  translation is not complete.

## Install tests (`install`)

`cmake -P` scripts that run `cmake --install` on the build tree (build it first) into directories
below it. `DESTDIR` is unset, and `HOME`, the XDG directories and the directory of the install
manifests (`SOLID_INSTALL_MANIFEST_DIR`) are faked there, so nothing is written outside the build
tree. CMake's own `install_manifest*.txt` in the build tree are overwritten. The tests are not
registered when a `CMAKE_INSTALL_*DIR` is absolute.

```sh
ctest --test-dir build -L install --no-tests=error --output-on-failure
```

- `install.scope`: where each kind of user, prefix, `DESTDIR` and `HOME` leads, and which
  directories are refused, with a fake `id` and without installing anything.
- `install.python_check`: which trees and which interpreters of an install are refused, where the
  Python package goes and which interpreter builds by default, with shell scripts as interpreters
  and without installing anything. Also the toolkit probes (`cmake/SolidPythonProbe.cmake`): the
  reason given for a missing GTK or Qt module, the order of the candidates of the build tree, and
  that `SOLID_INSTALL_PYTHON` is probed in isolation (`-I -B`, no `QML_IMPORT_PATH` or
  `GI_TYPELIB_PATH`) and is refused, naming the toolkit, by the script that `cmake --install` runs
  first.
- `install.venv_refused`: this tree, built with a virtual environment, is refused before anything
  is copied. Registered only for such a tree.
- `install.reserved`: `--prefix` `/`, `/usr`, `//usr` and `/usr/local/..` stop before copying.
- `install.local_default`: without root, `--prefix /usr/local` (that is, no prefix) goes to
  `~/.local`, also from a build subdirectory.
- `install.local`: `--prefix` inside the build tree; files, permissions under `umask 077`, manifest.
- `install.system`: with `DESTDIR`, the configured prefix, `/usr`, and each component alone.
- `install.checks`: no test file or private header, no f3d type in the headers, `Solid::solid`
  linking `Threads::Threads` only (CMake still records `f3d::libf3d` as a dependent library of the
  imported target), no source or build path outside ELF files (the compiled resource bundle
  and catalogs included), relocatable run paths, resolved dependencies. The run path and dependency
  checks need `readelf` and `ldd`. With the Qt frontend the plugin must have a run path relative to
  itself and `ldd` must resolve its `libsolid.so` below the install (with no `LD_LIBRARY_PATH`).
  With a frontend it also reads the installed
  application (`check_frontend.cmake`, also run on the trees of `local` and `local_default`): the
  `_config.py` of the frontend names the files of the install (GTK: the resource bundle, the
  catalogs, the default settings; Qt: the QML directory, the catalogs, the icon, the default
  settings and the QML import path made of the plugin directory and the QML directory), which exist
  (a source-tree or build-tree default fails), the launcher starts `SOLID_INSTALL_PYTHON` with the
  two Python directories of the install (Qt: and its data directory is the one of the install),
  the desktop file's `Exec=` is the absolute installed launcher, no
  generated file keeps a `@PLACEHOLDER@`, no file mentions `.venv`, and `desktop-file-validate` and
  `appstreamcli validate-tree` accept the tree (each is skipped when the tool is missing), and the
  installed metainfo holds the `<summary xml:lang="<lang>">`, and the desktop entry the
  `Comment[<lang>]=`, of every installed language whose catalog translates it (`msgunfmt` reads
  the catalog).
  `install.local_default` runs the same checks on `~/.local`, which tells the prefix chosen when
  installing from the configured `/usr/local`.
- `install.manifest`: `cmake/WriteInstallManifest.cmake` alone, with a fake `id` and a fake `chown`
  on `PATH`. The list of the installed files is complete and written through a temporary file. As
  root, `chown --no-dereference --reference=<its directory>` is asked for it, so that a `sudo` install does not
  leave a list owned by root in the build tree; a normal user does not run it; a `chown` that
  fails is only a warning. Nothing is made the owner of anything.
- `install.generated` (GTK or Qt frontend): the files generated when installing
  (`cmake/GenerateInstallFile.cmake`). The helper alone: the escaping for Python, the shell and the
  `Exec=` key, the prefix replacing `@PREFIX@`, a value that is not expanded twice, and the refusals
  (a `@NAME@` without a value, a line break, a `:` in a path list). Then an install into `DESTDIR`
  with a prefix holding a space, quotes, a dollar, a backquote, `@SOLID_APP_ID@`, `%f` and `&`: a
  Python interpreter reads the values of `_config.py` and the `Exec=` of the desktop file back, a fake
  interpreter receives the right `PYTHONPATH` and arguments from the launcher (Qt: and the right
  `XDG_DATA_DIRS`, decided when the launcher runs: the data directory of the install is put first
  unless it is listed or is the user data directory), a symlink at the
  launcher's place is replaced and not followed, and a second install reports the files up to date.
- `install.translations`: a project of its own (`tests/install/translations`, with a catalog for a
  made-up language) uses `cmake/SolidTranslations.cmake` for real, so the rule is tested apart
  from the languages that are shipped: its `solid.mo` is installed to
  `share/locale/<lang>/LC_MESSAGES` with the right modes and manifest. The same project translates
  a metainfo file and a desktop entry with `solid_translate_file()`: the installed files must hold
  the made-up language next to the original text, and `appstreamcli` and `desktop-file-validate`
  must accept them. Runs of `cmake/TranslateFile.cmake` by hand check that without `msgfmt` the
  output is a copy of the template, and that a translation is refused (and leaves no file) when it
  has a `@PLACEHOLDER@` that the template does not have as many times (also in a desktop entry that
  holds one itself), or a `&` in a text of the metainfo (`R&D`, `A & B`, an entity, a wrapped or
  escaped message, an entity in the template). A `&` in a language that `LINGUAS` does not list, in
  a fuzzy entry or in a message of the windows is accepted. `Linguas.cmake` is read the way msgfmt
  reads `LINGUAS` (comments that hold `[` or `;`, CRLF, tabs) and refuses a comment that is not on
  a line of its own. Needs `msgfmt`.
- `install.consumer`: a separate project builds against the installed tree with
  `find_package(Solid)` and with `pkg-config`, and runs. The frontends do not use the `Development`
  component: this keeps it working for a program that embeds libsolid. It checks that the package reports the
  SONAME version (`Solid_SOVERSION`) and that the imported target has the matching SONAME
  (`libsolid.so.<SOLID_SOVERSION>`). Not registered with `-fsanitize`.
- `install.import`: in an empty environment (but `GLIBC_TUNABLES`, the fake `HOME` and XDG
  directories), an interpreter of a virtual environment imports the installed `libsolid`, calls
  `Runtime.initialize()` and loads the installed `libsolid.so`. The interpreter is the one of the
  build's virtual environment for a development tree (`-DPython_EXECUTABLE=.venv/bin/python`),
  else the test virtual environment, which sees the system packages. Needs
  `SOLID_BUILD_PYTHON=ON`; not registered with `-fsanitize`.
- `install.system_modules`: `numpy`, `pydantic` and the toolkit of the frontend (`gi` or `PySide6`)
  are located, not imported, from the test virtual environment. A module that is missing fails the
  test, naming it and asking for the system package. So does one that resolves into the test
  environment itself or into the user site-packages: the tests would pass while the application,
  which runs the system interpreter, could not import it. Registered with the install tests, so a
  tree built with the system Python is covered end to end.
- `install.frontend` (GTK or Qt frontend): in the test virtual environment (`<build>/test-venv`),
  with GTK the installed `solid_common` and `solid_gtk` load from the install, `_config.py` names
  existing files of the install, `solid_common.paths` has the ID of `SOLID_APP_ID`,
  `default-settings.json` loads without a complaint, and `bootstrap.prepare()` registers the
  installed resource bundle (its window template can be read). With Qt, the installed `_config.py`
  names existing files, and `import Solid.Viewer` works offscreen (`QT_QPA_PLATFORM=offscreen`, no
  `QML_IMPORT_PATH`: only the import path of `_config.py`): a `SolidView` is created, `SolidGraphics`
  is registered, and the plugin and `libsolid.so` that got loaded are the ones of the install (the
  probe does not import `libsolid` first, so that the run path of the plugin does the work). The
  installed launcher is then **copied** with its interpreter
  replaced by the one of the test environment, and the copy answers `--help` with an empty
  environment; the preferences directories and the installed tree stay empty of new files. Not
  registered with `-fsanitize` or without the test environment.

An install refuses a tree built with a virtual environment, as the trees under test are. The tests
lift that refusal with the environment variable `SOLID_INSTALL_ALLOW_VENV_BUILD=1`, which is meant
for them only. Nothing lifts the refusal of a `SOLID_INSTALL_PYTHON` that does not qualify: such a
tree only registers the tests that install nothing, with a warning.

`reserved`, `local_default`, `local`, `consumer`, `import` and `frontend` are skipped as root.
With `SOLID_FRONTEND=qt` and no Python binding (the plugin alone), the same tests check the plugin
files, their modes, run path and `ldd` resolution; the frontend tests are not registered.
`local_default` and `reserved` are also skipped when the user can write to the system directories
they name, and `local_default` with `SOLID_INSTALL_USER_SCOPE=OFF`. A real system install (`sudo`) is not tested.

The expected files are listed per install component in `tests/install/CMakeLists.txt`: a new
install rule must add its files there.

## Window tests (`window`)

These start real windows on the desktop (a window briefly appears). Each cell runs the toolkit in its
own process with a hard timeout. A missing display or toolkit is reported as a skip, **and a skip is
not a pass**. The cells for a frontend are registered only when that frontend is built.

The apps run with the python of `<build>/test-venv` (`SOLID_WINDOW_PYTHON`, set by CMake), and with
`PYTHONNOUSERSITE=1`. `test_windows.py` rejects any other interpreter, one that is not the
interpreter of a virtual environment, and a missing variable (with the reason, as a skip). When the
environment cannot be created, or cannot import the toolkit of a cell (GTK, Qt), CMake warns and
does not register the cells of that toolkit: no app falls back to a system interpreter.

- `window.pixel_checks`: the pixel analysis itself, on synthetic images: a good frame passes, a
  vertically flipped model, a missing or altered overlay and a wrong background are detected, and an
  empty view is not "upright".
- `window.gtk.*` and `window.qt.*` (Wayland, X11 and X11 at scale 2; the Qt one also on Wayland at
  scale 2): a bare toolkit window with the 3D view and a native overlay. They check that the graphics
  attach on their own, that the model arrives without any input, that the composited picture has the
  right background, overlay and orientation, that resizing gives a new frame, that releasing and
  recreating the view brings the model back, and that closing exits with status 0. The Qt cell also
  checks that `libsolid.so` is loaded once although Python and the plugin both use it, that `hide()`,
  `show()` and `close()` never block, and that settings applied through `SolidView.setOption` reach
  the pixels. The GTK cells, and those of `window.gtk_app.*`, also check that GTK's display context
  is desktop OpenGL, which NVIDIA needs.
- `window.gtk_app.*` (Wayland, X11, X11 at scale 2) and `window.gtk_app_close.wayland`: the real GTK
  application, driven through its actions and public methods rather than by clicking: open a model,
  browse past the two unreadable files and expect their toasts, change the view and check the picture
  follows, change the preferences and check the picture, the dialog's round trip and the saved file,
  and quit with nothing leaked. The close cell checks that closing every window leaves the application
  and, before that, that a window whose graphics fail shows the error page.
- `window.gtk_app_renderer.*`: a short run of the real GTK application (check that the display
  context is desktop OpenGL, open a model, check the picture, quit with nothing leaked) with
  `GSK_RENDERER` set: `gl`, `vulkan` and `cairo`, each on Wayland and X11. Each checks that GTK
  really uses that renderer, because it falls back to another one without failing. The `vulkan` and
  `cairo` cells are skipped where GTK cannot use their renderer. The `gl` cells fail there: without
  desktop OpenGL the application shows no model. A desktop OpenGL context or picture that is wrong
  fails every one of them.
- `window.gtk_app_user_disable.wayland-vulkan`: the same run with `GDK_DISABLE=vulkan` set by the
  user. In the process the value is `vulkan:gles-api`, GTK does not render with Vulkan and the
  picture is right.
- `window.gtk_app_no_gl.*` (Wayland and X11): `GDK_DISABLE=all` is left as it is, so GTK has no
  OpenGL at all. Creating a context fails, opening a model shows the error page, and the application
  quits with status 0. There is no picture to check.
- `window.gtk_app_prime.*` (`gl` and `vulkan` on Wayland and X11): the same short run on the NVIDIA
  GPU, with the variables that `prime-run` sets, and without those of the caller that choose a GPU
  or a driver. They are skipped where the offload does not take effect: no proprietary NVIDIA
  driver, or GTK's own OpenGL context is not on NVIDIA. Once it is, a 3D view that is not drawn by
  NVIDIA, or not drawn right, fails. The `vulkan` cells are also skipped where GTK cannot use
  Vulkan, does not say which device it uses, or uses another one than NVIDIA's.
- `window.qt_app.*` (Wayland, X11, X11 at scale 2): the real Qt application started through its real
  entry point, with real key, mouse and wheel events and the pixels of `grabWindow`:
  - opening from the command line, browsing past the broken files (the toast texts are asserted),
    the view keys, a drag with each button and modifier (the gesture kind is asserted through a spy,
    and the picture must change), the wheel (notch and touchpad), double click resets the view;
  - fullscreen and Esc, the information dialog blocking the actions;
  - a second window with Ctrl+N: grid and edges reach it, checked by the pixels and by the state of
    the action in the other window;
  - the preferences page: the controls, a real click on a switch, a slider reaching both windows, a
    change made elsewhere reloading the open dialog, Restore Defaults keeping grid and edges, the
    saved `settings.json`, and the flush at quit (the delayed save is held back for ten minutes, the
    file is still old, and quitting writes it);
  - the file portals of the open and HDRI dialogs name their filters (a step of the preferences);
  - the shortcuts and About pages, Ctrl+W, quitting with Ctrl+Q, status 0, and stderr free of
    anything outside one named allow-list.
- `window.qt_app_close.wayland`: a window closed before its view attached graphics, a window with a
  model closed while another stays, then the last one: the application must leave by itself.
- `window.qt_app_processes.wayland`: real processes. A second launch with a file exits 0 and the first
  process opens the file; a launch without a file exits 0; SIGINT quits like Ctrl+Q, removes the
  socket and saves the state.
- `window.gtk_app_loading.*` and `window.qt_app_loading.*` (Wayland and X11): large models, written
  below the test's scratch directory. While one loads, frames keep being presented, the old picture
  stays, and a spinner turns over it (checked in the composited picture, in two captures) with
  "Loading…" as subtitle; both are gone with the model. A new window shows a clean view with the
  spinner; they stay until a second, failing load is over; a new attach of the graphics brings them
  back while the model is restored, without a new toast or a change of the remembered folder. Closing
  a window returns at once; quitting removes the windows before it waits for the load, and exits with
  status 0. On X11 the server is asked whether the window is gone during that wait.
- **Optional responsiveness tests**, `window.gtk_app_switching.*` and `window.qt_app_switching.*`
  (Wayland, `obj` and `glb`). They are registered only with `-DSOLID_SWITCHING_TESTS=ON`, carry the
  `responsiveness` label too, take about half a minute each and write up to 310 MB:

  ```sh
  cmake -B build -DSOLID_BUILD_TESTS=ON -DSOLID_SWITCHING_TESTS=ON && cmake --build build -j
  ctest --test-dir build -L responsiveness --no-tests=error --output-on-failure
  ```

  They check that the application stays responsive while browsing a folder of five very large
  models, written below the test's scratch directory, that do not look alike: a red sphere, a green
  ring, a yellow cylinder, a cyan cone and a magenta star. The OBJ files are about 60 MB each; the
  binary glTF files are small but made of 4900 parts. They have 3.2 and 3.9 million triangles. Three
  bursts of "next" and "previous" (forward, backward, and there and back) come far quicker than a
  load. Each request returns within 0.1 s, and the position has followed it before the next one. The
  main loop never goes 0.5 s without a turn, during a burst and until the model requested last has
  been on screen for half a second. The model on screen stays under the spinner; the load already
  running ends, the models in between are never loaded, and the one requested last is shown. The
  picture is checked by its color. A cell is skipped where a model loads too fast for a burst to fit
  inside one load. The waits are long, so that a slower machine is not failed for loading slowly.
  Running pytest on `test_windows.py` directly skips these tests unless `SOLID_SWITCHING_TESTS=1` is
  set.

### What the window tests do not prove

- The `window.*_app_switching.*` cells tell the models apart by color, not by shape. They need one
  load to last longer than a burst: the pause between requests shrinks on a fast machine, and a
  cell is skipped where that is not enough. They do not measure how long switching takes, and a
  machine much slower than a recent laptop may still exceed their time limits.
- "The picture changed" is how most view actions and gestures are checked. The orientation and the
  background are checked precisely only on the first frame; a later change is detected, not verified
  to be the right change. The direction of a drag is tested at the level of the engine (`gpu`).
- Not tested: touch input and the sign of the twist on real hardware, the real file chooser
  (a portal dialog), drag and drop from a file manager, a real HiDPI screen (a scale of 2 is simulated),
  and whether a compositor raises a window on a second launch.
- That the spinner turns means that two captures differ under it; the animation is not judged.
  No assistive technology reads its accessible name in a test.
- On the machine where the `window.gtk_app_renderer.*` cells were chosen (AMD, GTK 4.24: Vulkan by
  default on Wayland, GL on X11), `wayland-vulkan` and `x11-gl` ask for the default renderer: they
  record that it is the one in use, and the others ask for a non-default one. Where GTK has other
  defaults, other cells test the default again, and `window.gtk_app_user_disable.*` proves less if
  Vulkan was not going to be used anyway.
- On Wayland, no client can ask whether a window is gone: the quit during a load only shows that the
  application had no window left when it started to wait.
- The Qt application cells need the display to themselves: another program taking the keyboard focus
  fails them (they wait for the focus before sending keys).

### Manual checklist: other GPUs and GTK versions

One machine cannot cover these. For each one, build the frontend under test and run the window
cells. These commands use a directory of their own for each frontend, so that `build/` keeps its
configuration:

```sh
uv sync --no-install-project
F=gtk                                                # or qt
cmake --preset debug -B build-check-$F -DSOLID_BUILD_PYTHON=ON -DSOLID_FRONTEND=$F \
      -DPython_EXECUTABLE="$PWD/.venv/bin/python"
cmake --build build-check-$F -j
ctest --test-dir build-check-$F -N -L window         # lists 23 tests with GTK, 15 with Qt
ctest --test-dir build-check-$F -L window --no-tests=error --output-on-failure
```

A run counts only if all those tests are listed (a test that is not registered is not reported as
skipped) and the summary lists no skipped test: **a skip is not a pass**. The exceptions are a
`window.gtk_app_renderer.*` cell skipped because GTK cannot use that renderer, and the
`window.gtk_app_prime.*` cells on a machine without an NVIDIA GPU: note them, with the reason the
test gives. Note the GPU, the driver, the GTK or Qt version and the compositor with the result.

- [ ] **NVIDIA as the only or the primary GPU** (the compositor runs on it too). Run the commands
  above with both frontends.
- [ ] **NVIDIA through PRIME offload** (hybrid laptop):
  `prime-run ctest --test-dir build-check-$F -L window --no-tests=error --output-on-failure`. The
  compositor stays on the other GPU, so this does not replace the previous item. With a GTK build,
  the `window.gtk_app_prime.*` cells check that NVIDIA draws, also without `prime-run`. On such a
  laptop they must pass: a skip means the offload was not verified (`ctest -V` gives the reason). The
  other cells do not report which GPU drew.
- [ ] **Intel graphics.** Run the commands above with both frontends.
- [ ] **GTK 4.19.4**, the oldest supported version. Run the commands above with the GTK frontend.
- [ ] **GTK releases newer than 4.24.** The same. GTK does not guarantee its environment variables:
  look first at the display context check (`*.display_context_is_desktop_gl`) and at the renderer
  and `GDK_DISABLE` cells.
