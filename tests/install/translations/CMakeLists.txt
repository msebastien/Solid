# A project of its own to test the installation of translations: this repository ships no
# language yet, so none of its rules would run. It uses the real modules, with a catalog of a
# made-up language (translations/po), and is configured, built and installed by
# ../test_translations.cmake. SOLID_REPOSITORY is the root of the repository.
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
add_custom_target(catalogs ALL DEPENDS ${_catalogs})
solid_install_translations(Application ${_catalogs})
solid_write_install_check()
solid_install_manifests()
