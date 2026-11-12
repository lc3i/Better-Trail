#pragma once

#include "base/BoolToggleSetting.hpp"

struct SolidWaveTrailTag {};

using SolidWaveTrail = BoolToggleValue<SolidWaveTrailTag, "separate-solid-wave-trail">;

using SolidWaveTrailSetting = BoolToggleSetting<
    "solid-wave-trail",
    "separate-solid-wave-trail",
    "Solid Wave Trail",
    SolidWaveTrail
>;

template <>
struct geode::SettingTypeForValueType<SolidWaveTrail> {

    using SettingType = SolidWaveTrailSetting;

};
