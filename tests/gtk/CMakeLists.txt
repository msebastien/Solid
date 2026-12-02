# Static checks of the GTK frontend's data files (label `gtk`): nothing graphical.
#
# gtk4-builder-tool cannot validate the .ui files: it does not know the libadwaita types. The
# templates are built for real by the window test (tests/window/gtk_app.py).
find_program(SOLID_DESKTOP_FILE_VALIDATE desktop-file-validate)
find_program(SOLID_APPSTREAMCLI appstreamcli)
find_program(SOLID_GRESOURCE gresource)

if(SOLID_DESKTOP_FILE_VALIDATE)
    add_test(NAME gtk.desktop_file
        COMMAND "${SOLID_DESKTOP_FILE_VALIDATE}" "${SOLID_DESKTOP_FILE}")
    set_tests_properties(gtk.desktop_file PROPERTIES LABELS gtk)
else()
    message(STATUS "desktop-file-validate not found: gtk.desktop_file is not registered")
endif()

if(SOLID_APPSTREAMCLI)
    add_test(NAME gtk.metainfo
        COMMAND "${SOLID_APPSTREAMCLI}" validate --no-net "${SOLID_METAINFO_FILE}")
    set_tests_properties(gtk.metainfo PROPERTIES LABELS gtk)
else()
    message(STATUS "appstreamcli not found: gtk.metainfo is not registered")
endif()

if(SOLID_GRESOURCE)
    file(GLOB _ui_files CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/src/gtk/data/ui/*.ui")
    add_test(NAME gtk.resources
        COMMAND ${CMAKE_COMMAND}
            "-DGRESOURCE_TOOL=${SOLID_GRESOURCE}"
            "-DRESOURCE_FILE=${SOLID_GTK_RESOURCE_FILE}"
            "-DPREFIX=${SOLID_RESOURCE_PREFIX}"
            "-DUI_FILES=${_ui_files}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/check_resources.cmake")
    set_tests_properties(gtk.resources PROPERTIES LABELS gtk)
endif()

add_test(NAME gtk.potfiles
    COMMAND ${CMAKE_COMMAND}
        "-DROOT=${PROJECT_SOURCE_DIR}"
        "-DPOTFILES=${PROJECT_SOURCE_DIR}/translations/po/POTFILES.in"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/check_potfiles.cmake")
set_tests_properties(gtk.potfiles PROPERTIES LABELS gtk)
