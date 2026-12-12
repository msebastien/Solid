# Translations shared by both frontends: one gettext catalog, translations/solid.pot.
#
# The catalog is updated by hand with the target solid-pot. Each language listed in
# translations/LINGUAS is compiled to <build>/share/locale/<lang>/LC_MESSAGES/solid.mo.
# GTK reads it through gettext (Python and GtkBuilder), Qt through KI18n (QML) and gettext
# (Python): both look under XDG_DATA_DIRS or the directory bound by the frontend.

set(SOLID_LOCALE_DIR "${CMAKE_BINARY_DIR}/share/locale" CACHE INTERNAL
    "Directory receiving the compiled catalogs")

# solid_add_translations(<out-var>)
#   Registers the .mo rules and the solid-pot target (once). <out-var> receives the list of .mo
#   files to depend on.
function(solid_add_translations out_mo_files)
    find_program(SOLID_MSGFMT msgfmt)
    find_program(SOLID_XGETTEXT xgettext)
    set(_po_dir "${PROJECT_SOURCE_DIR}/translations")
    set(_mo_files "")
    if(SOLID_MSGFMT AND EXISTS "${_po_dir}/LINGUAS")
        # Adding a language only edits LINGUAS: an existing build tree must reconfigure.
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_po_dir}/LINGUAS")
        file(STRINGS "${_po_dir}/LINGUAS" _linguas REGEX "^[^#]")
        foreach(_lang IN LISTS _linguas)
            set(_mo "${SOLID_LOCALE_DIR}/${_lang}/LC_MESSAGES/solid.mo")
            add_custom_command(
                OUTPUT "${_mo}"
                COMMAND ${CMAKE_COMMAND} -E make_directory "${SOLID_LOCALE_DIR}/${_lang}/LC_MESSAGES"
                COMMAND "${SOLID_MSGFMT}" --check -o "${_mo}" "${_po_dir}/${_lang}.po"
                DEPENDS "${_po_dir}/${_lang}.po"
                COMMENT "Compiling the ${_lang} translation"
                VERBATIM)
            list(APPEND _mo_files "${_mo}")
        endforeach()
    endif()
    find_program(SOLID_MSGCAT msgcat)
    if(SOLID_XGETTEXT AND SOLID_MSGCAT AND EXISTS "${_po_dir}/POTFILES.in" AND NOT TARGET solid-pot)
        add_custom_target(solid-pot
            COMMAND ${CMAKE_COMMAND} "-DXGETTEXT=${SOLID_XGETTEXT}" "-DMSGCAT=${SOLID_MSGCAT}"
                "-DROOT=${PROJECT_SOURCE_DIR}" "-DVERSION=${PROJECT_VERSION}"
                -P "${PROJECT_SOURCE_DIR}/cmake/UpdatePot.cmake"
            WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
            COMMENT "Updating translations/solid.pot"
            VERBATIM)
    endif()
    set(${out_mo_files} "${_mo_files}" PARENT_SCOPE)
endfunction()

# solid_install_translations(<component> [<solid.mo>...])
#   Installs the catalogs that solid_add_translations() compiled (or a subset) to
#   <datarootdir>/locale/<lang>/LC_MESSAGES/solid.mo, each language directory with mode 755. The
#   directories and rules are the ones of the install scope (SolidInstallScope.cmake), so the
#   caller must have called solid_install_scope() before. Without a catalog (no language is
#   shipped yet), nothing is installed. The wheel installs none.
function(solid_install_translations component)
    if(SKBUILD)
        return()
    endif()
    foreach(_mo IN LISTS ARGN)
        # <locale dir>/<lang>/LC_MESSAGES/solid.mo
        cmake_path(GET _mo PARENT_PATH _messages)
        cmake_path(GET _messages PARENT_PATH _language_dir)
        cmake_path(GET _language_dir FILENAME _language)
        set(_destination "${CMAKE_INSTALL_DATAROOTDIR}/locale/${_language}/LC_MESSAGES")
        solid_install_directories(${component} "${_destination}")
        install(FILES "${_mo}" DESTINATION "${_destination}" COMPONENT ${component})
    endforeach()
endfunction()
