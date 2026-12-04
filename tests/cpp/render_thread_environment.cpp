// Linked into every test executable that uses gtest_main: render threads still running when the
// tests are over are joined before the static destructors run, as an application must do.
#include "solid/runtime.hpp"

#include <gtest/gtest.h>

namespace solid::test {

class RenderThreadEnvironment final : public ::testing::Environment {
public:
    void TearDown() override {
        solid::Runtime::joinRenderThreads();
    }
};

// GoogleTest owns the environment.
[[maybe_unused]] static const ::testing::Environment* const renderThreadEnvironment =
    ::testing::AddGlobalTestEnvironment(new RenderThreadEnvironment);

} // namespace solid::test
