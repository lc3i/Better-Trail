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

template <>
struct matjson::Serialize<TrailRGBConfig> {

    static matjson::Value toJson(const TrailRGBConfig& value) {
        auto obj = matjson::Value{};

        obj["speed"] = value.speed;
        obj["saturation"] = value.saturation;
        obj["enabled"] = value.enabled;

        return obj;
    }

    static Result<TrailRGBConfig> fromJson(const matjson::Value& value) {
        return Ok(TrailRGBConfig{
            static_cast<float>(value["speed"].asDouble().unwrapOr(1.f)),
            static_cast<float>(value["saturation"].asDouble().unwrapOr(1.f)),
            value["enabled"].asBool().unwrapOr(false)
        });
    }

};

using TrailRGB = BaseSettingConfig<TrailRGBConfig, "separate-trail-rgb">;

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
