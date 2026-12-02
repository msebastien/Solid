#include "conversions.hpp"

#include <gtest/gtest.h>

#include <QtCore/QJsonObject>
#include <QtCore/QUrl>
#include <QtQml/QJSEngine>
#include <QtQml/QJSValue>
#include <cstdint>
#include <limits>
#include <string>
#include <type_traits>
#include <variant>
#include <vector>

namespace {

using solid::OptionValue;
using solid::qt::toLightState;
using solid::qt::toOptionValue;

/// The value held by a successful conversion, which must hold a value.
const OptionValue& valueOf(const solid::qt::OptionResult& result) {
    EXPECT_TRUE(result.has_value());
    EXPECT_TRUE(result->has_value());
    return **result; // NOLINT(bugprone-unchecked-optional-access): checked just above
}

template <typename T> bool holds(const solid::qt::OptionResult& result) {
    return result && *result && std::holds_alternative<T>(**result);
}

TEST(OptionConversion, InvalidAndNullUnsetTheOption) {
    for (const QVariant& value : {QVariant{}, QVariant::fromValue(nullptr)}) {
        const auto result = toOptionValue(value);
        ASSERT_TRUE(result.has_value());
        EXPECT_FALSE(result->has_value());
    }
}

TEST(OptionConversion, BoolIsTestedBeforeInt) {
    const auto result = toOptionValue(QVariant{true});
    ASSERT_TRUE(holds<bool>(result));
    EXPECT_TRUE(std::get<bool>(valueOf(result)));
    EXPECT_TRUE(holds<bool>(toOptionValue(QVariant{false})));
    EXPECT_FALSE(std::get<bool>(valueOf(toOptionValue(QVariant{false}))));
}

TEST(OptionConversion, IntegersThatFitAreIntsOthersBecomeDoubles) {
    EXPECT_EQ(std::get<int>(valueOf(toOptionValue(QVariant{42}))), 42);
    EXPECT_EQ(std::get<int>(valueOf(toOptionValue(QVariant{static_cast<short>(-7)}))), -7);
    EXPECT_EQ(std::get<int>(valueOf(toOptionValue(QVariant{7U}))), 7);
    const qlonglong big = static_cast<qlonglong>(std::numeric_limits<int>::max()) + 1;
    ASSERT_TRUE(holds<double>(toOptionValue(QVariant{big})));
    EXPECT_DOUBLE_EQ(std::get<double>(valueOf(toOptionValue(QVariant{big}))),
                     static_cast<double>(big));
    const qulonglong huge = std::numeric_limits<qulonglong>::max();
    ASSERT_TRUE(holds<double>(toOptionValue(QVariant{huge})));
}

TEST(OptionConversion, FloatingPointNeverBecomesAnInteger) {
    const auto result = toOptionValue(QVariant{2.0});
    ASSERT_TRUE(holds<double>(result));
    EXPECT_DOUBLE_EQ(std::get<double>(valueOf(result)), 2.0);
    ASSERT_TRUE(holds<double>(toOptionValue(QVariant{1.5F})));
}

TEST(OptionConversion, StringsAndUrls) {
    EXPECT_EQ(std::get<std::string>(valueOf(toOptionValue(QVariant{QStringLiteral("#ff00ff")}))),
              "#ff00ff");
    EXPECT_EQ(std::get<std::string>(valueOf(toOptionValue(QVariant{QStringLiteral("é")}))),
              "\xC3\xA9");
    EXPECT_EQ(std::get<std::string>(valueOf(
                  toOptionValue(QVariant{QUrl::fromLocalFile(QStringLiteral("/a/b.hdr"))}))),
              "/a/b.hdr");
}

TEST(OptionConversion, ListsAreIntegersOnlyIfEveryElementIsAnInteger) {
    const auto ints = toOptionValue(QVariantList{1, 2, 3});
    ASSERT_TRUE(holds<std::vector<int>>(ints));
    EXPECT_EQ(std::get<std::vector<int>>(valueOf(ints)), (std::vector<int>{1, 2, 3}));

    const auto mixed = toOptionValue(QVariantList{1, 0.5, 3});
    ASSERT_TRUE(holds<std::vector<double>>(mixed));
    EXPECT_EQ(std::get<std::vector<double>>(valueOf(mixed)), (std::vector<double>{1.0, 0.5, 3.0}));

    const auto doubles = toOptionValue(QVariantList{0.1, 0.2, 0.4});
    ASSERT_TRUE(holds<std::vector<double>>(doubles));

    const auto empty = toOptionValue(QVariantList{});
    ASSERT_TRUE(holds<std::vector<double>>(empty));
    EXPECT_TRUE(std::get<std::vector<double>>(valueOf(empty)).empty());

    const qlonglong big = static_cast<qlonglong>(std::numeric_limits<int>::max()) + 1;
    ASSERT_TRUE(holds<std::vector<double>>(toOptionValue(QVariantList{1, big})));
}

TEST(OptionConversion, UnsupportedValuesAreErrors) {
    EXPECT_FALSE(toOptionValue(QVariantList{true, false}).has_value());
    EXPECT_FALSE(toOptionValue(QVariantList{QStringLiteral("a")}).has_value());
    EXPECT_FALSE(toOptionValue(QVariantList{QVariantList{1}}).has_value());
    EXPECT_FALSE(toOptionValue(QVariantMap{{QStringLiteral("a"), 1}}).has_value());
    const auto error = toOptionValue(QVariantMap{});
    ASSERT_FALSE(error.has_value());
    EXPECT_FALSE(error.error().isEmpty());
}

TEST(OptionConversion, JavaScriptValuesArriveConverted) {
    QJSEngine engine;
    EXPECT_TRUE(holds<bool>(toOptionValue(QVariant::fromValue(engine.evaluate("true")))));
    EXPECT_TRUE(holds<int>(toOptionValue(QVariant::fromValue(engine.evaluate("3")))));
    EXPECT_TRUE(holds<double>(toOptionValue(QVariant::fromValue(engine.evaluate("2.5")))));
    EXPECT_TRUE(holds<std::string>(toOptionValue(QVariant::fromValue(engine.evaluate("'x'")))));
    EXPECT_TRUE(
        holds<std::vector<int>>(toOptionValue(QVariant::fromValue(engine.evaluate("[1,2]")))));
    const auto unset = toOptionValue(QVariant::fromValue(engine.evaluate("null")));
    ASSERT_TRUE(unset.has_value());
    EXPECT_FALSE(unset->has_value());
    const auto undefined = toOptionValue(QVariant::fromValue(engine.evaluate("undefined")));
    ASSERT_TRUE(undefined.has_value());
    EXPECT_FALSE(undefined->has_value());
}

TEST(LightConversion, DefaultsApplyToMissingKeys) {
    const auto light = toLightState({});
    ASSERT_TRUE(light.has_value());
    EXPECT_EQ(*light, solid::LightState{});
}

TEST(LightConversion, AllKeys) {
    const auto light = toLightState({{"type", QStringLiteral("camerALight")},
                                     {"position", QVariantList{1, 2, 3.5}},
                                     {"direction", QVariantList{0, 0, -1}},
                                     {"color", QVariantList{1.0, 0.5, 0.25}},
                                     {"positional", true},
                                     {"enabled", false},
                                     {"intensity", 2}});
    ASSERT_TRUE(light.has_value()) << light.error().toStdString();
    EXPECT_EQ(light->type, solid::LightType::CameraLight);
    EXPECT_EQ(light->position, (solid::Vec3{1, 2, 3.5}));
    EXPECT_EQ(light->direction, (solid::Vec3{0, 0, -1}));
    EXPECT_EQ(light->color, (solid::Color{1.0, 0.5, 0.25}));
    EXPECT_TRUE(light->positional);
    EXPECT_FALSE(light->enabled);
    EXPECT_DOUBLE_EQ(light->intensity, 2.0);
    const auto byNumber = toLightState({{"type", 0}});
    ASSERT_TRUE(byNumber.has_value());
    EXPECT_EQ(byNumber->type, solid::LightType::Headlight);
}

TEST(LightConversion, InvalidMapsAreErrors) {
    EXPECT_FALSE(toLightState({{"colour", QVariantList{1, 1, 1}}}).has_value());
    EXPECT_FALSE(toLightState({{"color", QVariantList{1, 1}}}).has_value());
    EXPECT_FALSE(toLightState({{"color", QVariantList{1, 1, QStringLiteral("x")}}}).has_value());
    EXPECT_FALSE(toLightState({{"color", 3}}).has_value());
    EXPECT_FALSE(toLightState({{"positional", 1}}).has_value());
    EXPECT_FALSE(toLightState({{"intensity", QStringLiteral("high")}}).has_value());
    EXPECT_FALSE(toLightState({{"type", 3}}).has_value());
    EXPECT_FALSE(toLightState({{"type", QStringLiteral("Sun")}}).has_value());
}

TEST(PathConversion, FileUrlsAndPlainPaths) {
    EXPECT_EQ(solid::qt::toPath(QStringLiteral("file:///tmp/a%20b.obj")),
              std::filesystem::path{"/tmp/a b.obj"});
    EXPECT_EQ(solid::qt::toPath(QStringLiteral("/tmp/a b.obj")),
              std::filesystem::path{"/tmp/a b.obj"});
    EXPECT_EQ(solid::qt::toPath(QStringLiteral("rel/x.obj")), std::filesystem::path{"rel/x.obj"});
    EXPECT_TRUE(solid::qt::toPath({}).empty());
    EXPECT_EQ(solid::qt::toQString(std::filesystem::path{"/tmp/x.obj"}),
              QStringLiteral("/tmp/x.obj"));
}

TEST(ModelInfoConversion, KeysAndValues) {
    solid::ModelInfo info;
    info.path = "/tmp/m.obj";
    info.numberOfFiles = 1;
    info.numberOfActors = 2;
    info.numberOfPoints = 3'000'000'000;
    info.numberOfCells = 4;
    const QVariantMap map = solid::qt::toVariantMap(info);
    EXPECT_EQ(map.value("path").toString(), QStringLiteral("/tmp/m.obj"));
    EXPECT_EQ(map.value("numberOfFiles").toInt(), 1);
    EXPECT_EQ(map.value("numberOfActors").toInt(), 2);
    EXPECT_EQ(map.value("numberOfPoints").toLongLong(), 3'000'000'000);
    EXPECT_EQ(map.value("numberOfCells").toLongLong(), 4);
    EXPECT_EQ(map.size(), 5);
}

} // namespace
