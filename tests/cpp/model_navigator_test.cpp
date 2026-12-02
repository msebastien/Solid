#include "test_support.hpp"

#include "solid/model_navigator.hpp"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <string>
#include <system_error>
#include <utility>
#include <vector>

#include <unistd.h>

namespace {

using solid::ModelNavigator;
using solid::naturalLess;
using solid::test::ScopedPermissions;
using solid::test::TempDir;

ModelNavigator::Filter objOrCompound() {
    return
        [](std::string_view name) { return name.ends_with(".obj") || name.ends_with(".nii.gz"); };
}

std::string name(const std::optional<std::filesystem::path>& path) {
    return path ? path->filename().string() : std::string{"<none>"};
}

TEST(NaturalSort, IsNumericAwareAndCaseInsensitive) {
    std::vector<std::string> names{"m10.obj",
                                   "M2.obj",
                                   "m1.obj",
                                   "a.obj",
                                   "B.obj",
                                   "m02.obj",
                                   "m100000000000000000000000.obj"};
    std::ranges::sort(names,
                      [](const auto& lhs, const auto& rhs) { return naturalLess(lhs, rhs); });
    const std::vector<std::string> expected{"a.obj",
                                            "B.obj",
                                            "m1.obj",
                                            "M2.obj",
                                            "m02.obj",
                                            "m10.obj",
                                            "m100000000000000000000000.obj"};
    EXPECT_EQ(names, expected);
    EXPECT_FALSE(naturalLess("same", "same"));
    EXPECT_NE(naturalLess("A", "a"), naturalLess("a", "A"));
}

TEST(ModelNavigator, SortsFiltersAndWrapsAround) {
    const TempDir directory;
    const auto first = directory.touch("model1.obj");
    directory.touch("model10.obj");
    directory.touch("Model2.obj");
    directory.touch("notes.txt");
    directory.touch(".hidden.obj");
    std::filesystem::create_directory(directory.path() / "folder.obj");

    ModelNavigator navigator{objOrCompound()};
    navigator.setCurrent(first);
    EXPECT_EQ(navigator.count(), 3U);
    EXPECT_EQ(navigator.index(), 0U);
    EXPECT_EQ(name(navigator.next()), "Model2.obj");
    EXPECT_EQ(name(navigator.next()), "model10.obj");
    EXPECT_EQ(navigator.index(), 2U);
    EXPECT_EQ(name(navigator.next()), "model1.obj");
    EXPECT_EQ(name(navigator.previous()), "model10.obj");
    EXPECT_EQ(name(navigator.current()), "model10.obj");
}

TEST(ModelNavigator, HandlesCompoundExtensionsAndPinsTheOpenedFile) {
    const TempDir directory;
    directory.touch("brain.nii.gz");
    directory.touch("archive.gz");
    const auto odd = directory.touch("opened.weird");
    directory.touch("zz.obj");

    ModelNavigator navigator{objOrCompound()};
    navigator.setCurrent(odd);
    EXPECT_EQ(navigator.count(), 3U);
    EXPECT_EQ(name(navigator.current()), "opened.weird");
    EXPECT_EQ(name(navigator.next()), "zz.obj");
    EXPECT_EQ(name(navigator.next()), "brain.nii.gz");
    EXPECT_EQ(name(navigator.next()), "opened.weird");
}

TEST(ModelNavigator, DeletedCurrentFileGivesWayToItsNeighbor) {
    const TempDir directory;
    directory.touch("a.obj");
    const auto second = directory.touch("b.obj");
    const auto third = directory.touch("c.obj");
    directory.touch("d.obj");
    ModelNavigator navigator{objOrCompound()};

    navigator.setCurrent(second);
    std::filesystem::remove(second);
    navigator.refresh();
    EXPECT_EQ(name(navigator.current()), "c.obj");
    EXPECT_EQ(navigator.count(), 3U);

    std::filesystem::remove(third);
    EXPECT_EQ(name(navigator.next()), "d.obj") << "the successor must not be skipped";

    directory.touch("b.obj");
    navigator.setCurrent(directory.path() / "b.obj");
    std::filesystem::remove(directory.path() / "b.obj");
    EXPECT_EQ(name(navigator.previous()), "a.obj");

    navigator.setCurrent(directory.path() / "d.obj");
    std::filesystem::remove(directory.path() / "d.obj");
    navigator.refresh();
    EXPECT_EQ(name(navigator.current()), "a.obj") << "last file deleted: take the previous";
}

TEST(ModelNavigator, EmptyOrMissingDirectory) {
    const TempDir directory;
    ModelNavigator navigator{objOrCompound()};
    EXPECT_FALSE(navigator.current());
    EXPECT_FALSE(navigator.next());
    EXPECT_FALSE(navigator.previous());

    navigator.setCurrent(directory.path() / "missing.obj");
    EXPECT_EQ(navigator.count(), 0U);
    EXPECT_EQ(navigator.index(), 0U);
    // A requested file stays current whether or not it exists (it is just not listed).
    EXPECT_EQ(name(navigator.current()), "missing.obj");
    EXPECT_FALSE(navigator.next());
    EXPECT_FALSE(navigator.previous());

    EXPECT_NO_THROW(navigator.setCurrent(directory.path() / "no" / "such" / "file.obj"));
    EXPECT_EQ(navigator.count(), 0U);
}

TEST(ModelNavigator, AMissingRequestedFileStaysCurrentAndKeepsItsNeighbors) {
    const TempDir directory;
    directory.touch("a.obj");
    directory.touch("c.obj");
    ModelNavigator navigator{objOrCompound()};

    navigator.setCurrent(directory.path() / "b.obj");
    EXPECT_EQ(name(navigator.current()), "b.obj") << "the requested file, not its neighbor";
    EXPECT_EQ(navigator.count(), 2U) << "b.obj does not exist: it is not listed";
    EXPECT_EQ(navigator.index(), 1U) << "where it would be";
    EXPECT_EQ(name(navigator.next()), "c.obj") << "c.obj must not be skipped";

    navigator.setCurrent(directory.path() / "b.obj");
    EXPECT_EQ(name(navigator.previous()), "a.obj");

    navigator.setCurrent(directory.path() / "zz.obj");
    EXPECT_EQ(name(navigator.current()), "zz.obj");
    EXPECT_EQ(navigator.index(), 1U) << "clamped to the last listed file";
    EXPECT_EQ(name(navigator.next()), "a.obj");
}

TEST(ModelNavigator, ADirectoryThatCannotBeListedStillHoldsTheCurrentFile) {
    if (geteuid() == 0) {
        GTEST_SKIP() << "root ignores directory permissions";
    }
    const TempDir directory;
    const auto file = directory.touch("only.obj");
    ModelNavigator navigator{objOrCompound()};
    // Traversable (x) and writable but not listable (no r): the file can be opened by name.
    const ScopedPermissions restricted{directory.path(), std::filesystem::perms::owner_write |
                                                             std::filesystem::perms::owner_exec};
    if (!ScopedPermissions::cannotList(directory.path())) {
        GTEST_SKIP() << "this filesystem still lists a directory without read permission";
    }

    navigator.setCurrent(file);
    EXPECT_EQ(name(navigator.current()), "only.obj");
    EXPECT_EQ(navigator.count(), 1U);
    EXPECT_EQ(navigator.index(), 0U);
    const auto error = navigator.takeScanError();
    ASSERT_TRUE(error.has_value()) << "an incomplete listing must be reported";
    EXPECT_EQ(error.value_or(std::error_code{}), std::errc::permission_denied);
    EXPECT_FALSE(navigator.takeScanError()) << "reported once";
    EXPECT_EQ(name(navigator.next()), "only.obj");
}

TEST(ModelNavigator, IndexOfMatchesTheWholePath) {
    const TempDir directory;
    const TempDir other;
    directory.touch("a.obj");
    const auto second = directory.touch("b.obj");
    other.touch("b.obj");
    ModelNavigator navigator{objOrCompound()};
    navigator.setCurrent(second);
    EXPECT_EQ(navigator.indexOf(second), 1U);
    EXPECT_FALSE(navigator.indexOf(other.path() / "b.obj")) << "same name, another directory";
    EXPECT_FALSE(navigator.indexOf(directory.path() / "zz.obj"));
}

TEST(ModelNavigator, ScanErrorsAreTakenOnce) {
    const TempDir directory;
    const auto file = directory.touch("a.obj");
    ModelNavigator navigator{objOrCompound()};
    navigator.setCurrent(file);
    EXPECT_FALSE(navigator.takeScanError());
    navigator.setCurrent(directory.path() / "no" / "such" / "file.obj");
    const auto error = navigator.takeScanError();
    ASSERT_TRUE(error.has_value()) << "the scan did fail: the caller decides what to report";
    EXPECT_EQ(error.value_or(std::error_code{}), std::errc::no_such_file_or_directory);
}

TEST(ModelNavigator, NavigatingReusesTheListingOfAnUnchangedDirectory) {
    const TempDir directory;
    directory.touch("a.obj");
    directory.touch("b.obj");
    directory.touch("c.obj");
    // An old modification time: a directory touched during the last seconds is always
    // listed again, because its time stamp cannot tell two changes apart.
    const auto stamp = std::chrono::file_clock::now() - std::chrono::hours{1};
    std::filesystem::last_write_time(directory.path(), stamp);

    std::atomic<int> calls{0};
    ModelNavigator navigator{[&calls](std::string_view fileName) {
        ++calls;
        return fileName.ends_with(".obj");
    }};
    navigator.setCurrent(directory.path() / "a.obj");
    const int listed = calls.load();
    EXPECT_EQ(listed, 2) << "b.obj and c.obj; the pinned a.obj needs no filter";

    EXPECT_EQ(name(navigator.next()), "b.obj");
    EXPECT_EQ(name(navigator.next()), "c.obj");
    EXPECT_EQ(name(navigator.previous()), "b.obj");
    EXPECT_EQ(calls.load(), listed) << "next() and previous() must not list the directory again";

    directory.touch("bb.obj");
    EXPECT_EQ(name(navigator.next()), "bb.obj") << "a changed directory is listed again";
    EXPECT_EQ(navigator.count(), 4U);
    EXPECT_GT(calls.load(), listed);

    const int before = calls.load();
    navigator.refresh();
    EXPECT_GT(calls.load(), before) << "refresh() always lists the directory";
}

TEST(ModelNavigator, DefaultFilterSkipsTextures) {
    const TempDir directory;
    const auto model = directory.touch("model.OBJ");
    directory.touch("texture.png");
    directory.touch("environment.hdr");
    directory.touch("other.glb");
    ModelNavigator navigator;
    navigator.setCurrent(model);
    EXPECT_EQ(navigator.count(), 2U);
}

} // namespace
