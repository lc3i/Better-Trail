#pragma once

#include "base/BoolToggleSetting.hpp"
#include "hooks/HookDependency.hpp"

struct EnableShipTrailTag {};

using EnableShipTrail = BoolToggleValue<EnableShipTrailTag, "separate-enable-ship-trail">;

using EnableShipTrailSetting = BoolToggleSetting<
    "enable-ship-trail",
    "separate-enable-ship-trail",
    "Enable Ship Trail",
    EnableShipTrail
>;

template <>
struct geode::SettingTypeForValueType<EnableShipTrail> {

    using SettingType = EnableShipTrailSetting;

};

REGISTER_HOOK_DEPENDENCY("enable-ship-trail", EnableShipTrail, "PlayerObject::update");
