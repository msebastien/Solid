# Translations shared by both frontends: one gettext catalog, translations/po/solid.pot.
#
# The catalog is updated by hand with the target solid-pot. Each language listed in
# translations/po/LINGUAS is compiled to <build>/share/locale/<lang>/LC_MESSAGES/solid.mo.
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
    set(_po_dir "${PROJECT_SOURCE_DIR}/translations/po")
    set(_mo_files "")
    if(SOLID_MSGFMT AND EXISTS "${_po_dir}/LINGUAS")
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
    if(SOLID_XGETTEXT AND EXISTS "${_po_dir}/POTFILES.in" AND NOT TARGET solid-pot)
        add_custom_target(solid-pot
            COMMAND "${SOLID_XGETTEXT}" --from-code=UTF-8 --add-comments --keyword=_ --keyword=translate --keyword=ngettext:1,2
                "--files-from=translations/po/POTFILES.in"
                --package-name=Solid --package-version=${PROJECT_VERSION}
                -o "translations/po/solid.pot"
            WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
            COMMENT "Updating translations/po/solid.pot"
            VERBATIM)
    endif()
    set(${out_mo_files} "${_mo_files}" PARENT_SCOPE)
endfunction()
