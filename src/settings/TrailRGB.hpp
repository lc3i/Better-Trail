#pragma once

#include "Includes.hpp"

#include "base/BaseSettingConfig.hpp"
#include "base/BaseSettingSubNode.hpp"

#include <Geode/loader/SettingV3.hpp>
#include <Geode/loader/Mod.hpp>
#include <Geode/ui/Button.hpp>
#include <Geode/ui/SliderNode.hpp>

struct TrailRGBConfig {
    float speed = 1.f;
    float saturation = 1.f;
    bool enabled = false;

    bool operator==(const TrailRGBConfig&) const = default;
};

using TrailRGB = BaseSettingConfig<TrailRGBConfig, "separate-trail-rgb">;

template <>
struct matjson::Serialize<TrailRGB> {

    static matjson::Value toJson(const TrailRGB& value) {
        auto obj = matjson::Value{};
        auto sub = matjson::Value{};

        sub["speed"] = value.p1Config.speed;
        sub["saturation"] = value.p1Config.saturation;
        sub["enabled"] = value.p1Config.enabled;

        obj["p1"] = sub;

        sub = matjson::Value{};

        sub["speed"] = value.p2Config.speed;
        sub["saturation"] = value.p2Config.saturation;
        sub["enabled"] = value.p2Config.enabled;

        obj["p2"] = sub;

        return obj;
    }

    static Result<TrailRGB> fromJson(const matjson::Value& value) {
        return Ok(TrailRGB{
            TrailRGBConfig{
                static_cast<float>(value["p1"]["speed"].asDouble().unwrapOr(1.f)),
                static_cast<float>(value["p1"]["saturation"].asDouble().unwrapOr(1.f)),
                value["p1"]["enabled"].asBool().unwrapOr(false)
            },
            TrailRGBConfig{
                static_cast<float>(value["p2"]["speed"].asDouble().unwrapOr(1.f)),
                static_cast<float>(value["p2"]["saturation"].asDouble().unwrapOr(1.f)),
                value["p2"]["enabled"].asBool().unwrapOr(false)
            }
        });
    }

};

class TrailRGBSetting : public SettingBaseValueV3<TrailRGB> {

public:

    static Result<std::shared_ptr<SettingV3>> parse(const std::string&, const std::string&, const matjson::Value&);

    SettingNodeV3* createNode(float) override;

};

template <>
struct SettingTypeForValueType<TrailRGB> {
    using SettingType = TrailRGBSetting;
};

class TrailRGBPreviewSettingNode : public BaseSettingSubNode<TrailRGBConfig> {

private:

    CCSprite* m_sprite = nullptr;
    float m_rgbTime = 0.f;

    TrailRGBPreviewSettingNode(std::string name)
        : BaseSettingSubNode(std::move(name)) {}

    bool init(float);

    void updateRGB(float);

    void setValue(const TrailRGBConfig&) override;
    void setEnabled(bool) override;

public:

    static TrailRGBPreviewSettingNode* create(float);

};

class TrailRGBSpeedSettingNode : public BaseSettingSubNode<TrailRGBConfig> {

private:

    TextInput* m_input = nullptr;
    SliderNode* m_slider = nullptr;
    CCLabelBMFont* m_label = nullptr;
    bool m_ignoreCallback = false;

    TrailRGBSpeedSettingNode(std::string name)
        : BaseSettingSubNode(std::move(name)) {}

    bool init(float);

    void setValue(const TrailRGBConfig&) override;
    void onReset() override;
    void setEnabled(bool) override;

public:

    static TrailRGBSpeedSettingNode* create(float);

};

class TrailRGBSaturationSettingNode : public BaseSettingSubNode<TrailRGBConfig> {

private:

    TextInput* m_input = nullptr;
    SliderNode* m_slider = nullptr;
    CCLabelBMFont* m_label = nullptr;
    bool m_ignoreCallback = false;

    TrailRGBSaturationSettingNode(std::string name)
        : BaseSettingSubNode(std::move(name)) {}

    bool init(float);

    void setValue(const TrailRGBConfig&) override;
    void onReset() override;
    void setEnabled(bool) override;

public:

    static TrailRGBSaturationSettingNode* create(float);

};
