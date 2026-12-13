#include "State.hpp"

#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/CCScheduler.hpp>
#include <Geode/modify/GameManager.hpp>
#include <Geode/modify/GameStatsManager.hpp>
#include <Geode/modify/CCTransitionFade.hpp>

using namespace geode::prelude;
using overdrive::state;

// Noclip + safe mode
class $modify(OverdrivePlayLayer, PlayLayer) {
    void destroyPlayer(PlayerObject* player, GameObject* object) {
        // GD checks for this spike at the start of a level to detect noclip;
        // let it through so the level doesn't get flagged.
        if (state().noclip && object != m_anticheatSpike) {
            return;
        }
        PlayLayer::destroyPlayer(player, object);
    }

    void levelComplete() {
        // In test mode GD doesn't save the completion, stars or orbs.
        if (state().isSafeModeActive()) {
            m_isTestMode = true;
        }
        PlayLayer::levelComplete();
    }
};

// Speedhack: scales the time step of everything the scheduler runs.
class $modify(OverdriveScheduler, CCScheduler) {
    void update(float dt) {
        auto const& s = state();
        if (s.speedhack) {
            dt *= s.speed;
        }
        CCScheduler::update(dt);
    }
};

// Unlock all icons and colours
class $modify(OverdriveGameManager, GameManager) {
    bool isIconUnlocked(int id, IconType type) {
        if (state().unlockIcons) return true;
        return GameManager::isIconUnlocked(id, type);
    }

    bool isColorUnlocked(int id, UnlockType type) {
        if (state().unlockIcons) return true;
        return GameManager::isColorUnlocked(id, type);
    }
};

// Practice music: GD treats item 17 as the "practice music sync" shop item.
class $modify(OverdriveStatsManager, GameStatsManager) {
    bool isItemUnlocked(UnlockType type, int id) {
        if (state().practiceMusic && type == UnlockType::GJItem && id == 17) {
            return true;
        }
        return GameStatsManager::isItemUnlocked(type, id);
    }
};

// No transitions
class $modify(OverdriveTransitionFade, CCTransitionFade) {
    static CCTransitionFade* create(float duration, CCScene* scene) {
        if (state().noTransition) duration = 0.0f;
        return CCTransitionFade::create(duration, scene);
    }
};
