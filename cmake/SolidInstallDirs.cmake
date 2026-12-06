# Install directories shared by every install rule (AGENTS.md section 7).
#
# Included by the top-level CMakeLists.txt after SOLID_APP_ID is set and before any
# add_subdirectory(). It includes GNUInstallDirs, so no other file needs to. The wheel (SKBUILD)
# keeps GNUInstallDirs' own defaults.
include_guard(GLOBAL)

# The libraries go to lib/, also where GNUInstallDirs would pick lib64/. A distribution prefix
# (/usr) keeps GNUInstallDirs' choice. SOLID_MANAGED_LIBDIR records the value chosen here, to
# tell it from one given by the user, which always wins.
set(_solid_manage_libdir FALSE)
if(NOT SKBUILD)
    if(NOT DEFINED CMAKE_INSTALL_LIBDIR
            OR (DEFINED CACHE{SOLID_MANAGED_LIBDIR}
                AND "${CMAKE_INSTALL_LIBDIR}" STREQUAL "$CACHE{SOLID_MANAGED_LIBDIR}"))
        set(_solid_manage_libdir TRUE)
        if(CMAKE_INSTALL_PREFIX MATCHES "^/usr/?$")
            unset(CMAKE_INSTALL_LIBDIR CACHE)
        else()
            set(CMAKE_INSTALL_LIBDIR "lib" CACHE PATH "Object code libraries (lib)" FORCE)
        endif()
    else()
        unset(SOLID_MANAGED_LIBDIR CACHE)
    endif()
endif()

include(GNUInstallDirs)

if(_solid_manage_libdir)
    set(SOLID_MANAGED_LIBDIR "${CMAKE_INSTALL_LIBDIR}" CACHE INTERNAL "libdir chosen by Solid")
endif()

# The mode of the directories that the install rules create on the way. It only narrows what the
# umask allows: solid_install_directories() (SolidInstallScope.cmake) is what keeps them
# enterable by other users after a `sudo cmake --install` under umask 077. Read by the install()
# commands of this directory and below.
if(NOT SKBUILD)
    set(CMAKE_INSTALL_DEFAULT_DIRECTORY_PERMISSIONS
        OWNER_READ OWNER_WRITE OWNER_EXECUTE
        GROUP_READ GROUP_EXECUTE
        WORLD_READ WORLD_EXECUTE)
endif()

# Prefix-relative, unless the user made a CMAKE_INSTALL_*DIR absolute.
set(SOLID_INSTALL_CMAKEDIR "${CMAKE_INSTALL_LIBDIR}/cmake/Solid"
    CACHE INTERNAL "CMake package of libsolid")
set(SOLID_INSTALL_PKGCONFIGDIR "${CMAKE_INSTALL_LIBDIR}/pkgconfig"
    CACHE INTERNAL "pkg-config files")
set(SOLID_INSTALL_PKGLIBDIR "${CMAKE_INSTALL_LIBDIR}/${SOLID_APP_ID}"
    CACHE INTERNAL "Private compiled files of the application")
set(SOLID_INSTALL_PKGDATADIR "${CMAKE_INSTALL_DATADIR}/${SOLID_APP_ID}"
    CACHE INTERNAL "Private data of the application")
