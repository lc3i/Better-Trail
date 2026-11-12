#pragma once

#include "base/BoolToggleSetting.hpp"

struct EnableWaveTrailTag {};

using EnableWaveTrail = BoolToggleValue<EnableWaveTrailTag, "separate-enable-wave-trail", true>;

using EnableWaveTrailSetting = BoolToggleSetting<
    "enable-wave-trail",
    "separate-enable-wave-trail",
    "Enable Wave Trail",
    EnableWaveTrail
>;

template <>
struct geode::SettingTypeForValueType<EnableWaveTrail> {

    using SettingType = EnableWaveTrailSetting;

};
