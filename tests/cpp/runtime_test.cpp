#include "test_support.hpp"

#include "solid/runtime.hpp"

#include <algorithm>

namespace {

using solid::Runtime;

TEST(Runtime, InitializationIsIdempotent) {
    Runtime::initialize();
    EXPECT_NO_THROW(Runtime::initialize({{"/does/not/exist"}, solid::LogLevel::Debug}));
    EXPECT_TRUE(Runtime::isInitialized());
    EXPECT_TRUE(Runtime::failedPlugins().empty());
}

TEST(Runtime, ListsFormats) {
    const auto& formats = Runtime::supportedFormats();
    ASSERT_FALSE(formats.empty());
    EXPECT_EQ(&formats, &Runtime::supportedFormats()) << "cached";
    const bool hasGlb = std::ranges::any_of(formats, [](const solid::FormatInfo& format) {
        return std::ranges::find(format.extensions, "glb") != format.extensions.end() &&
               !format.mimeTypes.empty();
    });
    EXPECT_TRUE(hasGlb);
}

TEST(Runtime, MatchesFileNamesBySuffix) {
    EXPECT_TRUE(Runtime::isSupportedFileName("model.obj"));
    EXPECT_TRUE(Runtime::isSupportedFileName("archive.v2.final.GlB"));
    EXPECT_FALSE(Runtime::isSupportedFileName("model.obj.bak"));
    EXPECT_FALSE(Runtime::isSupportedFileName("obj"));
    EXPECT_FALSE(Runtime::isSupportedFileName(".obj"));
    EXPECT_FALSE(Runtime::isSupportedFileName("modelobj"));
    EXPECT_FALSE(Runtime::isSupportedFileName(""));
    EXPECT_TRUE(Runtime::isSupportedFileName("texture.png"));
    EXPECT_FALSE(Runtime::isNavigableFileName("texture.PNG"));
    EXPECT_TRUE(Runtime::isNavigableFileName("model.stl"));
}

TEST(Runtime, ReportsLibraryVersions) {
    const solid::LibraryInfo info = Runtime::libraryInfo();
    EXPECT_FALSE(info.solidVersion.empty());
    EXPECT_TRUE(info.f3dVersion.starts_with("4."));
    EXPECT_FALSE(info.vtkVersion.empty());
    EXPECT_NE(std::ranges::find(info.plugins, "native"), info.plugins.end());
}

} // namespace
