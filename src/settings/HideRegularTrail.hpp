#pragma once

#include "base/BoolToggleSetting.hpp"

struct HideRegularTrailTag {};

using HideRegularTrail = BoolToggleValue<HideRegularTrailTag, "separate-hide-regular-trail", true>;

using HideRegularTrailSetting = BoolToggleSetting<
    "hide-regular-trail",
    "separate-hide-regular-trail",
    "Hide regular trail",
    HideRegularTrail
>;

template <>
struct geode::SettingTypeForValueType<HideRegularTrail> {

    using SettingType = HideRegularTrailSetting;

};
