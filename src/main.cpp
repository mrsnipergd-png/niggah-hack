#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <geode.custom-keybinds/include/Keybinds.hpp>

using namespace geode::prelude;

namespace {
    class MrSniperPopup final : public Popup {
    protected:
        bool m_showFPS = false;
        bool m_noclipIndicator = false;
        bool m_hitboxDisplay = false;
        CCLabelBMFont* m_status = nullptr;
        CCLabelBMFont* m_fpsButtonLabel = nullptr;
        CCLabelBMFont* m_noclipButtonLabel = nullptr;
        CCLabelBMFont* m_hitboxButtonLabel = nullptr;

        void updateToggle(CCLabelBMFont* label, char const* name, bool enabled) {
            if (label) {
                auto text = fmt::format("{}: {}", name, enabled ? "ON" : "OFF");
                label->setString(text.c_str());
            }
        }

        void onFPS(CCObject*) {
            m_showFPS = !m_showFPS;
            updateToggle(m_fpsButtonLabel, "FPS", m_showFPS);
            if (m_status) m_status->setString("FPS toggle is a UI preview for now.");
        }

        void onNoclip(CCObject*) {
            m_noclipIndicator = !m_noclipIndicator;
            updateToggle(m_noclipButtonLabel, "Noclip indicator", m_noclipIndicator);
            if (m_status) m_status->setString("Noclip indicator preview only.");
        }

        void onHitboxes(CCObject*) {
            m_hitboxDisplay = !m_hitboxDisplay;
            updateToggle(m_hitboxButtonLabel, "Hitboxes", m_hitboxDisplay);
            if (m_status) m_status->setString("Hitbox display preview only.");
        }

        void onTabPlayer(CCObject*) {
            if (m_status) m_status->setString("PLAYER  |  Player-related options will go here.");
        }

        void onTabLevel(CCObject*) {
            if (m_status) m_status->setString("LEVEL  |  Level tools will go here.");
        }

        void onTabVisuals(CCObject*) {
            if (m_status) m_status->setString("VISUALS  |  Visual options will go here.");
        }

        void onTabMisc(CCObject*) {
            if (m_status) m_status->setString("MISC  |  Extra utilities will go here.");
        }

    public:
        static MrSniperPopup* create() {
            auto ret = new MrSniperPopup();
            if (ret->init(300.f, 205.f)) {
                ret->autorelease();
                return ret;
            }
            delete ret;
            return nullptr;
        }

        bool setup() {
            this->setTitle("MrSniper UI");

            auto* subtitle = CCLabelBMFont::create("GEOMETRY DASH  /  CONTROL PANEL", "goldFont.fnt");
            subtitle->setScale(0.38f);
            m_mainLayer->addChildAtPosition(subtitle, Anchor::Top, {0.f, -25.f});

            auto* sideMenu = CCMenu::create();
            sideMenu->setPosition({-95.f, -5.f});
            m_mainLayer->addChildAtPosition(sideMenu, Anchor::Center);

            auto makeTab = [this, sideMenu](char const* title, SEL_MenuHandler callback, float y) {
                auto* label = CCLabelBMFont::create(title, "bigFont.fnt");
                label->setScale(0.42f);
                auto* item = CCMenuItemLabel::create(label, this, callback);
                item->setPosition({0.f, y});
                sideMenu->addChild(item);
            };

            makeTab("PLAYER", menu_selector(MrSniperPopup::onTabPlayer), 48.f);
            makeTab("LEVEL", menu_selector(MrSniperPopup::onTabLevel), 16.f);
            makeTab("VISUALS", menu_selector(MrSniperPopup::onTabVisuals), -16.f);
            makeTab("MISC", menu_selector(MrSniperPopup::onTabMisc), -48.f);

            auto* content = CCNode::create();
            content->setContentSize({185.f, 125.f});
            m_mainLayer->addChildAtPosition(content, Anchor::Center, {48.f, -8.f});

            auto* heading = CCLabelBMFont::create("QUICK TOGGLES", "goldFont.fnt");
            heading->setAnchorPoint({0.f, 0.5f});
            heading->setScale(0.48f);
            heading->setPosition({0.f, 105.f});
            content->addChild(heading);

            auto makeToggle = [this, content](char const* title, SEL_MenuHandler callback, CCLabelBMFont** out, float y) {
                auto* label = CCLabelBMFont::create(title, "bigFont.fnt");
                label->setScale(0.42f);
                *out = label;
                auto* item = CCMenuItemLabel::create(label, this, callback);
                auto* menu = CCMenu::createWithItem(item);
                menu->setPosition({82.f, y});
                content->addChild(menu);
            };

            makeToggle("FPS: OFF", menu_selector(MrSniperPopup::onFPS), &m_fpsButtonLabel, 78.f);
            makeToggle("Noclip indicator: OFF", menu_selector(MrSniperPopup::onNoclip), &m_noclipButtonLabel, 48.f);
            makeToggle("Hitboxes: OFF", menu_selector(MrSniperPopup::onHitboxes), &m_hitboxButtonLabel, 18.f);

            m_status = CCLabelBMFont::create("Select a category or toggle.", "bigFont.fnt");
            m_status->setScale(0.32f);
            m_status->setAnchorPoint({0.f, 0.5f});
            m_status->setPosition({0.f, -4.f});
            content->addChild(m_status);

            auto* footer = CCLabelBMFont::create("MrSniper UI  •  v1.0.0  •  UI prototype", "chatFont.fnt");
            footer->setScale(0.42f);
            m_mainLayer->addChildAtPosition(footer, Anchor::Bottom, {0.f, 12.f});
            return true;
        }
    };
}

class $modify(MrSniperMenuLayer, MenuLayer) {
    void onOpenMrSniperUI(CCObject*) {
        log::info("MrSniper UI button pressed");
        MrSniperPopup::create()->show();
    }

    bool init() {
        if (!MenuLayer::init()) return false;

        g_menuLayer = this;\n        log::info("Adding MrSniper UI button to MenuLayer");
        auto* label = CCLabelBMFont::create("MR UI", "bigFont.fnt");
        auto* button = CCMenuItemLabel::create(
            label, this, menu_selector(MrSniperMenuLayer::onOpenMrSniperUI)
        );

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        auto* menu = CCMenu::createWithItem(button);
        menu->setPosition({0.f, 0.f});
        button->setPosition({winSize.width - 65.f, winSize.height - 35.f});
        this->addChild(menu, 10000);

        return true;
    }
};

$execute {
    using namespace keybinds;
    BindManager::get()->registerBindable({
        "toggle-menu"_spr,
        "Open / close MrSniper UI",
        "F4",
        { Keybind::create(KEY_F4, Modifier::None) },
        "MrSniper UI"
    });

    new EventListener([](InvokeBindEvent* event) {
        if (!event->isDown()) return ListenerResult::Propagate;
        if (g_menuLayer && g_menuLayer->isRunning()) {
            MrSniperPopup::create()->show();
        }
        return ListenerResult::Propagate;
    }, InvokeBindFilter(nullptr, "toggle-menu"_spr));
}
