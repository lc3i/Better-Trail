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

using PointThreshold = BaseSettingConfig<PointThresholdConfig, "separate-point-threshold">;

template <>
struct matjson::Serialize<PointThreshold> {

    static matjson::Value toJson(const PointThreshold& value) {
        auto obj = matjson::Value{};
        auto sub = matjson::Value{};

        sub["threshold"] = value.p1Config.threshold;

        obj["p1"] = sub;

        sub = matjson::Value{};

        sub["threshold"] = value.p2Config.threshold;

        obj["p2"] = sub;

        return obj;
    }

    static Result<PointThreshold> fromJson(const matjson::Value& value) {
        return Ok(PointThreshold{
            PointThresholdConfig{
                static_cast<float>(value["p1"]["threshold"].asDouble().unwrapOr(1.f))
            },
            PointThresholdConfig{
                static_cast<float>(value["p2"]["threshold"].asDouble().unwrapOr(1.f))
            }
        });
    }

};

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
