#pragma once

#include "base/BoolToggleSetting.hpp"

struct DoOffsetTag {};

using DoOffset = BoolToggleValue<DoOffsetTag, "separate-do-offset", true>;

using DoOffsetSetting = BoolToggleSetting<
    "do-offset",
    "separate-do-offset",
    "Do Offset Trails",
    DoOffset
>;

template <>
struct geode::SettingTypeForValueType<DoOffset> {

    using SettingType = DoOffsetSetting;

};
