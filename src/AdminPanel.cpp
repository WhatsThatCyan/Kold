#include "AdminPanel.hpp"
#include <Geode/binding/PlayLayer.hpp>
#include <Geode/binding/GameManager.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>
#include <Geode/ui/GeodeUI.hpp>

static AdminPanel* s_instance = nullptr;

AdminPanel* AdminPanel::get() {
    return s_instance;
}

AdminPanel* AdminPanel::create() {
    auto ret = new AdminPanel();
    if (ret && ret->init()) {
        ret->autorelease();
        s_instance = ret;
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}

bool AdminPanel::init() {
    if (!CCLayer::init()) return false;

    this->setTouchEnabled(true);
    this->setKeypadEnabled(true);
    this->setZOrder(9999);

    setupUI();
    return true;
}

void AdminPanel::setupUI() {
    auto winSize = CCDirector::sharedDirector()->getWinSize();

    // ========== MAIN PANEL ==========
    m_mainPanel = CCNode::create();
    m_mainPanel->setContentSize({340.f, 280.f});
    m_mainPanel->setPosition({winSize.width / 2 - 170.f, winSize.height / 2 - 140.f});
    this->addChild(m_mainPanel);

    // Background
    auto bg = CCScale9Sprite::create("GJ_square01.png");
    bg->setContentSize({340.f, 280.f});
    bg->setPosition({170.f, 140.f});
    bg->setOpacity(230);
    bg->setColor({30, 30, 40});
    m_mainPanel->addChild(bg);

    // Title bar background
    auto titleBar = CCScale9Sprite::create("GJ_square02.png");
    titleBar->setContentSize({340.f, 36.f});
    titleBar->setPosition({170.f, 262.f});
    titleBar->setColor({50, 50, 70});
    m_mainPanel->addChild(titleBar);

    // Title
    m_titleLabel = CCLabelBMFont::create("Kold Admin Panel", "bigFont.fnt");
    m_titleLabel->setScale(0.45f);
    m_titleLabel->setPosition({170.f, 262.f});
    m_mainPanel->addChild(m_titleLabel);

    // Close button
    auto closeBtn = CCMenuItemSpriteExtra::create(
        CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png"),
        this,
        menu_selector(AdminPanel::onClose)
    );
    closeBtn->setScale(0.6f);
    closeBtn->setPosition({320.f, 262.f});

    // Hide button
    auto hideSpr = ButtonSprite::create("Hide", "goldFont.fnt", "GJ_button_01.png", 0.6f);
    auto hideBtn = CCMenuItemSpriteExtra::create(hideSpr, this, menu_selector(AdminPanel::onHide));
    hideBtn->setPosition({280.f, 262.f});
    hideBtn->setScale(0.7f);

    auto topMenu = CCMenu::create();
    topMenu->setPosition({0, 0});
    topMenu->addChild(closeBtn);
    topMenu->addChild(hideBtn);
    m_mainPanel->addChild(topMenu);

    // Category buttons
    createCategoryButtons(m_mainPanel);

    // Content containers
    m_playerContent = CCNode::create();
    m_levelContent = CCNode::create();
    m_visualContent = CCNode::create();
    m_miscContent = CCNode::create();

    m_mainPanel->addChild(m_playerContent);
    m_mainPanel->addChild(m_levelContent);
    m_mainPanel->addChild(m_visualContent);
    m_mainPanel->addChild(m_miscContent);

    // ===== PLAYER CATEGORY =====
    {
        float y = 200.f;
        auto addToggle = [&](const char* text, SEL_MenuHandler callback, bool* state) {
            auto btn = CCMenuItemToggler::createWithStandardSprites(this, callback, 0.7f);
            btn->toggle(*state);
            btn->setPosition({50.f, y});

            auto label = CCLabelBMFont::create(text, "bigFont.fnt");
            label->setScale(0.4f);
            label->setAnchorPoint({0.f, 0.5f});
            label->setPosition({75.f, y});

            auto menu = CCMenu::create();
            menu->setPosition({0, 0});
            menu->addChild(btn);
            m_playerContent->addChild(menu);
            m_playerContent->addChild(label);
            y -= 35.f;
        };

        addToggle("Noclip", menu_selector(AdminPanel::onToggleNoclip), &m_noclip);
        addToggle("Speedhack (1.5x)", menu_selector(AdminPanel::onToggleSpeed), &m_speedhack);
        addToggle("Show Hitboxes", menu_selector(AdminPanel::onToggleHitboxes), &m_showHitboxes);
    }

    // ===== LEVEL CATEGORY =====
    {
        auto makeBtn = [&](const char* text, SEL_MenuHandler cb, float y) {
            auto spr = ButtonSprite::create(text, "bigFont.fnt", "GJ_button_01.png", 0.6f);
            auto btn = CCMenuItemSpriteExtra::create(spr, this, cb);
            btn->setPosition({170.f, y});
            auto menu = CCMenu::create();
            menu->setPosition({0, 0});
            menu->addChild(btn);
            m_levelContent->addChild(menu);
        };

        makeBtn("Copy Level ID", menu_selector(AdminPanel::onCopyLevelID), 200.f);
        makeBtn("Restart Level", menu_selector(AdminPanel::onRestartLevel), 155.f);
    }

    // ===== VISUAL CATEGORY =====
    {
        float y = 200.f;
        auto addToggle = [&](const char* text, SEL_MenuHandler callback, bool* state) {
            auto btn = CCMenuItemToggler::createWithStandardSprites(this, callback, 0.7f);
            btn->toggle(*state);
            btn->setPosition({50.f, y});

            auto label = CCLabelBMFont::create(text, "bigFont.fnt");
            label->setScale(0.4f);
            label->setAnchorPoint({0.f, 0.5f});
            label->setPosition({75.f, y});

            auto menu = CCMenu::create();
            menu->setPosition({0, 0});
            menu->addChild(btn);
            m_visualContent->addChild(menu);
            m_visualContent->addChild(label);
            y -= 35.f;
        };

        addToggle("Show FPS", menu_selector(AdminPanel::onToggleFPS), &m_showFPS);
    }

    // ===== MISC CATEGORY =====
    {
        auto spr = ButtonSprite::create("Open Geode", "bigFont.fnt", "GJ_button_05.png", 0.6f);
        auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(AdminPanel::onOpenGeode));
        btn->setPosition({170.f, 200.f});
        auto menu = CCMenu::create();
        menu->setPosition({0, 0});
        menu->addChild(btn);
        m_miscContent->addChild(menu);

        auto info = CCLabelBMFont::create("Kold v1.0.0\nMade with Geode", "chatFont.fnt");
        info->setScale(0.55f);
        info->setPosition({170.f, 120.f});
        info->setAlignment(kCCTextAlignmentCenter);
        m_miscContent->addChild(info);
    }

    // Start on player tab
    switchCategory(0);

    // ========== FLOATING K BUTTON ==========
    m_floatingButton = CCNode::create();
    m_floatingButton->setVisible(false);
    m_floatingButton->setPosition({60.f, winSize.height - 80.f});
    this->addChild(m_floatingButton);

    auto kBg = CCScale9Sprite::create("GJ_button_01.png");
    kBg->setContentSize({50.f, 50.f});
    kBg->setPosition({25.f, 25.f});
    kBg->setColor({80, 40, 140});
    m_floatingButton->addChild(kBg);

    auto kLabel = CCLabelBMFont::create("K", "bigFont.fnt");
    kLabel->setScale(0.7f);
    kLabel->setPosition({25.f, 25.f});
    m_floatingButton->addChild(kLabel);

    auto kBtn = CCMenuItemSpriteExtra::create(
        CCNode::create(), // invisible hit area, we handle touch ourselves mostly
        this,
        menu_selector(AdminPanel::onShowFromFloating)
    );
    kBtn->setContentSize({50.f, 50.f});
    kBtn->setPosition({25.f, 25.f});

    auto kMenu = CCMenu::create();
    kMenu->setPosition({0, 0});
    kMenu->addChild(kBtn);
    m_floatingButton->addChild(kMenu);
}

