// RenderSettings and the option and light half of EngineCore.
//
// Options are validated here, before they reach f3d, which accepts some meaningless values.
// libsolid lights are kept in EngineCore::lights and replayed on the f3d scene by syncLights().
// Confined to the thread of the Engine.

#include "solid/render_settings.hpp"

#include "internal/c_numeric_locale.hpp"
#include "internal/engine_core.hpp"
#include "internal/f3d_boundary.hpp"

#include "solid/errors.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <format>
#include <string>
#include <utility>
#include <variant>

namespace solid {

// --- Enumeration names (f3d option values) ---

/// f3d string values of Skybox ("render.background.skybox"). Every enumerator must be listed:
/// enumName() throws for a missing one.
static constexpr std::array<std::pair<Skybox, std::string_view>, 3> skyboxNames{{
    {Skybox::Disabled, "disabled"},
    {Skybox::Enabled, "enabled"},
    {Skybox::Blurred, "blurred"},
}};

/// f3d string values of Antialiasing ("render.effect.antialiasing.mode"), listed like
/// skyboxNames.
static constexpr std::array<std::pair<Antialiasing, std::string_view>, 4> antialiasingNames{{
    {Antialiasing::None, "none"},
    {Antialiasing::Fxaa, "fxaa"},
    {Antialiasing::Ssaa, "ssaa"},
    {Antialiasing::Taa, "taa"},
}};

/// f3d string value of @p value. @throws OptionError if @p value is not in @p table.
template <typename Enum, std::size_t Size>
static std::string enumName(const std::array<std::pair<Enum, std::string_view>, Size>& table,
                            Enum value) {
    for (const auto& [candidate, name] : table) {
        if (candidate == value) {
            return std::string{name};
        }
    }
    throw OptionError("invalid enumeration value");
}

/// Enumerator named @p name by f3d. @throws OptionError if @p name is not in @p table.
template <typename Enum, std::size_t Size>
static Enum enumValue(const std::array<std::pair<Enum, std::string_view>, Size>& table,
                      std::string_view name) {
    for (const auto& [value, candidate] : table) {
        if (candidate == name) {
            return value;
        }
    }
    throw OptionError(std::format("unexpected enumeration value '{}'", name));
}

// --- Option helpers ---

/// All f3d option names, read once.
static const std::vector<std::string>& optionNames() {
    static const std::vector<std::string> names = f3d::options::getAllNames();
    return names;
}

/// @throws OptionError, suggesting the closest name, if @p name is not an f3d option.
static void requireKnown(const f3d::options& options, std::string_view name) {
    if (std::ranges::find(optionNames(), name) == optionNames().end()) {
        const std::string closest = options.getClosestOption(name).first;
        throw OptionError(std::format("unknown option '{}'; did you mean '{}'?", name, closest));
    }
}

/// Maps the f3d option type to the libsolid one.
static OptionType toOptionType(f3d::options::option_type type) {
    using Source = f3d::options::option_type;
    switch (type) {
    case Source::BOOL:
        return OptionType::Bool;
    case Source::INT:
        return OptionType::Int;
    case Source::DOUBLE:
        return OptionType::Double;
    case Source::RATIO:
        return OptionType::Ratio;
    case Source::STRING:
        return OptionType::String;
    case Source::PATH:
        return OptionType::Path;
    case Source::COLOR:
        return OptionType::Color;
    case Source::DIRECTION:
        return OptionType::Direction;
    case Source::COLORMAP:
        return OptionType::Colormap;
    case Source::TRANSFORM2D:
        return OptionType::Transform2D;
    case Source::DOUBLE_VECTOR:
        return OptionType::DoubleVector;
    case Source::INT_VECTOR:
        return OptionType::IntVector;
    }
    throw Error("unknown f3d option type");
}

/// Applies the lossless conversions that f3d does not: an integer to a floating point option,
/// a list of integers to a list of doubles.
static OptionValue coerceOptionValue(OptionType type, const OptionValue& value) {
    if (const int* integer = std::get_if<int>(&value);
        integer != nullptr && (type == OptionType::Double || type == OptionType::Ratio)) {
        return static_cast<double>(*integer);
    }
    if (const auto* integers = std::get_if<std::vector<int>>(&value);
        integers != nullptr && type != OptionType::IntVector) {
        return std::vector<double>(integers->begin(), integers->end());
    }
    // Converters (Python, QML) cannot tell what an empty list holds: it arrives as an empty
    // list of numbers, which is also a valid empty list of integers.
    if (const auto* numbers = std::get_if<std::vector<double>>(&value);
        numbers != nullptr && numbers->empty() && type == OptionType::IntVector) {
        return std::vector<int>{};
    }
    return value;
}

/// Rejects the values that f3d accepts although they are meaningless: non-finite numbers, a
/// null direction, and a value outside an enumeration domain.
/// @throws OptionError on the first such value.
static void validateOptionValue(const f3d::options& options, std::string_view name,
                                const OptionValue& value) {
    const auto isFinite = [](double number) { return std::isfinite(number); };
    if (const double* number = std::get_if<double>(&value);
        number != nullptr && !isFinite(*number)) {
        throw OptionError(std::format("option '{}' needs a finite number", name));
    }
    if (const auto* numbers = std::get_if<std::vector<double>>(&value); numbers != nullptr) {
        if (!std::ranges::all_of(*numbers, isFinite)) {
            throw OptionError(std::format("option '{}' needs finite numbers", name));
        }
        if (options.getType(name) == f3d::options::option_type::DIRECTION &&
            std::ranges::all_of(*numbers, [](double number) { return number == 0.0; })) {
            throw OptionError(std::format("option '{}' needs a non-null direction", name));
        }
    }
    if (options.hasDomain(name) &&
        options.getDomainStyle(name) == f3d::options::domain_style::ENUM) {
        const auto domain = options.getEnumDomain(name);
        if (std::ranges::find(domain.enumeration, value) == domain.enumeration.end()) {
            throw OptionError(std::format("value outside the enumeration of option '{}'", name));
        }
    }
}

// --- Light helpers ---

/// @throws OptionError if a value is not finite or the intensity is negative.
static void validateLight(const LightState& state) {
    const auto finite = [](const Vec3& vector) {
        return std::ranges::all_of(vector, [](double value) { return std::isfinite(value); });
    };
    if (!finite(state.position) || !finite(state.color) || !finite(state.direction) ||
        !std::isfinite(state.intensity) || state.intensity < 0.0) {
        throw OptionError("light values must be finite and the intensity non-negative");
    }
}

/// Maps the libsolid light type to the f3d one. @throws OptionError for an out-of-range value.
static f3d::light_type toF3dLightType(LightType type) {
    switch (type) {
    case LightType::Headlight:
        return f3d::light_type::HEADLIGHT;
    case LightType::CameraLight:
        return f3d::light_type::CAMERA_LIGHT;
    case LightType::SceneLight:
        return f3d::light_type::SCENE_LIGHT;
    }
    throw OptionError("invalid light type");
}

/// Builds the f3d light, with the global intensity of the scene folded into its own.
static f3d::light_state_t toF3dLight(const LightState& state, double intensityScale) {
    f3d::light_state_t light;
    light.type = toF3dLightType(state.type);
    light.position = {state.position};
    light.color = f3d::color_t{state.color[0], state.color[1], state.color[2]};
    light.direction = {state.direction};
    light.positionalLight = state.positional;
    light.intensity = state.intensity * intensityScale;
    light.switchState = state.enabled;
    return light;
}

/// Typed value of an option. @throws OptionError if it is unset or holds another type.
template <typename Type>
static Type requireOption(const internal::EngineCore& core, std::string_view name) {
    const auto value = core.getOption(name);
    if (value) {
        if (const Type* typed = std::get_if<Type>(&*value)) {
            return *typed;
        }
    }
    throw OptionError(std::format("option '{}' is unset or has an unexpected type", name));
}

/// Value of an option made of three numbers. @throws OptionError otherwise.
static Vec3 requireVector(const internal::EngineCore& core, std::string_view name) {
    const auto values = requireOption<std::vector<double>>(core, name);
    if (values.size() != 3) {
        throw OptionError(std::format("option '{}' does not have three components", name));
    }
    return {values[0], values[1], values[2]};
}

/// @throws Error if no light has the identifier @p id.
static std::vector<Light>::iterator findLight(std::vector<Light>& lights, LightId id) {
    const auto found = std::ranges::find(lights, id, &Light::id);
    if (found == lights.end()) {
        throw Error(std::format("unknown light id {}", id));
    }
    return found;
}

// --- EngineCore: options and lights ---

std::optional<OptionValue> internal::EngineCore::getOption(std::string_view name) const {
    requireKnown(options(), name);
    return internal::callF3d("get option", [&]() -> std::optional<OptionValue> {
        if (!options().hasValue(name)) {
            return std::nullopt;
        }
        return options().get(name);
    });
}

void internal::EngineCore::setOption(std::string_view name,
                                     const std::optional<OptionValue>& value) {
    const std::optional<OptionValue> previous = getOption(name);
    const std::string key{name};

    if (value) {
        internal::callF3d("set option", [&] {
            const OptionValue converted =
                coerceOptionValue(toOptionType(options().getType(name)), *value);
            validateOptionValue(options(), name, converted);
            const internal::CNumericLocale locale;
            options().set(name, converted);
        });
        const auto current = getOption(name);
        if (current) {
            overrides.insert_or_assign(key, *current);
        }
        if (current != previous) {
            onOptionChanged(name);
        }
        return;
    }

    internal::callF3d("unset option", [&] {
        if (!options().isOptional(name)) {
            throw OptionError(std::format("option '{}' cannot be unset", name));
        }
    });
    if (previous) {
        // f3d keeps the last applied state of a removed boolean option (edges, projection):
        // apply it as false first, so that removing it really restores the default.
        if (!headless && std::holds_alternative<bool>(*previous)) {
            internal::callF3d("reset option", [&] { options().set(name, false); });
            if (name == internal::orthographicOption) {
                onOptionChanged(name);
            } else if (!renderWindow()) {
                throw Error("rendering failed");
            }
        }
        internal::callF3d("unset option", [&] { options().removeValue(name); });
        if (name != internal::orthographicOption) {
            onOptionChanged(name);
        }
    }
    overrides.erase(key);
}

void internal::EngineCore::onOptionChanged(std::string_view name) {
    if (name == internal::lightIntensityOption) {
        lightsDirty = true;
        if (headless) {
            syncLights();
        }
    } else if (name == internal::upDirectionOption && !headless) {
        // f3d rotates the camera during the first frame that follows the change, which would
        // undo a framing done before it: render that frame first.
        if (!renderWindow()) {
            throw Error("rendering failed");
        }
        if (model) {
            frameModel(orientationOf(StandardView::Front));
        }
    } else if (name == internal::orthographicOption && !headless) {
        // The projection only changes when a frame is rendered, and leaving the orthographic
        // projection moves the camera: render, then read the new pose back.
        if (!renderWindow()) {
            throw Error("rendering failed");
        }
        pose.orthographicHalfHeight.reset();
        readPose();
    }
}

void internal::EngineCore::syncLights() {
    if (!lightsDirty) {
        return;
    }
    if (appliedLights == 0 && lights.empty()) {
        lightsDirty = false;
        return;
    }
    // A frame creates the default light kit (only while the scene has no light) and lets f3d
    // apply the global intensity. libsolid lights are (re)added afterwards, with the intensity
    // folded in here, so that the result does not depend on the call history.
    if (!headless && !renderWindow()) {
        throw Error("rendering failed");
    }
    const auto value = getOption(internal::lightIntensityOption);
    const double* scale = value ? std::get_if<double>(&*value) : nullptr;
    const double intensityScale = scale != nullptr ? *scale : 1.0;

    internal::callF3d("update lights", [&] {
        while (appliedLights > 0) {
            const int count = scene().getLightCount();
            if (count == 0) {
                appliedLights = 0;
                break;
            }
            scene().removeLight(count - 1);
            --appliedLights;
        }
        for (const Light& light : lights) {
            scene().addLight(toF3dLight(light.state, intensityScale));
            ++appliedLights;
        }
    });
    lightsDirty = false;
}

// --- RenderSettings ---

std::optional<std::filesystem::path> RenderSettings::hdriFile() const {
    const auto value = core_.getOption("render.hdri.file");
    const std::string* text = value ? std::get_if<std::string>(&*value) : nullptr;
    if (text == nullptr) {
        return std::nullopt;
    }
    return std::filesystem::path{*text};
}

void RenderSettings::setHdriFile(const std::optional<std::filesystem::path>& file) {
    std::optional<OptionValue> value;
    if (file) {
        value = OptionValue{file->string()};
    }
    core_.setOption("render.hdri.file", value);
}

bool RenderSettings::hdriAmbient() const {
    return requireOption<bool>(core_, "render.hdri.ambient");
}

void RenderSettings::setHdriAmbient(bool enabled) {
    core_.setOption("render.hdri.ambient", OptionValue{enabled});
}

Skybox RenderSettings::skybox() const {
    return enumValue(skyboxNames, requireOption<std::string>(core_, "render.background.skybox"));
}

void RenderSettings::setSkybox(Skybox mode) {
    core_.setOption("render.background.skybox", OptionValue{enumName(skyboxNames, mode)});
}

Color RenderSettings::backgroundColor() const {
    return requireVector(core_, "render.background.color");
}

void RenderSettings::setBackgroundColor(const Color& color) {
    core_.setOption("render.background.color",
                    OptionValue{std::vector<double>(color.begin(), color.end())});
}

double RenderSettings::lightIntensity() const {
    return requireOption<double>(core_, internal::lightIntensityOption);
}

void RenderSettings::setLightIntensity(double intensity) {
    if (intensity < 0.0) {
        throw OptionError("the light intensity must not be negative");
    }
    core_.setOption(internal::lightIntensityOption, OptionValue{intensity});
}

bool RenderSettings::toneMapping() const {
    return requireOption<bool>(core_, "render.effect.tone_mapping");
}

void RenderSettings::setToneMapping(bool enabled) {
    core_.setOption("render.effect.tone_mapping", OptionValue{enabled});
}

Antialiasing RenderSettings::antialiasing() const {
    return enumValue(antialiasingNames,
                     requireOption<std::string>(core_, "render.effect.antialiasing.mode"));
}

void RenderSettings::setAntialiasing(Antialiasing mode) {
    core_.setOption("render.effect.antialiasing.mode",
                    OptionValue{enumName(antialiasingNames, mode)});
}

bool RenderSettings::ambientOcclusion() const {
    return requireOption<bool>(core_, "render.effect.ambient_occlusion");
}

void RenderSettings::setAmbientOcclusion(bool enabled) {
    core_.setOption("render.effect.ambient_occlusion", OptionValue{enabled});
}

bool RenderSettings::grid() const {
    return requireOption<bool>(core_, "render.grid.enable");
}

void RenderSettings::setGrid(bool enabled) {
    core_.setOption("render.grid.enable", OptionValue{enabled});
}

std::optional<bool> RenderSettings::edges() const {
    const auto value = core_.getOption("render.show_edges");
    const bool* enabled = value ? std::get_if<bool>(&*value) : nullptr;
    return enabled != nullptr ? std::optional<bool>{*enabled} : std::nullopt;
}

void RenderSettings::setEdges(std::optional<bool> enabled) {
    std::optional<OptionValue> value;
    if (enabled) {
        value = OptionValue{*enabled};
    }
    core_.setOption("render.show_edges", value);
}

Vec3 RenderSettings::upDirection() const {
    return requireVector(core_, internal::upDirectionOption);
}

void RenderSettings::setUpDirection(const Vec3& direction) {
    core_.setOption(internal::upDirectionOption,
                    OptionValue{std::vector<double>(direction.begin(), direction.end())});
}

std::optional<OptionValue> RenderSettings::get(std::string_view name) const {
    return core_.getOption(name);
}

void RenderSettings::set(std::string_view name, const std::optional<OptionValue>& value) {
    core_.setOption(name, value);
}

std::optional<std::string> RenderSettings::getString(std::string_view name) const {
    requireKnown(core_.options(), name);
    const internal::CNumericLocale locale;
    return internal::callF3d("get option", [&]() -> std::optional<std::string> {
        if (!core_.options().hasValue(name)) {
            return std::nullopt;
        }
        return core_.options().getAsString(name);
    });
}

void RenderSettings::setString(std::string_view name, std::string_view value) {
    requireKnown(core_.options(), name);
    // Parse into a copy of the options, then go through the validation of typed values.
    const OptionValue parsed = internal::callF3d("parse option", [&] {
        const internal::CNumericLocale locale;
        f3d::options scratch = core_.options();
        scratch.setAsString(name, std::string{value});
        return scratch.get(name);
    });
    core_.setOption(name, parsed);
}

OptionDescription RenderSettings::describe(std::string_view name) const {
    const f3d::options& options = core_.options();
    requireKnown(options, name);
    return internal::callF3d("describe option", [&] {
        OptionDescription description;
        description.name = std::string{name};
        description.type = toOptionType(options.getType(name));
        description.optional = options.isOptional(name);
        if (!options.hasDomain(name)) {
            return description;
        }
        switch (options.getDomainStyle(name)) {
        case f3d::options::domain_style::RANGE: {
            auto range = options.getRangeDomain(name);
            description.range =
                RangeDomain{std::move(range.min), std::move(range.max), std::move(range.increment)};
            break;
        }
        case f3d::options::domain_style::ENUM:
            description.enumeration = options.getEnumDomain(name).enumeration;
            break;
        case f3d::options::domain_style::INDEX:
            description.index = IndexDomain{options.getIndexDomain(name).max};
            break;
        }
        return description;
    });
}

std::vector<std::string> RenderSettings::names() {
    return optionNames();
}

LightId RenderSettings::addLight(const LightState& state, std::optional<LightId> id) {
    validateLight(state);
    const LightId assigned = id.value_or(core_.nextLightId);
    if (assigned == 0 ||
        std::ranges::find(core_.lights, assigned, &Light::id) != core_.lights.end()) {
        throw Error(std::format("light id {} is invalid or already used", assigned));
    }
    core_.lights.push_back({assigned, state});
    core_.nextLightId = std::max(core_.nextLightId, assigned + 1);
    core_.lightsDirty = true;
    if (core_.headless) {
        core_.syncLights();
    }
    return assigned;
}

void RenderSettings::updateLight(LightId id, const LightState& state) {
    validateLight(state);
    findLight(core_.lights, id)->state = state;
    core_.lightsDirty = true;
    if (core_.headless) {
        core_.syncLights();
    }
}

void RenderSettings::removeLight(LightId id) {
    core_.lights.erase(findLight(core_.lights, id));
    core_.lightsDirty = true;
    if (core_.headless) {
        core_.syncLights();
    }
}

void RenderSettings::removeAllLights() {
    core_.lights.clear();
    core_.lightsDirty = true;
    if (core_.headless) {
        core_.syncLights();
    }
}

std::size_t RenderSettings::lightCount() const noexcept {
    return core_.lights.size();
}

std::vector<Light> RenderSettings::lights() const {
    return core_.lights;
}

} // namespace solid
