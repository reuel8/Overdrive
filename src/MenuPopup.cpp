#include "MenuPopup.hpp"
#include "State.hpp"

#include <algorithm>
#include <charconv>

using namespace geode::prelude;

namespace overdrive {
    static constexpr float POPUP_WIDTH = 360.0f;
    static constexpr float POPUP_HEIGHT = 250.0f;

    MenuPopup* MenuPopup::create() {
        auto ret = new MenuPopup();
        if (ret->init()) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }

    bool MenuPopup::init() {
        if (!Popup::init(POPUP_WIDTH, POPUP_HEIGHT, "GJ_square01.png")) return false;

        this->setTitle("Overdrive");

        // Two columns of toggles.
        float const left = -POPUP_WIDTH / 2 + 30.0f;
        float const right = 15.0f;

        this->addToggle("Noclip", state().noclip, {left, 55.0f});
        this->addToggle("Speedhack", state().speedhack, {left, 20.0f});
        this->addSpeedInput({left, -15.0f});
        this->addToggle("Safe Mode", state().safeMode, {left, -50.0f});

        this->addToggle("Unlock Icons", state().unlockIcons, {right, 55.0f});
        this->addToggle("Practice Music", state().practiceMusic, {right, 20.0f});
        this->addToggle("No Transitions", state().noTransition, {right, -15.0f});

        m_safeModeLabel = CCLabelBMFont::create("", "bigFont.fnt");
        m_safeModeLabel->setScale(0.35f);
        m_mainLayer->addChildAtPosition(m_safeModeLabel, Anchor::Bottom, {0.0f, 22.0f});
        this->refreshSafeModeLabel();

        return true;
    }

    void MenuPopup::addToggle(char const* name, bool& value, CCPoint const& pos) {
        bool* target = &value;
        auto toggle = Toggler::createWithStandardSprites(0.7f, [this, target](Toggler*, bool on) {
            *target = on;
            state().save();
            this->refreshSafeModeLabel();
        });
        toggle->setToggled(value);
        m_mainLayer->addChildAtPosition(toggle, Anchor::Center, pos);

        auto label = CCLabelBMFont::create(name, "bigFont.fnt");
        label->setScale(0.45f);
        label->setAnchorPoint({0.0f, 0.5f});
        m_mainLayer->addChildAtPosition(label, Anchor::Center, {pos.x + 20.0f, pos.y});
    }

    void MenuPopup::addSpeedInput(CCPoint const& pos) {
        auto label = CCLabelBMFont::create("Speed:", "bigFont.fnt");
        label->setScale(0.4f);
        label->setAnchorPoint({0.0f, 0.5f});
        m_mainLayer->addChildAtPosition(label, Anchor::Center, {pos.x + 20.0f, pos.y});

        m_speedInput = TextInput::create(70.0f, "1.0");
        m_speedInput->setCommonFilter(CommonFilter::UFloat);
        m_speedInput->setScale(0.7f);
        m_speedInput->setString(fmt::format("{:.2f}", state().speed));
        m_speedInput->setCallback([this](std::string const& text) {
            float value = 0.0f;
            auto res = std::from_chars(text.data(), text.data() + text.size(), value);
            if (res.ec != std::errc() || value <= 0.0f) return;
            state().speed = std::clamp(value, MIN_SPEED, MAX_SPEED);
            state().save();
            this->refreshSafeModeLabel();
        });
        m_mainLayer->addChildAtPosition(m_speedInput, Anchor::Center, {pos.x + 115.0f, pos.y});
    }

    void MenuPopup::refreshSafeModeLabel() {
        if (!m_safeModeLabel) return;
        if (state().isSafeModeActive()) {
            m_safeModeLabel->setString("Safe Mode is ON: completions won't be saved");
            m_safeModeLabel->setColor({255, 200, 60});
        }
        else {
            m_safeModeLabel->setString("Safe Mode is OFF");
            m_safeModeLabel->setColor({150, 255, 150});
        }
    }

    CCMenuItemSpriteExtra* createMenuButton(CCObject* target, SEL_MenuHandler callback) {
        CCNode* sprite = CCSprite::createWithSpriteFrameName("GJ_optionsBtn_001.png");
        if (!sprite) {
            sprite = ButtonSprite::create("OD");
        }
        sprite->setScale(0.6f);
        auto btn = CCMenuItemSpriteExtra::create(sprite, target, callback);
        btn->setID("menu-button"_spr);
        return btn;
    }
}
