#pragma once

#include "Includes.hpp"

#include <Geode/modify/PlayLayer.hpp>

class $modify(ProPlayLayer, PlayLayer) {

    void applyPlayerSettings();

    $override
    void setupHasCompleted();
    void resetLevel();
    void destroyPlayer(PlayerObject*, GameObject*);

};
