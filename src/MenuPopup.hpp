#pragma once

#include <Geode/Geode.hpp>

namespace overdrive {
    class MenuPopup : public geode::Popup {
    protected:
        geode::TextInput* m_speedInput = nullptr;
        cocos2d::CCLabelBMFont* m_safeModeLabel = nullptr;

        bool init();
        void addToggle(
            char const* name, bool& value, cocos2d::CCPoint const& pos
        );
        void addSpeedInput(cocos2d::CCPoint const& pos);
        void refreshSafeModeLabel();

    public:
        static MenuPopup* create();
    };

    // Returns a ready-made button that opens the menu.
    CCMenuItemSpriteExtra* createMenuButton(cocos2d::CCObject* target, cocos2d::SEL_MenuHandler callback);
}
