#pragma once

#include <Geode/ui/GeodeUI.hpp>

using namespace geode::prelude;

enum Gamemode {
    Any = 0,
    Cube = 1,
    Ship = 2,
    Ball = 3,
    Ufo = 4,
    Wave = 5,
    Robot = 6,
    Spider = 7,
    Swing = 8
};

template <string::ConstexprString S, typename T>
const T& getSettingFast() {
    static T value = (
        listenForSettingChanges<T>(S.data(), [](T val) {
            value = val;
        }),
        Mod::get()->getSettingValue<T>(S.data())
    );

    return value;
}

inline auto& getPopup() {
    static Popup* s_modPopup = nullptr;
    return s_modPopup;
}

static void toggleSettingsPopup() {
    auto& s_modPopup = getPopup();

    if (!s_modPopup) {
        s_modPopup = openSettingsPopup(Mod::get(), false);
        return;
    }

    if (auto scene = CCScene::get()) {
        for (auto node : scene->getChildrenExt()) {
            if (s_modPopup == node) {
                static_cast<FLAlertLayer*>(node)->keyBackClicked();
                return;
            }
        }
    }

    s_modPopup = openSettingsPopup(Mod::get(), false);
}

static void setHookEnabled(std::string_view name, bool enabled) {
    for (auto hook : Mod::get()->getHooks()) {
        if (hook->getDisplayName() == name) {
            (void)(enabled ? hook->enable() : hook->disable());
            break;
        }
    }
}

static std::string_view gamemodeToString(Gamemode gamemode) {
    switch (gamemode) {
        default:
        case Gamemode::Cube: return "Cube";
        case Gamemode::Ship: return "Ship";
        case Gamemode::Ball: return "Ball";
        case Gamemode::Ufo: return "Ufo";
        case Gamemode::Wave: return "Wave";
        case Gamemode::Robot: return "Robot";
        case Gamemode::Spider: return "Spider";
        case Gamemode::Swing: return "Swing";
    }
}