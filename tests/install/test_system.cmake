# Packaging installs, with DESTDIR: the prefix is the configured one or --prefix, also /usr. The
# tree of the configured prefix, <build>/test-destdir, is the one check_install.cmake examines.
include("${CMAKE_CURRENT_LIST_DIR}/install_common.cmake")

solid_test_setup(system)
solid_expected_files(_files)

# Installs into DESTDIR=<destdir> and checks that it holds exactly the expected files of the
# components below <prefix>, and that the manifest <manifest> lists them without DESTDIR.
function(solid_check_destdir destdir prefix manifest components)
    solid_remove("${destdir}")
    set(ENV{DESTDIR} "${destdir}")
    solid_install("${SOLID_BINARY_DIR}" ${ARGN})
    solid_expected_files(_expected ${components})
    string(REGEX REPLACE "^/+" "" _relative "${prefix}")
    set(_in_destdir ${_expected})
    list(TRANSFORM _in_destdir PREPEND "${_relative}/")
    solid_check_files("${destdir}" "${_in_destdir}")
    solid_check_modes("${destdir}/${_relative}" "${destdir}/${_relative}")
    solid_check_manifest("${manifest}" "${prefix}" "${_expected}")
endfunction()

# The configured prefix (/usr/local by default): never redirected with DESTDIR.
solid_check_destdir("${SOLID_BINARY_DIR}/test-destdir" "${SOLID_CONFIGURED_PREFIX}"
    install_manifest_destdir "")

# /usr is allowed with DESTDIR. The directories stay the configured ones.
solid_check_destdir("${SOLID_SCRATCH}/destdir-usr" /usr install_manifest_destdir ""
    --prefix /usr)

# Each component alone.
foreach(_component IN LISTS SOLID_COMPONENTS)
    if(SOLID_EXPECTED_${_component})
        solid_check_destdir("${SOLID_SCRATCH}/destdir-${_component}" /usr/local
            "install_manifest_destdir_${_component}" ${_component}
            --prefix /usr/local --component ${_component})
    endif()
endforeach()
