#include "State.hpp"

#include <algorithm>

using namespace geode::prelude;

namespace overdrive {
    State& state() {
        static State s;
        return s;
    }

    void State::load() {
        auto mod = Mod::get();
        noclip = mod->getSavedValue<bool>("noclip", false);
        speedhack = mod->getSavedValue<bool>("speedhack", false);
        speed = std::clamp(mod->getSavedValue<float>("speed", 1.0f), MIN_SPEED, MAX_SPEED);
        safeMode = mod->getSavedValue<bool>("safe-mode", false);
        unlockIcons = mod->getSavedValue<bool>("unlock-icons", false);
        practiceMusic = mod->getSavedValue<bool>("practice-music", false);
        noTransition = mod->getSavedValue<bool>("no-transition", false);
    }

    void State::save() const {
        auto mod = Mod::get();
        mod->setSavedValue<bool>("noclip", noclip);
        mod->setSavedValue<bool>("speedhack", speedhack);
        mod->setSavedValue<float>("speed", speed);
        mod->setSavedValue<bool>("safe-mode", safeMode);
        mod->setSavedValue<bool>("unlock-icons", unlockIcons);
        mod->setSavedValue<bool>("practice-music", practiceMusic);
        mod->setSavedValue<bool>("no-transition", noTransition);
    }
}

$on_mod(Loaded) {
    overdrive::state().load();
}
