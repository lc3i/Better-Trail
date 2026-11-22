#pragma once

#include "Includes.hpp"

#include "base/BaseSettingConfig.hpp"
#include "base/BaseSettingSubNode.hpp"

#include <Geode/loader/SettingV3.hpp>
#include <Geode/loader/Mod.hpp>
#include <Geode/ui/Button.hpp>

struct TrailColorConfig {
    ccColor3B color = {255, 255, 255};
    bool enabled = false;

    bool operator==(const TrailColorConfig&) const = default;
};

template <>
struct matjson::Serialize<TrailColorConfig> {

    static matjson::Value toJson(const TrailColorConfig& value) {
        auto obj = matjson::Value{};

        obj["color"] = value.color;
        obj["enabled"] = value.enabled;

        return obj;
    }

    static Result<TrailColorConfig> fromJson(const matjson::Value& value) {
        return Ok(TrailColorConfig{
            ccc3(value["color"]["r"].asInt().unwrapOr(255), value["color"]["g"].asInt().unwrapOr(255), value["color"]["b"].asInt().unwrapOr(255)),
            value["enabled"].asBool().unwrapOr(false)
        });
    }

};

using TrailColor = BaseSettingConfig<TrailColorConfig, "separate-trail-color">;

class TrailColorSetting : public SettingBaseValueV3<TrailColor> {

public:

    static Result<std::shared_ptr<SettingV3>> parse(const std::string&, const std::string&, const matjson::Value&);

    SettingNodeV3* createNode(float) override;

};

template <>
struct SettingTypeForValueType<TrailColor> {
    using SettingType = TrailColorSetting;
};

class TrailColorSettingSubNode : public BaseSettingSubNode<TrailColorConfig> {

private:

    Button* m_colorButton = nullptr;

    TrailColorSettingSubNode(std::string name)
        : BaseSettingSubNode(std::move(name)) {}

    bool init(float);

    void setValue(const TrailColorConfig&) override;
    void onReset() override;
    void setEnabled(bool) override;

public:

    static TrailColorSettingSubNode* create(float);

};
