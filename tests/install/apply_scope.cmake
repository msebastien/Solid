# Runs the install-time scope decision alone, without installing anything, and prints its result.
# See test_scope.cmake for the inputs.
cmake_minimum_required(VERSION 3.28)
include("${SOLID_APPLY_SCRIPT}")
message(STATUS
    "RESULT scope=${SOLID_INSTALL_SCOPE} prefix=${CMAKE_INSTALL_PREFIX} destdir=$ENV{DESTDIR} END")
