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

using TrailSize = BaseSettingConfig<TrailSizeConfig, "separate-trail-size">;

template <>
struct matjson::Serialize<TrailSize> {

    static matjson::Value toJson(const TrailSize& value) {
        auto obj = matjson::Value{};
        auto sub = matjson::Value{};

        sub["size"] = value.p1Config.size;
        sub["enabled"] = value.p1Config.enabled;

        obj["p1"] = sub;

        sub = matjson::Value{};

        sub["size"] = value.p2Config.size;
        sub["enabled"] = value.p2Config.enabled;

        obj["p2"] = sub;

        return obj;
    }

    static Result<TrailSize> fromJson(const matjson::Value& value) {
        return Ok(TrailSize{
            TrailSizeConfig{
                static_cast<float>(value["p1"]["size"].asDouble().unwrapOr(10.f)),
                value["p1"]["enabled"].asBool().unwrapOr(false)
            },
            TrailSizeConfig{
                static_cast<float>(value["p2"]["size"].asDouble().unwrapOr(10.f)),
                value["p2"]["enabled"].asBool().unwrapOr(false)
            }
        });
    }

};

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
