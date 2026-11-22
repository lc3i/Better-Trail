#pragma once

#include "Includes.hpp"

#include "base/BaseSettingConfig.hpp"
#include "base/BaseSettingSubNode.hpp"

#include <Geode/loader/SettingV3.hpp>
#include <Geode/loader/Mod.hpp>
#include <Geode/ui/Button.hpp>
#include <Geode/ui/SliderNode.hpp>

struct PointThresholdConfig {
    float threshold = 1.f;

    bool operator==(const PointThresholdConfig&) const = default;
};

template <>
struct matjson::Serialize<PointThresholdConfig> {

    static matjson::Value toJson(const PointThresholdConfig& value) {
        auto obj = matjson::Value{};

        obj["threshold"] = value.threshold;

        return obj;
    }

    static Result<PointThresholdConfig> fromJson(const matjson::Value& value) {
        return Ok(PointThresholdConfig{
            static_cast<float>(value["threshold"].asDouble().unwrapOr(1.f))
        });
    }

};

using PointThreshold = BaseSettingConfig<PointThresholdConfig, "separate-point-threshold">;

class PointThresholdSetting : public SettingBaseValueV3<PointThreshold> {

public:

    static Result<std::shared_ptr<SettingV3>> parse(const std::string&, const std::string&, const matjson::Value&);

    SettingNodeV3* createNode(float) override;

};

template <>
struct SettingTypeForValueType<PointThreshold> {
    using SettingType = PointThresholdSetting;
};

class PointThresholdSettingNode : public BaseSettingSubNode<PointThresholdConfig> {

private:

    TextInput* m_input = nullptr;
    SliderNode* m_slider = nullptr;
    bool m_ignoreCallback = false;

    PointThresholdSettingNode(std::string name)
        : BaseSettingSubNode(std::move(name)) {}

    bool init(float);

    void setValue(const PointThresholdConfig&) override;
    void onReset() override;

public:

    static PointThresholdSettingNode* create(float);

};
