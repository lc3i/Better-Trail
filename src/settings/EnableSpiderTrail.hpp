#pragma once

#include "base/BoolToggleSetting.hpp"
#include "hooks/HookDependency.hpp"

struct EnableSpiderTrailTag {};

using EnableSpiderTrail = BoolToggleValue<EnableSpiderTrailTag, "separate-enable-spider-trail">;

using EnableSpiderTrailSetting = BoolToggleSetting<
    "enable-spider-trail",
    "separate-enable-spider-trail",
    "Enable Spider Trail",
    EnableSpiderTrail
>;

template <>
struct geode::SettingTypeForValueType<EnableSpiderTrail> {

    using SettingType = EnableSpiderTrailSetting;

};

REGISTER_HOOK_DEPENDENCY("enable-spider-trail", EnableSpiderTrail, "PlayerObject::update");
