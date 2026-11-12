#pragma once

#include "base/BoolToggleSetting.hpp"
#include "hooks/HookDependency.hpp"

struct EnableCubeTrailTag {};

using EnableCubeTrail = BoolToggleValue<EnableCubeTrailTag, "separate-enable-cube-trail">;

using EnableCubeTrailSetting = BoolToggleSetting<
    "enable-cube-trail",
    "separate-enable-cube-trail",
    "Enable Cube Trail",
    EnableCubeTrail
>;

template <>
struct geode::SettingTypeForValueType<EnableCubeTrail> {

    using SettingType = EnableCubeTrailSetting;

};

REGISTER_HOOK_DEPENDENCY("enable-cube-trail", EnableCubeTrail, "PlayerObject::update");