void AdminPanel::createCategoryButtons(CCNode* parent) {
    auto makeCatBtn = [&](const char* text, int cat, float x) {
        auto spr = ButtonSprite::create(text, "bigFont.fnt", "GJ_button_04.png", 0.5f);
        auto btn = CCMenuItemSpriteExtra::create(spr, this, [this, cat](CCObject*) {
            this->switchCategory(cat);
        });
        btn->setPosition({x, 225.f});
        return btn;
    };

    auto menu = CCMenu::create();
    menu->setPosition({0, 0});

    // Using lambdas is a bit awkward with CCMenuItem, so simpler approach:
    auto playerBtn = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Player", "bigFont.fnt", "GJ_button_04.png", 0.45f),
        this, menu_selector(AdminPanel::onClose) // temporary, we override
    );
    // Better: just use different selectors or a single handler with tags.

    // Simpler implementation with tags
    auto addCat = [&](const char* name, int tag, float x) {
        auto spr = ButtonSprite::create(name, "bigFont.fnt", "GJ_button_04.png", 0.42f);
        auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(AdminPanel::onClose));
        btn->setTag(tag);
        btn->setPosition({x, 225.f});
        // We'll handle category switch differently
        menu->addChild(btn);
    };

    // Actually let's make proper category switchers
    auto pBtn = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Player", "bigFont.fnt", "GJ_button_04.png", 0.42f),
        this, [this](auto) { switchCategory(0); }
    );
    pBtn->setPosition({55.f, 225.f});

    auto lBtn = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Level", "bigFont.fnt", "GJ_button_04.png", 0.42f),
        this, [this](auto) { switchCategory(1); }
    );
    lBtn->setPosition({130.f, 225.f});

    auto vBtn = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Visual", "bigFont.fnt", "GJ_button_04.png", 0.42f),
        this, [this](auto) { switchCategory(2); }
    );
    vBtn->setPosition({205.f, 225.f});

    auto mBtn = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Misc", "bigFont.fnt", "GJ_button_04.png", 0.42f),
        this, [this](auto) { switchCategory(3); }
    );
    mBtn->setPosition({280.f, 225.f});

    menu->addChild(pBtn);
    menu->addChild(lBtn);
    menu->addChild(vBtn);
    menu->addChild(mBtn);
    parent->addChild(menu);
}

