#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/CCKeyboardDispatcher.hpp>
#include <Geode/modify/CCScheduler.hpp>
#include <Geode/modify/CCDirector.hpp>
#include "AdminPanel.hpp"
#include "Globals.hpp"

using namespace geode::prelude;

// ===================== NOCLIP =====================
class $modify(PlayLayer) {
    void destroyPlayer(PlayerObject* player, GameObject* object) {
        if (Kold::noclip) {
            return; // Skip death
        }
        PlayLayer::destroyPlayer(player, object);
    }

    // Simple hitbox drawing for the player
    void update(float dt) {
        PlayLayer::update(dt);

        // Hitbox drawing
        static CCDrawNode* hitboxNode = nullptr;

        if (Kold::showHitboxes) {
            if (!hitboxNode) {
                hitboxNode = CCDrawNode::create();
                hitboxNode->setZOrder(9998);
                this->addChild(hitboxNode);
            }

            hitboxNode->clear();

            if (auto player = this->m_player1) {
                auto pos = player->getPosition();
                auto size = player->getContentSize();
                auto scale = player->getScale();

                // Approximate player hitbox (cube is roughly 30x30)
                float w = 30.f * scale;
                float h = 30.f * scale;

                CCPoint verts[4] = {
                    {pos.x - w/2, pos.y - h/2},
                    {pos.x + w/2, pos.y - h/2},
                    {pos.x + w/2, pos.y + h/2},
                    {pos.x - w/2, pos.y + h/2}
                };

                hitboxNode->drawPolygon(verts, 4, {0, 1, 0, 0.15f}, 1.5f, {0, 1, 0, 0.9f});
            }

            if (auto player2 = this->m_player2) {
                if (player2->isVisible()) {
                    auto pos = player2->getPosition();
                    float w = 30.f;
                    float h = 30.f;

                    CCPoint verts[4] = {
                        {pos.x - w/2, pos.y - h/2},
                        {pos.x + w/2, pos.y - h/2},
                        {pos.x + w/2, pos.y + h/2},
                        {pos.x - w/2, pos.y + h/2}
                    };

                    hitboxNode->drawPolygon(verts, 4, {0, 0.6f, 1, 0.15f}, 1.5f, {0, 0.6f, 1, 0.9f});
                }
            }
        } else if (hitboxNode) {
            hitboxNode->clear();
        }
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

// ===================== FPS COUNTER =====================
class $modify(CCDirector) {
    void drawScene() {
        CCDirector::drawScene();

        static CCLabelBMFont* fpsLabel = nullptr;
        static float timer = 0.f;
        static int frames = 0;
        static float currentFps = 0.f;

        if (Kold::showFPS) {
            frames++;
            timer += this->getDeltaTime();

            if (timer >= 0.5f) { // update twice per second
                currentFps = frames / timer;
                frames = 0;
                timer = 0.f;

                if (!fpsLabel) {
                    fpsLabel = CCLabelBMFont::create("0 FPS", "bigFont.fnt");
                    fpsLabel->setScale(0.4f);
                    fpsLabel->setAnchorPoint({1.f, 1.f});
                    fpsLabel->setPosition({
                        this->getWinSize().width - 10.f,
                        this->getWinSize().height - 10.f
                    });
                    fpsLabel->setZOrder(10000);
                    // We add it to the running scene so it stays on top
                }

                if (auto scene = this->getRunningScene()) {
                    if (!fpsLabel->getParent()) {
                        scene->addChild(fpsLabel);
                    }
                    char buf[32];
                    snprintf(buf, sizeof(buf), "%.0f FPS", currentFps);
                    fpsLabel->setString(buf);
                    fpsLabel->setVisible(true);
                }
            }
        } else if (fpsLabel) {
            fpsLabel->setVisible(false);
        }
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
    log::info("Kold Admin Panel loaded!");
    log::info("Features: Noclip, Speedhack, Hitboxes, FPS counter");
}