#pragma once

#include "base/BoolToggleSetting.hpp"
#include "hooks/HookDependency.hpp"

struct EnableUfoTrailTag {};

using EnableUfoTrail = BoolToggleValue<EnableUfoTrailTag, "separate-enable-ufo-trail">;

using EnableUfoTrailSetting = BoolToggleSetting<
    "enable-ufo-trail",
    "separate-enable-ufo-trail",
    "Enable UFO Trail",
    EnableUfoTrail
>;

template <>
struct geode::SettingTypeForValueType<EnableUfoTrail> {

    using SettingType = EnableUfoTrailSetting;

};

REGISTER_HOOK_DEPENDENCY("enable-ufo-trail", EnableUfoTrail, "PlayerObject::update");
