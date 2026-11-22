#pragma once

#include "base/BoolToggleSetting.hpp"
#include "hooks/HookDependency.hpp"

struct EnableTrailTag {};

using EnableTrail = BoolToggleValue<EnableTrailTag, "separate-enable-trail", false>;

using EnableTrailSetting = BoolToggleSetting<
    "enable-trail",
    "separate-enable-trail",
    "Enable Trail",
    EnableTrail
>;

template <>
struct geode::SettingTypeForValueType<EnableTrail> {

    using SettingType = EnableTrailSetting;

};

REGISTER_HOOK_DEPENDENCY("enable-trail", EnableTrail, "PlayerObject::update");