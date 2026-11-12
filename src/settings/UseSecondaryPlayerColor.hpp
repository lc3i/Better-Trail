#pragma once

#include "base/BoolToggleSetting.hpp"

struct UseSecondaryPlayerColorTag {};

using UseSecondaryPlayerColor = BoolToggleValue<UseSecondaryPlayerColorTag, "separate-use-secondary-player-color">;

using UseSecondaryPlayerColorSetting = BoolToggleSetting<
    "use-secondary-player-color",
    "separate-use-secondary-player-color",
    "Use Secondary Player Color",
    UseSecondaryPlayerColor
>;

template <>
struct geode::SettingTypeForValueType<UseSecondaryPlayerColor> {

    using SettingType = UseSecondaryPlayerColorSetting;

};
