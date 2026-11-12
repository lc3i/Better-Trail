#pragma once

#include "Includes.hpp"

#include "base/BaseSettingConfig.hpp"
#include "base/BaseSettingSubNode.hpp"

#include <Geode/loader/SettingV3.hpp>
#include <Geode/loader/Mod.hpp>
#include <Geode/ui/Button.hpp>
#include <Geode/ui/SliderNode.hpp>

struct LengthLimitConfig {
    float limit = 300.f;

    bool operator==(const LengthLimitConfig&) const = default;
};

using LengthLimit = BaseSettingConfig<LengthLimitConfig, "separate-length-limit">;

template <>
struct matjson::Serialize<LengthLimit> {

    static matjson::Value toJson(const LengthLimit& value) {
        auto obj = matjson::Value{};
        auto sub = matjson::Value{};

        sub["limit"] = value.p1Config.limit;

        obj["p1"] = sub;

        sub = matjson::Value{};

        sub["limit"] = value.p2Config.limit;

        obj["p2"] = sub;

        return obj;
    }

    static Result<LengthLimit> fromJson(const matjson::Value& value) {
        return Ok(LengthLimit{
            LengthLimitConfig{
                static_cast<float>(value["p1"]["limit"].asDouble().unwrapOr(300.f))
            },
            LengthLimitConfig{
                static_cast<float>(value["p2"]["limit"].asDouble().unwrapOr(300.f))
            }
        });
    }

};

class LengthLimitSetting : public SettingBaseValueV3<LengthLimit> {

public:

    static Result<std::shared_ptr<SettingV3>> parse(const std::string&, const std::string&, const matjson::Value&);

    SettingNodeV3* createNode(float) override;

};

template <>
struct SettingTypeForValueType<LengthLimit> {
    using SettingType = LengthLimitSetting;
};

class LengthLimitSettingNode : public BaseSettingSubNode<LengthLimitConfig> {

private:

    TextInput* m_input = nullptr;
    SliderNode* m_slider = nullptr;
    bool m_ignoreCallback = false;

    LengthLimitSettingNode(std::string name)
        : BaseSettingSubNode(std::move(name)) {}

    bool init(float);

    void setValue(const LengthLimitConfig&) override;
    void onReset() override;

public:

    static LengthLimitSettingNode* create(float);

};
