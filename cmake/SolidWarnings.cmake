# Project warning flags, applied per target so that they never leak to dependencies.
function(solid_set_warnings target)
    target_compile_options(${target} PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -Wshadow
        $<$<BOOL:${SOLID_WARNINGS_AS_ERRORS}>:-Werror>)
endfunction()
