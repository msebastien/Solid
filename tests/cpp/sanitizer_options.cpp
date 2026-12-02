// Defaults read by the sanitizer runtimes when enabled, unused otherwise. Built into the
// executables, rather than set by ctest, so that discovery and manual runs get them too.
// NOLINTBEGIN(bugprone-reserved-identifier,cert-dcl37-c,cert-dcl51-cpp)
extern "C" const char* __asan_default_options();
extern "C" const char* __lsan_default_options();
extern "C" const char* __tsan_default_options();

extern "C" const char* __asan_default_options() {
    // The GPU stack is built without frame pointers. Without full unwinding, its
    // allocations cannot be attributed to a library, hence not be suppressed.
    return "fast_unwind_on_malloc=0";
}

extern "C" const char* __lsan_default_options() {
    return "suppressions=" SOLID_LSAN_SUPPRESSIONS;
}
extern "C" const char* __tsan_default_options() {
    return "suppressions=" SOLID_TSAN_SUPPRESSIONS;
}
// NOLINTEND(bugprone-reserved-identifier,cert-dcl37-c,cert-dcl51-cpp)