void AdminPanel::switchCategory(int category) {
    m_playerContent->setVisible(category == 0);
    m_levelContent->setVisible(category == 1);
    m_visualContent->setVisible(category == 2);
    m_miscContent->setVisible(category == 3);
}

// ========== DRAG SUPPORT ==========
bool AdminPanel::ccTouchBegan(CCTouch* touch, CCEvent* event) {
    auto loc = touch->getLocation();

    if (m_mainPanel->isVisible()) {
        auto panelBox = m_mainPanel->boundingBox();
        // Convert to world
        auto worldPos = m_mainPanel->getParent()->convertToWorldSpace(m_mainPanel->getPosition());
        CCRect worldBox = {worldPos.x, worldPos.y, panelBox.size.width, panelBox.size.height};

        // Title bar area for dragging (top ~40px)
        if (loc.x >= worldBox.origin.x && loc.x <= worldBox.origin.x + worldBox.size.width &&
            loc.y >= worldBox.origin.y + worldBox.size.height - 40.f &&
            loc.y <= worldBox.origin.y + worldBox.size.height) {
            m_isDragging = true;
            m_dragOffset = loc - worldPos;
            return true;
        }
    }

    if (m_floatingButton->isVisible()) {
        auto btnPos = m_floatingButton->getPosition();
        CCRect btnBox = {btnPos.x, btnPos.y, 50.f, 50.f};
        if (btnBox.containsPoint(loc)) {
            m_isFloatingDragging = true;
            m_floatingDragOffset = loc - btnPos;
            return true;
        }
    }

    return false;
}

void AdminPanel::ccTouchMoved(CCTouch* touch, CCEvent* event) {
    auto loc = touch->getLocation();

    if (m_isDragging && m_mainPanel) {
        m_mainPanel->setPosition(loc - m_dragOffset);
    }
    if (m_isFloatingDragging && m_floatingButton) {
        m_floatingButton->setPosition(loc - m_floatingDragOffset);
    }
}

void AdminPanel::ccTouchEnded(CCTouch* touch, CCEvent* event) {
    m_isDragging = false;
    m_isFloatingDragging = false;
}

// ========== ACTIONS ==========
void AdminPanel::onClose(CCObject*) {
    this->removeFromParent();
    s_instance = nullptr;
}

void AdminPanel::onHide(CCObject*) {
    hide();
}

void AdminPanel::onShowFromFloating(CCObject*) {
    show();
}

void AdminPanel::show() {
    m_mainPanel->setVisible(true);
    m_floatingButton->setVisible(false);
}

void AdminPanel::hide() {
    m_mainPanel->setVisible(false);
    m_floatingButton->setVisible(true);
}

void AdminPanel::toggle() {
    if (m_mainPanel->isVisible()) hide();
    else show();
}

void AdminPanel::onToggleNoclip(CCObject*) {
    m_noclip = !m_noclip;
    // TODO: actual noclip implementation via PlayLayer hooks
    log::info("Noclip {}", m_noclip ? "enabled" : "disabled");
}

void AdminPanel::onToggleSpeed(CCObject*) {
    m_speedhack = !m_speedhack;
    m_speedValue = m_speedhack ? 1.5f : 1.0f;
    // TODO: apply speed via GameManager or scheduler
    log::info("Speedhack {}", m_speedhack ? "1.5x" : "1.0x");
}

void AdminPanel::onToggleHitboxes(CCObject*) {
    m_showHitboxes = !m_showHitboxes;
    log::info("Hitboxes {}", m_showHitboxes ? "shown" : "hidden");
}

void AdminPanel::onToggleFPS(CCObject*) {
    m_showFPS = !m_showFPS;
    log::info("FPS display {}", m_showFPS ? "on" : "off");
}

void AdminPanel::onCopyLevelID(CCObject*) {
    if (auto pl = PlayLayer::get()) {
        if (auto level = pl->m_level) {
            auto id = std::to_string(level->m_levelID.value());
            clipboard::write(id);
            Notification::create("Level ID copied: " + id, NotificationIcon::Success)->show();
            return;
        }
    }
    Notification::create("No level loaded", NotificationIcon::Error)->show();
}

void AdminPanel::onRestartLevel(CCObject*) {
    if (auto pl = PlayLayer::get()) {
        pl->resetLevel();
    } else {
        Notification::create("Not in a level", NotificationIcon::Error)->show();
    }
}

void AdminPanel::onOpenGeode(CCObject*) {
    openModsList();
}