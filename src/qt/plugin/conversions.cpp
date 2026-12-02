#include "conversions.hpp"

#include <QtCore/QByteArray>
#include <QtCore/QFile>
#include <QtCore/QMetaType>
#include <QtCore/QUrl>
#include <QtQml/QJSValue>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <string>
#include <utility>
#include <vector>

namespace solid::qt {

namespace {

/// A number found in a variant: an integer (possibly too large for an int) or a real.
struct Number {
    bool isInteger = false;
    long long integer = 0;
    double real = 0.0;
};

/// Nothing if @p value is not a number. Booleans are not numbers here.
std::optional<Number> numberOf(const QVariant& value) {
    switch (value.metaType().id()) {
    case QMetaType::Int:
    case QMetaType::Short:
    case QMetaType::Long:
    case QMetaType::LongLong:
    case QMetaType::SChar:
        return Number{true, value.toLongLong(), 0.0};
    case QMetaType::UInt:
    case QMetaType::UShort:
    case QMetaType::ULong:
    case QMetaType::ULongLong:
    case QMetaType::UChar: {
        const unsigned long long unsignedValue = value.toULongLong();
        if (unsignedValue <=
            static_cast<unsigned long long>(std::numeric_limits<long long>::max())) {
            return Number{true, static_cast<long long>(unsignedValue), 0.0};
        }
        return Number{false, 0, static_cast<double>(unsignedValue)};
    }
    case QMetaType::Float:
    case QMetaType::Double:
        return Number{false, 0, value.toDouble()};
    default:
        return std::nullopt;
    }
}

std::optional<int> fitsInt(const Number& number) {
    if (number.isInteger && number.integer >= std::numeric_limits<int>::min() &&
        number.integer <= std::numeric_limits<int>::max()) {
        return static_cast<int>(number.integer);
    }
    return std::nullopt;
}

double asDouble(const Number& number) {
    return number.isInteger ? static_cast<double>(number.integer) : number.real;
}

QVariant unwrap(const QVariant& value) {
    if (value.metaType() == QMetaType::fromType<QJSValue>()) {
        return value.value<QJSValue>().toVariant();
    }
    return value;
}

bool isUnset(const QVariant& value) {
    return !value.isValid() || value.metaType().id() == QMetaType::Nullptr ||
           value.metaType().id() == QMetaType::UnknownType;
}

OptionResult listToOption(const QVariantList& list) {
    std::vector<int> integers;
    std::vector<double> reals;
    bool allIntegers = !list.isEmpty();
    integers.reserve(static_cast<std::size_t>(list.size()));
    reals.reserve(static_cast<std::size_t>(list.size()));
    for (const QVariant& rawElement : list) {
        const QVariant element = unwrap(rawElement);
        const std::optional<Number> number = numberOf(element);
        if (!number) {
            return std::unexpected(QStringLiteral("a list option only holds numbers (got %1)")
                                       .arg(QString::fromUtf8(element.typeName())));
        }
        if (const std::optional<int> integer = fitsInt(*number)) {
            integers.push_back(*integer);
        } else {
            allIntegers = false;
        }
        reals.push_back(asDouble(*number));
    }
    if (allIntegers) {
        return std::optional<OptionValue>{std::move(integers)};
    }
    return std::optional<OptionValue>{std::move(reals)};
}

/// A list of exactly @p N numbers.
template <std::size_t N>
std::expected<std::array<double, N>, QString> toArray(const QVariant& value, const QString& key) {
    const QVariant plain = unwrap(value);
    if (plain.metaType().id() != QMetaType::QVariantList) {
        return std::unexpected(QStringLiteral("'%1' must be a list of %2 numbers").arg(key).arg(N));
    }
    const QVariantList list = plain.toList();
    if (static_cast<std::size_t>(list.size()) != N) {
        return std::unexpected(QStringLiteral("'%1' must hold exactly %2 numbers").arg(key).arg(N));
    }
    std::array<double, N> result{};
    for (std::size_t index = 0; index < N; ++index) {
        const std::optional<Number> number =
            numberOf(unwrap(list.at(static_cast<qsizetype>(index))));
        if (!number) {
            return std::unexpected(QStringLiteral("'%1' must only hold numbers").arg(key));
        }
        result.at(index) = asDouble(*number);
    }
    return result;
}

std::expected<bool, QString> toBool(const QVariant& value, const QString& key) {
    const QVariant plain = unwrap(value);
    if (plain.metaType().id() != QMetaType::Bool) {
        return std::unexpected(QStringLiteral("'%1' must be a boolean").arg(key));
    }
    return plain.toBool();
}

std::expected<solid::LightType, QString> toLightType(const QVariant& value) {
    const QVariant plain = unwrap(value);
    if (plain.metaType().id() == QMetaType::QString) {
        const QString name = plain.toString();
        if (name.compare(QStringLiteral("Headlight"), Qt::CaseInsensitive) == 0) {
            return solid::LightType::Headlight;
        }
        if (name.compare(QStringLiteral("CameraLight"), Qt::CaseInsensitive) == 0) {
            return solid::LightType::CameraLight;
        }
        if (name.compare(QStringLiteral("SceneLight"), Qt::CaseInsensitive) == 0) {
            return solid::LightType::SceneLight;
        }
        return std::unexpected(QStringLiteral("unknown light type '%1'").arg(name));
    }
    const std::optional<Number> number = numberOf(plain);
    const std::optional<int> integer = number ? fitsInt(*number) : std::nullopt;
    if (!integer) {
        return std::unexpected(QStringLiteral("'type' must be a LightType or its name"));
    }
    switch (*integer) {
    case 0:
        return solid::LightType::Headlight;
    case 1:
        return solid::LightType::CameraLight;
    case 2:
        return solid::LightType::SceneLight;
    default:
        return std::unexpected(QStringLiteral("unknown light type %1").arg(*integer));
    }
}

} // namespace

OptionResult toOptionValue(const QVariant& input) {
    const QVariant value = unwrap(input);
    if (isUnset(value)) {
        return std::optional<OptionValue>{};
    }
    const int typeId = value.metaType().id();
    if (typeId == QMetaType::Bool) {
        return std::optional<OptionValue>{value.toBool()};
    }
    if (const std::optional<Number> number = numberOf(value)) {
        if (const std::optional<int> integer = fitsInt(*number)) {
            return std::optional<OptionValue>{*integer};
        }
        return std::optional<OptionValue>{asDouble(*number)};
    }
    if (typeId == QMetaType::QString) {
        return std::optional<OptionValue>{value.toString().toStdString()};
    }
    if (typeId == QMetaType::QUrl) {
        const QUrl url = value.toUrl();
        const QString text = url.isLocalFile() ? url.toLocalFile() : url.toString();
        return std::optional<OptionValue>{text.toStdString()};
    }
    if (typeId == QMetaType::QVariantList) {
        return listToOption(value.toList());
    }
    return std::unexpected(QStringLiteral("unsupported option value of type %1")
                               .arg(QString::fromUtf8(value.typeName())));
}

LightResult toLightState(const QVariantMap& map) {
    solid::LightState state;
    for (auto entry = map.constBegin(); entry != map.constEnd(); ++entry) {
        const QString& key = entry.key();
        const QVariant& value = entry.value();
        if (key == QLatin1String("type")) {
            const auto type = toLightType(value);
            if (!type) {
                return std::unexpected(type.error());
            }
            state.type = *type;
        } else if (key == QLatin1String("position") || key == QLatin1String("direction") ||
                   key == QLatin1String("color")) {
            const auto vector = toArray<3>(value, key);
            if (!vector) {
                return std::unexpected(vector.error());
            }
            (key == QLatin1String("position")    ? state.position
             : key == QLatin1String("direction") ? state.direction
                                                 : state.color) = *vector;
        } else if (key == QLatin1String("positional") || key == QLatin1String("enabled")) {
            const auto flag = toBool(value, key);
            if (!flag) {
                return std::unexpected(flag.error());
            }
            (key == QLatin1String("positional") ? state.positional : state.enabled) = *flag;
        } else if (key == QLatin1String("intensity")) {
            const std::optional<Number> number = numberOf(unwrap(value));
            if (!number) {
                return std::unexpected(QStringLiteral("'intensity' must be a number"));
            }
            state.intensity = asDouble(*number);
        } else {
            return std::unexpected(QStringLiteral("unknown light property '%1'").arg(key));
        }
    }
    return state;
}

QVariantMap toVariantMap(const solid::ModelInfo& info) {
    QVariantMap map;
    map.insert(QStringLiteral("path"), toQString(info.path));
    map.insert(QStringLiteral("numberOfFiles"), info.numberOfFiles);
    map.insert(QStringLiteral("numberOfActors"), info.numberOfActors);
    map.insert(QStringLiteral("numberOfPoints"), static_cast<qlonglong>(info.numberOfPoints));
    map.insert(QStringLiteral("numberOfCells"), static_cast<qlonglong>(info.numberOfCells));
    return map;
}

QString toQString(const std::filesystem::path& path) {
    return QFile::decodeName(QByteArray::fromStdString(path.native()));
}

std::filesystem::path toPath(const QString& text) {
    if (text.isEmpty()) {
        return {};
    }
    const QUrl url{text};
    const QString local = (url.isLocalFile()) ? url.toLocalFile() : text;
    return std::filesystem::path{QFile::encodeName(local).toStdString()};
}

} // namespace solid::qt
