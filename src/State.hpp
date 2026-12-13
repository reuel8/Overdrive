#pragma once

#include <Geode/Geode.hpp>

// Current state of every option in the menu.
// Values are kept in memory (read every frame by the hooks)
// and written to the mod's save data whenever they change.
namespace overdrive {
    struct State {
        bool noclip = false;
        bool speedhack = false;
        float speed = 1.0f;
        bool safeMode = false;
        bool unlockIcons = false;
        bool practiceMusic = false;
        bool noTransition = false;

        // Safe mode is forced on while anything that changes gameplay is active.
        bool isSafeModeActive() const {
            return safeMode || noclip || (speedhack && speed != 1.0f);
        }

        void load();
        void save() const;
    };

    State& state();

    constexpr float MIN_SPEED = 0.1f;
    constexpr float MAX_SPEED = 10.0f;
}
