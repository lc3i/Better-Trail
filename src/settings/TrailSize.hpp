#pragma once

#include "Includes.hpp"

#include "base/BaseSettingConfig.hpp"
#include "base/BaseSettingSubNode.hpp"

#include <Geode/loader/SettingV3.hpp>
#include <Geode/loader/Mod.hpp>
#include <Geode/ui/Button.hpp>
#include <Geode/ui/SliderNode.hpp>

struct TrailSizeConfig {
    float size = 10.f;
    bool enabled = false;

    bool operator==(const TrailSizeConfig&) const = default;
};

template <>
struct matjson::Serialize<TrailSizeConfig> {

    static matjson::Value toJson(const TrailSizeConfig& value) {
        auto obj = matjson::Value{};

        obj["size"] = value.size;
        obj["enabled"] = value.enabled;

        return obj;
    }

    static Result<TrailSizeConfig> fromJson(const matjson::Value& value) {
        return Ok(TrailSizeConfig{
            static_cast<float>(value["size"].asDouble().unwrapOr(10.f)),
            value["enabled"].asBool().unwrapOr(false)
        });
    }

};

using TrailSize = BaseSettingConfig<TrailSizeConfig, "separate-trail-size">;

class TrailSizeSetting : public SettingBaseValueV3<TrailSize> {

public:

    static Result<std::shared_ptr<SettingV3>> parse(const std::string&, const std::string&, const matjson::Value&);

    SettingNodeV3* createNode(float) override;

};

template <>
struct SettingTypeForValueType<TrailSize> {
    using SettingType = TrailSizeSetting;
};

class TrailSizeSettingNode : public BaseSettingSubNode<TrailSizeConfig> {

private:

    TextInput* m_input = nullptr;
    SliderNode* m_slider = nullptr;
    CCLabelBMFont* m_label = nullptr;
    bool m_ignoreCallback = false;

    TrailSizeSettingNode(std::string name)
        : BaseSettingSubNode(std::move(name)) {}

    bool init(float);

    void setValue(const TrailSizeConfig&) override;
    void onReset() override;
    void setEnabled(bool) override;

public:

    static TrailSizeSettingNode* create(float);

};
