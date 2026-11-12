#pragma once

#include "base/BoolToggleSetting.hpp"
#include "hooks/HookDependency.hpp"

struct EnableRobotTrailTag {};

using EnableRobotTrail = BoolToggleValue<EnableRobotTrailTag, "separate-enable-robot-trail">;

using EnableRobotTrailSetting = BoolToggleSetting<
    "enable-robot-trail",
    "separate-enable-robot-trail",
    "Enable Robot Trail",
    EnableRobotTrail
>;

template <>
struct geode::SettingTypeForValueType<EnableRobotTrail> {

    using SettingType = EnableRobotTrailSetting;

};

REGISTER_HOOK_DEPENDENCY("enable-robot-trail", EnableRobotTrail, "PlayerObject::update");
