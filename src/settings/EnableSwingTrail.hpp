#pragma once

#include "base/BoolToggleSetting.hpp"
#include "hooks/HookDependency.hpp"

struct EnableSwingTrailTag {};

using EnableSwingTrail = BoolToggleValue<EnableSwingTrailTag, "separate-enable-swing-trail">;

using EnableSwingTrailSetting = BoolToggleSetting<
    "enable-swing-trail",
    "separate-enable-swing-trail",
    "Enable Swing Trail",
    EnableSwingTrail
>;

template <>
struct geode::SettingTypeForValueType<EnableSwingTrail> {

    using SettingType = EnableSwingTrailSetting;

};

REGISTER_HOOK_DEPENDENCY("enable-swing-trail", EnableSwingTrail, "PlayerObject::update");
