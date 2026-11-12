#pragma once

#include "base/BoolToggleSetting.hpp"

struct UseMainPlayerColorTag {};

using UseMainPlayerColor = BoolToggleValue<UseMainPlayerColorTag, "separate-use-main-player-color">;

using UseMainPlayerColorSetting = BoolToggleSetting<
    "use-main-player-color",
    "separate-use-main-player-color",
    "Use Main Player Color",
    UseMainPlayerColor
>;

template <>
struct geode::SettingTypeForValueType<UseMainPlayerColor> {

    using SettingType = UseMainPlayerColorSetting;

};
