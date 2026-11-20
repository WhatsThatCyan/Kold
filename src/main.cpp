#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/CCKeyboardDispatcher.hpp>
#include "AdminPanel.hpp"

using namespace geode::prelude;

// Add a button on the main menu to open the panel
class $modify(MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto menu = this->getChildByID("bottom-menu");
        if (menu) {
            auto btn = CCMenuItemSpriteExtra::create(
                CircleButtonSprite::createWithSpriteFrameName(
                    "GJ_editBtn_001.png", 0.8f, CircleBaseColor::Green, CircleBaseSize::Medium
                ),
                this,
                menu_selector(MenuLayer::onMoreGames) // temporary, we override below
            );

            // Better: create a proper open button
            auto spr = CircleButtonSprite::createWithSpriteFrameName(
                "GJ_editBtn_001.png", 0.75f, CircleBaseColor::Cyan, CircleBaseSize::Medium
            );
            auto openBtn = CCMenuItemSpriteExtra::create(
                spr,
                this,
                [](CCObject*) {
                    if (auto panel = AdminPanel::get()) {
                        panel->toggle();
                    } else {
                        if (auto p = AdminPanel::create()) {
                            CCDirector::sharedDirector()->getRunningScene()->addChild(p);
                        }
                    }
                }
            );
            openBtn->setID("kold-open-btn");
            menu->addChild(openBtn);
            menu->updateLayout();
        }

        return true;
    }
};

// Keyboard shortcut (F8 or K) to toggle the panel
class $modify(CCKeyboardDispatcher) {
    bool dispatchKeyboardMSG(enumKeyCodes key, bool down, bool repeat) {
        if (down && !repeat) {
            if (key == KEY_F8 || key == KEY_K) {
                if (auto panel = AdminPanel::get()) {
                    panel->toggle();
                } else {
                    if (auto p = AdminPanel::create()) {
                        if (auto scene = CCDirector::sharedDirector()->getRunningScene()) {
                            scene->addChild(p);
                        }
                    }
                }
                return true;
            }
        }
        return CCKeyboardDispatcher::dispatchKeyboardMSG(key, down, repeat);
    }
};

// Optional: keep panel alive across scenes if desired
$on_mod(Loaded) {
    log::info("Kold Admin Panel loaded!");
}