#include "test_support.hpp"

#include <string>

namespace {

using solid::LoadErrorKind;
using solid::test::dataFile;
using solid::test::TempDir;

class EngineOpenTest : public ::testing::Test {
protected:
    void expectError(const std::filesystem::path& path, LoadErrorKind kind) {
        const auto result = engine_->open(path);
        ASSERT_FALSE(result.has_value()) << path;
        EXPECT_EQ(result.error().kind, kind) << path << ": " << solid::toString(result.error().kind)
                                             << " " << result.error().message;
        EXPECT_FALSE(result.error().message.empty());
    }

    std::unique_ptr<solid::Engine> engine_ = solid::Engine::createHeadless();
    TempDir directory_;
};

TEST_F(EngineOpenTest, ReportsModelInformation) {
    const auto result = engine_->open(dataFile("asym.obj"));
    ASSERT_TRUE(result) << result.error().message;
    EXPECT_EQ(result->path, dataFile("asym.obj"));
    EXPECT_EQ(result->numberOfFiles, 1);
    EXPECT_EQ(result->numberOfPoints, 6);
    EXPECT_EQ(result->numberOfCells, 2);
    EXPECT_EQ(engine_->modelInfo(), *result);
    EXPECT_EQ(engine_->sceneModel().modelPath, dataFile("asym.obj"));
}

TEST_F(EngineOpenTest, ReplacesAndReloadsModels) {
    ASSERT_TRUE(engine_->open(dataFile("asym.obj")));
    const auto cube = engine_->open(dataFile("cube.obj"));
    ASSERT_TRUE(cube);
    EXPECT_EQ(cube->numberOfFiles, 1);
    EXPECT_EQ(cube->numberOfCells, 6);
    const auto again = engine_->open(dataFile("cube.obj"));
    ASSERT_TRUE(again);
    EXPECT_EQ(*again, *cube);
}

TEST_F(EngineOpenTest, ReportsEveryErrorKindWithoutAPreviousModel) {
    expectError(dataFile("does-not-exist.obj"), LoadErrorKind::NotFound);
    expectError(directory_.path(), LoadErrorKind::NotFound);
    expectError({}, LoadErrorKind::NotFound);
    expectError(directory_.touch("file.unknownext"), LoadErrorKind::UnsupportedFormat);
    expectError(dataFile("broken.glb"), LoadErrorKind::UnsupportedContent);
    expectError(dataFile("broken.obj"), LoadErrorKind::UnsupportedContent);
    expectError(dataFile("truncated.ply"), LoadErrorKind::ReaderFailed);
    EXPECT_FALSE(engine_->modelInfo());
    EXPECT_FALSE(engine_->sceneModel().modelPath);
}

TEST_F(EngineOpenTest, AFailedOpenKeepsThePreviousModel) {
    const auto original = engine_->open(dataFile("asym.obj"));
    ASSERT_TRUE(original);
    const auto light = engine_->settings().addLight({});

    expectError(dataFile("does-not-exist.obj"), LoadErrorKind::NotFound);
    expectError(directory_.touch("file.unknownext"), LoadErrorKind::UnsupportedFormat);
    expectError(dataFile("broken.glb"), LoadErrorKind::UnsupportedContent);
    // This one fails inside f3d, which clears the scene: libsolid reloads the model.
    expectError(dataFile("truncated.ply"), LoadErrorKind::ReaderFailed);

    EXPECT_EQ(engine_->modelInfo(), *original);
    ASSERT_EQ(engine_->sceneModel().lights.size(), 1U);
    EXPECT_EQ(engine_->sceneModel().lights.front().id, light);
}

TEST_F(EngineOpenTest, ReportsModelClearedWhenThePreviousModelVanished) {
    const auto file = directory_.copy("asym.obj", "vanishing.obj");
    ASSERT_TRUE(engine_->open(file));
    std::filesystem::remove(file);
    expectError(dataFile("truncated.ply"), LoadErrorKind::ModelCleared);
    EXPECT_FALSE(engine_->modelInfo());
    EXPECT_TRUE(engine_->open(dataFile("cube.obj")));
}

TEST_F(EngineOpenTest, RestoreReplacesTheWholeState) {
    solid::SceneModel model;
    model.modelPath = dataFile("cube.obj");
    model.options.emplace("render.grid.enable", true);
    model.options.emplace("render.effect.tone_mapping", false);
    model.lights.push_back({7U, solid::LightState{}});

    engine_->settings().setAmbientOcclusion(true);
    engine_->settings().setHdriFile("/a.hdr");
    engine_->settings().addLight({});
    ASSERT_TRUE(engine_->restore(model));
    EXPECT_EQ(engine_->sceneModel(), model);
    EXPECT_FALSE(engine_->settings().ambientOcclusion());
    EXPECT_FALSE(engine_->settings().hdriFile());
    EXPECT_EQ(engine_->settings().addLight({}), 8U);

    // Restoring an empty scene goes back to the presets.
    ASSERT_TRUE(engine_->restore({}));
    EXPECT_EQ(engine_->sceneModel(), solid::SceneModel{});
    EXPECT_TRUE(engine_->settings().toneMapping());
}

TEST_F(EngineOpenTest, RestoreKeepsSettingsWhenTheFileVanished) {
    solid::SceneModel model;
    model.modelPath = directory_.path() / "gone.obj";
    model.options.emplace("render.grid.enable", true);
    model.options.emplace("no.such.option", true); // skipped with a warning
    model.lights.push_back({3U, solid::LightState{}});

    const auto result = engine_->restore(model);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.error().kind, LoadErrorKind::NotFound);
    EXPECT_TRUE(engine_->settings().grid());
    EXPECT_EQ(engine_->settings().lights(), model.lights);
    EXPECT_FALSE(engine_->modelInfo());
}

} // namespace
