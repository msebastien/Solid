// Consumer of an installed libsolid, built by tests/install with find_package(Solid) and with
// pkg-config: it compiles against the installed headers and loads the installed library.

#include "solid/runtime.hpp"

#include <cstdio>
#include <exception>
#include <print>

int main() {
    try {
        const auto& formats = solid::Runtime::supportedFormats();
        if (formats.empty()) {
            std::println(stderr, "solid consumer: no supported format");
            return 1;
        }
        std::println("solid consumer: {} supported formats", formats.size());
    } catch (const std::exception& error) {
        // Not std::println: nothing may escape from here.
        std::fputs(error.what(), stderr);
        return 1;
    }
    return 0;
}
