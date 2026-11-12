#pragma once

#include "base/BoolToggleSetting.hpp"

struct TrailInPlatformerTag {};

using TrailInPlatformer = BoolToggleValue<TrailInPlatformerTag, "separate-trail-in-platformer">;

using TrailInPlatformerSetting = BoolToggleSetting<
    "trail-in-platformer",
    "separate-trail-in-platformer",
    "Enable Trail In Platformer",
    TrailInPlatformer
>;

template <>
struct geode::SettingTypeForValueType<TrailInPlatformer> {

    using SettingType = TrailInPlatformerSetting;

};
