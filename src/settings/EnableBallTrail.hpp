#pragma once

#include "base/BoolToggleSetting.hpp"
#include "hooks/HookDependency.hpp"

struct EnableBallTrailTag {};

using EnableBallTrail = BoolToggleValue<EnableBallTrailTag, "separate-enable-ball-trail">;

using EnableBallTrailSetting = BoolToggleSetting<
    "enable-ball-trail",
    "separate-enable-ball-trail",
    "Enable Ball Trail",
    EnableBallTrail
>;

template <>
struct geode::SettingTypeForValueType<EnableBallTrail> {

    using SettingType = EnableBallTrailSetting;

};

REGISTER_HOOK_DEPENDENCY("enable-ball-trail", EnableBallTrail, "PlayerObject::update");
