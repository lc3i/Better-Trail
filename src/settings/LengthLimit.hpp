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

template <>
struct matjson::Serialize<LengthLimitConfig> {

    static matjson::Value toJson(const LengthLimitConfig& value) {
        auto obj = matjson::Value{};

        obj["limit"] = value.limit;

        return obj;
    }

    static Result<LengthLimitConfig> fromJson(const matjson::Value& value) {
        return Ok(LengthLimitConfig{
            static_cast<float>(value["limit"].asDouble().unwrapOr(300.f))
        });
    }

};

using LengthLimit = BaseSettingConfig<LengthLimitConfig, "separate-length-limit">;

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