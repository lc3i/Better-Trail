#pragma once

#include "base/BoolToggleSetting.hpp"

struct HideParticlesTag {};

using HideParticles = BoolToggleValue<HideParticlesTag, "separate-hide-particles">;

using HideParticlesSetting = BoolToggleSetting<
    "hide-particles",
    "separate-hide-particles",
    "Hide particles",
    HideParticles
>;

template <>
struct geode::SettingTypeForValueType<HideParticles> {

    using SettingType = HideParticlesSetting;

};
