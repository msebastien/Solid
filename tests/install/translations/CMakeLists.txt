# A project of its own to test the installation of translations apart from the languages that
# are shipped. It uses the real modules, with a catalog of a made-up language (translations/xx.po)
# that also translates a metainfo file and a desktop entry (data/), and is configured, built and installed by
# ../test_translations.cmake. SOLID_REPOSITORY is the
# root of the repository.
cmake_minimum_required(VERSION 3.28)
project(SolidTranslationsTest LANGUAGES NONE)

set(SOLID_APP_ID "io.github.msebastien.Solid")
list(APPEND CMAKE_MODULE_PATH "${SOLID_REPOSITORY}/cmake")
include(SolidInstallDirs)
include(SolidInstallPython)
include(SolidInstallScope)
include(SolidTranslations)

solid_install_scope()
solid_add_translations(_catalogs)

# The metainfo and the desktop entry, translated by msgfmt --xml and --desktop:
# solid_translate_file() is what both frontends use.
set(_metainfo "${CMAKE_BINARY_DIR}/share/metainfo/test.metainfo.xml")
solid_translate_file(OUTPUT "${_metainfo}"
    TEMPLATE "${CMAKE_CURRENT_SOURCE_DIR}/data/test.metainfo.xml.in" TYPE xml)
set(_desktop "${CMAKE_BINARY_DIR}/share/applications/test.desktop")
solid_translate_file(OUTPUT "${_desktop}"
    TEMPLATE "${CMAKE_CURRENT_SOURCE_DIR}/data/test.desktop.in" TYPE desktop)

add_custom_target(catalogs ALL DEPENDS ${_catalogs} "${_metainfo}" "${_desktop}")
solid_install_translations(Application ${_catalogs})
solid_install_directories(Application "${CMAKE_INSTALL_DATAROOTDIR}/metainfo"
    "${CMAKE_INSTALL_DATAROOTDIR}/applications")
install(FILES "${_metainfo}" DESTINATION "${CMAKE_INSTALL_DATAROOTDIR}/metainfo"
    COMPONENT Application)
install(FILES "${_desktop}" DESTINATION "${CMAKE_INSTALL_DATAROOTDIR}/applications"
    COMPONENT Application)
solid_write_install_check()
solid_install_manifests()
