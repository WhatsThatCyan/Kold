#pragma once

#include <Geode/Geode.hpp>

using namespace geode::prelude;

class AdminPanel : public CCLayer {
protected:
    CCNode* m_mainPanel = nullptr;
    CCNode* m_floatingButton = nullptr;
    CCLabelBMFont* m_titleLabel = nullptr;

    bool m_isDragging = false;
    bool m_isFloatingDragging = false;
    CCPoint m_dragOffset;
    CCPoint m_floatingDragOffset;

    bool m_noclip = false;
    bool m_speedhack = false;
    float m_speedValue = 1.0f;
    bool m_showHitboxes = false;
    bool m_showFPS = true;

    // Category content nodes
    CCNode* m_playerContent = nullptr;
    CCNode* m_levelContent = nullptr;
    CCNode* m_visualContent = nullptr;
    CCNode* m_miscContent = nullptr;
    CCNode* m_currentContent = nullptr;

    bool init() override;
    void setupUI();
    void createCategoryButtons(CCNode* parent);
    void switchCategory(int category);

    // Drag handling
    bool ccTouchBegan(CCTouch* touch, CCEvent* event) override;
    void ccTouchMoved(CCTouch* touch, CCEvent* event) override;
    void ccTouchEnded(CCTouch* touch, CCEvent* event) override;

    void onClose(CCObject*);
    void onHide(CCObject*);
    void onShowFromFloating(CCObject*);
    void onToggleNoclip(CCObject*);
    void onToggleSpeed(CCObject*);
    void onToggleHitboxes(CCObject*);
    void onToggleFPS(CCObject*);
    void onCopyLevelID(CCObject*);
    void onRestartLevel(CCObject*);
    void onOpenGeode(CCObject*);

public:
    static AdminPanel* create();
    static AdminPanel* get();

    void show();
    void hide();
    void toggle();
};