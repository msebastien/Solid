#include "test_support.hpp"

#include "solid/runtime.hpp"

#include <f3d/engine.h>
#include <f3d/options.h>

#include <array>
#include <clocale>
#include <cstdio>
#include <string>

namespace {

/// Applies a comma-decimal numeric locale process-wide, as GTK and Qt applications do.
class CommaLocaleTest : public ::testing::Test {
protected:
    void SetUp() override {
        for (const char* name : {"fr_BE.utf8", "fr_FR.utf8", "de_DE.utf8", "de_BE.utf8"}) {
            if (std::setlocale(LC_NUMERIC, name) != nullptr &&
                std::string{std::localeconv()->decimal_point} == ",") {
                return;
            }
        }
        GTEST_SKIP() << "no comma-decimal locale is installed";
    }

    void TearDown() override {
        std::setlocale(LC_NUMERIC, "C");
    }

    static std::string formatInCurrentLocale() {
        std::array<char, 16> buffer{};
        std::snprintf(buffer.data(), buffer.size(), "%.1f", 1.5);
        return buffer.data();
    }
};

TEST_F(CommaLocaleTest, RawF3dParsingFailsSoTheGuardIsNeeded) {
    solid::Runtime::initialize();
    auto engine = f3d::engine::createNone();
    EXPECT_THROW(engine.getOptions().setAsString("render.light.intensity", "1.5"),
                 f3d::options::parsing_exception);
}

TEST_F(CommaLocaleTest, LibsolidParsesAndFormatsIndependentlyOfTheLocale) {
    const auto engine = solid::Engine::createHeadless();
    auto& settings = engine->settings();

    ASSERT_NO_THROW(settings.setString("render.light.intensity", "1.5"));
    EXPECT_DOUBLE_EQ(settings.lightIntensity(), 1.5);
    EXPECT_EQ(settings.getString("render.light.intensity"), "1.5");
    ASSERT_NO_THROW(settings.setString("render.background.color", "0.2,0.4,0.6"));
    EXPECT_EQ(settings.backgroundColor(), (solid::Color{0.2, 0.4, 0.6}));
    ASSERT_NO_THROW(settings.setString("scene.up_direction", "0.0,0.5,0.5"));
    EXPECT_EQ(settings.upDirection(), (solid::Vec3{0.0, 0.5, 0.5}));

    const auto model = engine->open(solid::test::dataFile("asym.obj"));
    ASSERT_TRUE(model) << model.error().message;
    EXPECT_EQ(model->numberOfPoints, 6);

    // The guard is scoped: the application keeps its locale.
    EXPECT_EQ(formatInCurrentLocale(), "1,5");
}

} // namespace
