#include "MenuPopup.hpp"

#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

// Button on the main menu, middle of the left edge.
class $modify(OverdriveMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto winSize = CCDirector::get()->getWinSize();
        auto menu = CCMenu::create();
        menu->setID("menu"_spr);
        menu->setPosition({30.0f, winSize.height / 2});
        menu->addChild(overdrive::createMenuButton(this, menu_selector(OverdriveMenuLayer::onOverdrive)));
        this->addChild(menu, 10);

        return true;
    }

    void onOverdrive(CCObject*) {
        if (auto popup = overdrive::MenuPopup::create()) popup->show();
    }
};

// Button in the pause menu, bottom-right corner.
class $modify(OverdrivePauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto winSize = CCDirector::get()->getWinSize();
        auto menu = CCMenu::create();
        menu->setID("menu"_spr);
        menu->setPosition({winSize.width - 30.0f, 30.0f});
        menu->addChild(overdrive::createMenuButton(this, menu_selector(OverdrivePauseLayer::onOverdrive)));
        this->addChild(menu, 10);
    }

    void onOverdrive(CCObject*) {
        if (auto popup = overdrive::MenuPopup::create()) popup->show();
    }
};
