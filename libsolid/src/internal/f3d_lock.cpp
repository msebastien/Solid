// The process-wide lock of f3d (see f3d_lock.hpp).

#include "internal/f3d_lock.hpp"

namespace solid::internal {

/// The mutex, created on first use and never destroyed (see F3dLock).
static std::recursive_mutex& f3dMutex() {
    // NOLINTNEXTLINE(cppcoreguidelines-owning-memory): leaked on purpose.
    static auto* const mutex = new std::recursive_mutex;
    return *mutex;
}

F3dLock::F3dLock() : lock_(f3dMutex()) {}

F3dLock::~F3dLock() = default;

} // namespace solid::internal
