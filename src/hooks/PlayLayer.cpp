#include "PlayLayer.hpp"
#include "PlayerObject.hpp"

void ProPlayLayer::applyPlayerSettings() {
    static_cast<ProPlayerObject*>(m_player1)->applyAllSettings();
    static_cast<ProPlayerObject*>(m_player2)->applyAllSettings();
}

void ProPlayLayer::setupHasCompleted() {
    PlayLayer::setupHasCompleted();
    this->applyPlayerSettings();
}

void ProPlayLayer::resetLevel() {
    PlayLayer::resetLevel();

    queueInMainThread([this, selfref = WeakRef(this)] {
        if (selfref.lock()) {
            this->applyPlayerSettings();
        }
    });
}

void ProPlayLayer::destroyPlayer(PlayerObject* p0, GameObject* p1) {
    if (!m_player1->m_isDead && p1 != m_anticheatSpike) {
        PlayLayer::destroyPlayer(p0, p1);

        static_cast<ProPlayerObject*>(m_player1)->justDied();
        static_cast<ProPlayerObject*>(m_player2)->justDied();

        return;
    }

    PlayLayer::destroyPlayer(p0, p1);
}
