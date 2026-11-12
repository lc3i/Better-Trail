#pragma once

#include "base/BoolToggleSetting.hpp"
#include "hooks/HookDependency.hpp"

struct DisablePulseTag {};

using DisablePulse = BoolToggleValue<DisablePulseTag, "separate-disable-pulse">;

using DisablePulseSetting = BoolToggleSetting<
    "disable-pulse",
    "separate-disable-pulse",
    "Disable Pulse",
    DisablePulse
>;

template <>
struct geode::SettingTypeForValueType<DisablePulse> {

    using SettingType = DisablePulseSetting;

};

REGISTER_HOOK_DEPENDENCY("disable-pulse", DisablePulse, "PlayerObject::update");
