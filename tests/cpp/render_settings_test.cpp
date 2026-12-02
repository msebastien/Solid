#include "test_support.hpp"

#include "solid/render_settings.hpp"

#include <limits>
#include <string>
#include <vector>

namespace {

using solid::OptionError;
using solid::OptionType;
using solid::OptionValue;

class RenderSettingsTest : public ::testing::Test {
protected:
    std::unique_ptr<solid::Engine> engine_ = solid::Engine::createHeadless();
    solid::RenderSettings& settings_ = engine_->settings();
};

TEST_F(RenderSettingsTest, SolidPresetsAreNotOverrides) {
    EXPECT_TRUE(settings_.toneMapping());
    EXPECT_EQ(settings_.antialiasing(), solid::Antialiasing::Fxaa);
    EXPECT_FALSE(settings_.grid());
    EXPECT_TRUE(engine_->sceneModel().options.empty());
}

TEST_F(RenderSettingsTest, TypedValuesRoundTrip) {
    settings_.setHdriFile("/somewhere/sky é.hdr");
    EXPECT_EQ(settings_.hdriFile(), std::filesystem::path{"/somewhere/sky é.hdr"});
    settings_.setHdriFile(std::nullopt);
    EXPECT_FALSE(settings_.hdriFile());
    settings_.setHdriAmbient(true);
    EXPECT_TRUE(settings_.hdriAmbient());
    for (const auto mode :
         {solid::Skybox::Enabled, solid::Skybox::Blurred, solid::Skybox::Disabled}) {
        settings_.setSkybox(mode);
        EXPECT_EQ(settings_.skybox(), mode);
    }
    settings_.setBackgroundColor({0.25, 0.5, 0.75});
    EXPECT_EQ(settings_.backgroundColor(), (solid::Color{0.25, 0.5, 0.75}));
    settings_.setLightIntensity(2.5);
    EXPECT_DOUBLE_EQ(settings_.lightIntensity(), 2.5);
    settings_.setToneMapping(false);
    EXPECT_FALSE(settings_.toneMapping());
    settings_.setAntialiasing(solid::Antialiasing::Taa);
    EXPECT_EQ(settings_.antialiasing(), solid::Antialiasing::Taa);
    settings_.setAmbientOcclusion(true);
    EXPECT_TRUE(settings_.ambientOcclusion());
    settings_.setGrid(true);
    EXPECT_TRUE(settings_.grid());
    EXPECT_FALSE(settings_.edges());
    settings_.setEdges(true);
    EXPECT_EQ(settings_.edges(), std::optional<bool>{true});
    settings_.setEdges(std::nullopt);
    EXPECT_FALSE(settings_.edges());
    settings_.setUpDirection({0.0, 0.0, 1.0});
    EXPECT_EQ(settings_.upDirection(), (solid::Vec3{0.0, 0.0, 1.0}));
}

TEST_F(RenderSettingsTest, GenericBridgeAndUnsetOptionals) {
    EXPECT_FALSE(settings_.get("render.hdri.file"));
    EXPECT_FALSE(settings_.getString("render.hdri.file"));
    EXPECT_NO_THROW(settings_.set("render.hdri.file", std::nullopt));

    settings_.set("render.hdri.file", OptionValue{std::string{"/a.hdr"}});
    EXPECT_EQ(settings_.get("render.hdri.file"), OptionValue{std::string{"/a.hdr"}});
    EXPECT_TRUE(engine_->sceneModel().options.contains("render.hdri.file"));
    settings_.set("render.hdri.file", std::nullopt);
    EXPECT_FALSE(settings_.get("render.hdri.file"));
    EXPECT_FALSE(engine_->sceneModel().options.contains("render.hdri.file"));

    settings_.set("render.light.intensity", OptionValue{3});
    EXPECT_EQ(settings_.get("render.light.intensity"), OptionValue{3.0});
    settings_.set("render.background.color", OptionValue{std::vector<int>{1, 0, 0}});
    EXPECT_EQ(settings_.backgroundColor(), (solid::Color{1.0, 0.0, 0.0}));

    settings_.setString("render.background.color", "#00ff00");
    EXPECT_EQ(settings_.backgroundColor(), (solid::Color{0.0, 1.0, 0.0}));
    EXPECT_EQ(settings_.getString("render.background.color"), "#00ff00");
    settings_.setString("scene.up_direction", "+Z");
    EXPECT_EQ(settings_.getString("scene.up_direction"), "+Z");
}

TEST_F(RenderSettingsTest, AnEmptyListCanBeSetOnAnIntegerListOption) {
    // Converters from Python or QML cannot tell what an empty list holds: it arrives as an
    // empty list of numbers, which is also a valid list of integers.
    const OptionValue two{std::vector<int>{0, 1}};
    const OptionValue none{std::vector<int>{}};
    settings_.set("scene.animation.indices", two);
    EXPECT_EQ(settings_.get("scene.animation.indices"), two);
    EXPECT_NO_THROW(settings_.set("scene.animation.indices", OptionValue{std::vector<double>{}}));
    EXPECT_EQ(settings_.get("scene.animation.indices"), none);
    // Only the empty list is concerned.
    EXPECT_THROW(settings_.set("scene.animation.indices", OptionValue{std::vector<double>{1.5}}),
                 OptionError);
}

TEST_F(RenderSettingsTest, RejectsInvalidValuesWithoutChangingThem) {
    EXPECT_THROW(settings_.set("render.background.skybox", OptionValue{std::string{"nope"}}),
                 OptionError);
    EXPECT_THROW(settings_.setString("render.background.skybox", "nope"), OptionError);
    EXPECT_EQ(settings_.skybox(), solid::Skybox::Disabled);
    EXPECT_THROW(settings_.set("render.light.intensity", OptionValue{std::string{"2"}}),
                 OptionError);
    EXPECT_THROW(settings_.setString("render.light.intensity", "bright"), OptionError);
    EXPECT_THROW(settings_.set("render.light.intensity",
                               OptionValue{std::numeric_limits<double>::quiet_NaN()}),
                 OptionError);
    EXPECT_THROW(settings_.setLightIntensity(-1.0), OptionError);
    EXPECT_THROW(
        settings_.set("render.background.color", OptionValue{std::vector<double>{1.0, 0.0}}),
        OptionError);
    EXPECT_THROW(settings_.setUpDirection({0.0, 0.0, 0.0}), OptionError);
    EXPECT_THROW(settings_.set("render.light.intensity", std::nullopt), OptionError);
    EXPECT_DOUBLE_EQ(settings_.lightIntensity(), 1.0);
    EXPECT_TRUE(engine_->sceneModel().options.empty());
}

TEST_F(RenderSettingsTest, UnknownNamesSuggestTheClosestOption) {
    try {
        static_cast<void>(settings_.get("render.grid.enabel"));
        FAIL() << "expected OptionError";
    } catch (const OptionError& error) {
        EXPECT_NE(std::string{error.what()}.find("render.grid.enable"), std::string::npos)
            << error.what();
    }
    EXPECT_THROW(settings_.set("no.such.option", OptionValue{true}), OptionError);
    EXPECT_THROW(settings_.setString("no.such.option", "1"), OptionError);
    EXPECT_THROW(static_cast<void>(settings_.getString("no.such.option")), OptionError);
    EXPECT_THROW(static_cast<void>(settings_.describe("no.such.option")), OptionError);
}

TEST_F(RenderSettingsTest, DescribesDomains) {
    const auto intensity = settings_.describe("render.light.intensity");
    EXPECT_EQ(intensity.type, OptionType::Double);
    EXPECT_FALSE(intensity.optional);
    ASSERT_TRUE(intensity.range);
    // NOLINTNEXTLINE(bugprone-unchecked-optional-access): checked by the ASSERT above
    EXPECT_EQ(intensity.range->maximum, OptionValue{5.0});
    EXPECT_FALSE(intensity.enumeration);

    const auto skybox = settings_.describe("render.background.skybox");
    ASSERT_TRUE(skybox.enumeration);
    // NOLINTNEXTLINE(bugprone-unchecked-optional-access): checked by the ASSERT above
    EXPECT_EQ(skybox.enumeration->size(), 3U);

    EXPECT_TRUE(settings_.describe("scene.camera.index").index);
    const auto hdri = settings_.describe("render.hdri.file");
    EXPECT_TRUE(hdri.optional);
    EXPECT_EQ(hdri.type, OptionType::Path);
    EXPECT_FALSE(hdri.range || hdri.enumeration || hdri.index);
}

TEST_F(RenderSettingsTest, EveryValueSurvivesAGenericRoundTrip) {
    const auto names = solid::RenderSettings::names();
    EXPECT_GT(names.size(), 50U);
    for (const std::string& name : names) {
        if (const auto value = settings_.get(name)) {
            EXPECT_NO_THROW(settings_.set(name, value)) << name;
            EXPECT_EQ(settings_.get(name), value) << name;
        }
    }
}

TEST_F(RenderSettingsTest, LightsHaveStableIdentifiers) {
    solid::LightState red;
    red.color = {1.0, 0.0, 0.0};
    solid::LightState blue;
    blue.color = {0.0, 0.0, 1.0};

    const auto first = settings_.addLight(red);
    const auto second = settings_.addLight(blue);
    EXPECT_NE(first, 0U);
    EXPECT_NE(first, second);
    settings_.removeLight(first);
    EXPECT_EQ(settings_.lightCount(), 1U);
    EXPECT_EQ(settings_.lights().front().id, second);
    EXPECT_NE(settings_.addLight(red), first) << "identifiers are not reused";

    settings_.updateLight(second, red);
    EXPECT_EQ(engine_->sceneModel().lights.front().state, red);
    EXPECT_THROW(settings_.updateLight(first, red), solid::Error);
    EXPECT_THROW(settings_.removeLight(first), solid::Error);
    EXPECT_THROW(settings_.addLight(red, second), solid::Error);
    EXPECT_THROW(settings_.addLight(red, 0U), solid::Error);
    solid::LightState invalid;
    invalid.intensity = -1.0;
    EXPECT_THROW(settings_.addLight(invalid), OptionError);

    settings_.removeAllLights();
    EXPECT_EQ(settings_.lightCount(), 0U);
    EXPECT_TRUE(engine_->sceneModel().lights.empty());
}

TEST_F(RenderSettingsTest, HeadlessEngineHasNoWindowOperations) {
    EXPECT_TRUE(engine_->isHeadless());
    EXPECT_THROW(static_cast<void>(engine_->camera()), solid::Error);
    EXPECT_THROW(engine_->render(), solid::Error);
    EXPECT_THROW(engine_->resize(10, 10), solid::Error);
    EXPECT_THROW(static_cast<void>(engine_->snapshot()), solid::Error);
    // The projection is only an option here.
    EXPECT_NO_THROW(settings_.set("scene.camera.orthographic", OptionValue{true}));
    EXPECT_NO_THROW(settings_.set("scene.camera.orthographic", std::nullopt));
}

TEST(EngineFactory, ExternalEngineNeedsACurrentContext) {
    EXPECT_THROW(static_cast<void>(solid::Engine::createExternal()), solid::ContextError);
    EXPECT_THROW(static_cast<void>(solid::Engine::createExternal(solid::GlBackend::EGL)),
                 solid::ContextError);
    EXPECT_THROW(static_cast<void>(solid::Engine::createExternal(solid::GlBackend::GLX)),
                 solid::ContextError);
}

} // namespace
