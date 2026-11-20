#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/CCKeyboardDispatcher.hpp>
#include <Geode/modify/CCScheduler.hpp>
#include "AdminPanel.hpp"
#include "Globals.hpp"

using namespace geode::prelude;

// ===================== NOCLIP =====================
class $modify(PlayLayer) {
    void destroyPlayer(PlayerObject* player, GameObject* object) {
        if (Kold::noclip) {
            // Skip death
            return;
        }
        PlayLayer::destroyPlayer(player, object);
    }
};

// ===================== SPEEDHACK =====================
class $modify(CCScheduler) {
    void update(float dt) {
        if (Kold::speedhack) {
            dt *= Kold::speedValue;
        }
        CCScheduler::update(dt);
    }
};

// ===================== OPEN BUTTON ON MENU =====================
class $modify(MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        if (auto menu = this->getChildByID("bottom-menu")) {
            auto spr = CircleButtonSprite::createWithSpriteFrameName(
                "GJ_editBtn_001.png", 0.75f, CircleBaseColor::Cyan, CircleBaseSize::Medium
            );
            auto openBtn = CCMenuItemSpriteExtra::create(
                spr,
                this,
                [](CCObject*) {
                    if (auto panel = AdminPanel::get()) {
                        panel->toggle();
                    } else if (auto p = AdminPanel::create()) {
                        if (auto scene = CCDirector::sharedDirector()->getRunningScene()) {
                            scene->addChild(p);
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

// ===================== HOTKEYS (F8 / K) =====================
class $modify(CCKeyboardDispatcher) {
    bool dispatchKeyboardMSG(enumKeyCodes key, bool down, bool repeat) {
        if (down && !repeat) {
            if (key == KEY_F8 || key == KEY_K) {
                if (auto panel = AdminPanel::get()) {
                    panel->toggle();
                } else if (auto p = AdminPanel::create()) {
                    if (auto scene = CCDirector::sharedDirector()->getRunningScene()) {
                        scene->addChild(p);
                    }
                }
                return true;
            }
        }
        return CCKeyboardDispatcher::dispatchKeyboardMSG(key, down, repeat);
    }
};

$on_mod(Loaded) {
    log::info("Kold Admin Panel loaded! Noclip + Speedhack hooks active.");
}