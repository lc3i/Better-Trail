#pragma once

#include "base/BoolToggleSetting.hpp"

struct UseGlowPlayerColorTag {};

using UseGlowPlayerColor = BoolToggleValue<UseGlowPlayerColorTag, "separate-use-glow-player-color">;

using UseGlowPlayerColorSetting = BoolToggleSetting<
    "use-glow-player-color",
    "separate-use-glow-player-color",
    "Use Glow Player Color",
    UseGlowPlayerColor
>;

template <>
struct geode::SettingTypeForValueType<UseGlowPlayerColor> {

    using SettingType = UseGlowPlayerColorSetting;

};
