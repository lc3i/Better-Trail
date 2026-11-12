#include "Includes.hpp"

#include "settings/EnableWaveTrail.hpp"
#include "settings/EnableShipTrail.hpp"
#include "settings/EnableUfoTrail.hpp"
#include "settings/EnableSwingTrail.hpp"
#include "settings/EnableCubeTrail.hpp"
#include "settings/EnableBallTrail.hpp"
#include "settings/EnableRobotTrail.hpp"
#include "settings/EnableSpiderTrail.hpp"
#include "settings/TrailInPlatformer.hpp"
#include "settings/TrailColor.hpp"
#include "settings/TrailRGB.hpp"
#include "settings/SolidWaveTrail.hpp"
#include "settings/TrailSize.hpp"
#include "settings/DisablePulse.hpp"
#include "settings/UseMainPlayerColor.hpp"
#include "settings/UseSecondaryPlayerColor.hpp"
#include "settings/UseGlowPlayerColor.hpp"
#include "settings/HideRegularTrail.hpp"
#include "settings/HideParticles.hpp"
#include "settings/DoOffset.hpp"
#include "settings/LengthLimit.hpp"
#include "settings/PointThreshold.hpp"

#include "hooks/PlayerObject.hpp"
#include "hooks/PlayLayer.hpp"
#include "hooks/PauseLayer.hpp"
#include "hooks/HookDependency.hpp"

void updateEnabledHooks() {
    auto hooks = std::unordered_map<std::string_view, bool>{};

    for (const auto& dep : hookDependencies()) {
        if (dep.isEnabled()) {
            hooks[dep.hook] = true;
        } else if (!hooks.contains(dep.hook)) {
            hooks[dep.hook] = false;
        }
    }

    for (const auto& [hook, enabled] : hooks) {
        setHookEnabled(hook, enabled);
    }

    if (Loader::get()->isModLoaded("absolllute.megahack")) {
        setHookEnabled("PlayerObject::update", true);
    }
}

$on_mod(Loaded) {
    (void)Mod::get()->registerCustomSettingType("enable-wave-trail", &EnableWaveTrailSetting::parse);
    (void)Mod::get()->registerCustomSettingType("enable-ship-trail", &EnableShipTrailSetting::parse);
    (void)Mod::get()->registerCustomSettingType("enable-ufo-trail", &EnableUfoTrailSetting::parse);
    (void)Mod::get()->registerCustomSettingType("enable-swing-trail", &EnableSwingTrailSetting::parse);
    (void)Mod::get()->registerCustomSettingType("enable-cube-trail", &EnableCubeTrailSetting::parse);
    (void)Mod::get()->registerCustomSettingType("enable-ball-trail", &EnableBallTrailSetting::parse);
    (void)Mod::get()->registerCustomSettingType("enable-robot-trail", &EnableRobotTrailSetting::parse);
    (void)Mod::get()->registerCustomSettingType("enable-spider-trail", &EnableSpiderTrailSetting::parse);
    (void)Mod::get()->registerCustomSettingType("trail-in-platformer", &TrailInPlatformerSetting::parse);
    (void)Mod::get()->registerCustomSettingType("trail-color", &TrailColorSetting::parse);
    (void)Mod::get()->registerCustomSettingType("trail-rgb", &TrailRGBSetting::parse);
    (void)Mod::get()->registerCustomSettingType("solid-wave-trail", &SolidWaveTrailSetting::parse);
    (void)Mod::get()->registerCustomSettingType("trail-size", &TrailSizeSetting::parse);
    (void)Mod::get()->registerCustomSettingType("disable-pulse", &DisablePulseSetting::parse);
    (void)Mod::get()->registerCustomSettingType("use-main-player-color", &UseMainPlayerColorSetting::parse);
    (void)Mod::get()->registerCustomSettingType("use-secondary-player-color", &UseSecondaryPlayerColorSetting::parse);
    (void)Mod::get()->registerCustomSettingType("use-glow-player-color", &UseGlowPlayerColorSetting::parse);
    (void)Mod::get()->registerCustomSettingType("hide-regular-trail", &HideRegularTrailSetting::parse);
    (void)Mod::get()->registerCustomSettingType("hide-particles", &HideParticlesSetting::parse);
    (void)Mod::get()->registerCustomSettingType("do-offset", &DoOffsetSetting::parse);
    (void)Mod::get()->registerCustomSettingType("length-limit", &LengthLimitSetting::parse);
    (void)Mod::get()->registerCustomSettingType("point-threshold", &PointThresholdSetting::parse);

    listenForAllSettingChanges([](std::string_view, std::shared_ptr<SettingV3>) {
        if (auto pl = PlayLayer::get()) {
            static_cast<ProPlayLayer*>(pl)->applyPlayerSettings();
        }

        updateEnabledHooks();
    });

    listenForKeybindSettingPresses("open-menu", [](Keybind const& keybind, bool down, bool repeat, double timestamp) {
        if (down && !repeat) {
            toggleSettingsPopup();
        }
    });

    updateEnabledHooks();
}
