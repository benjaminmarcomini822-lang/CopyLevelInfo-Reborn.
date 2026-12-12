#include <Geode/Geode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>

using namespace geode::prelude;

class $modify(CopyLevelInfoLayer, LevelInfoLayer) {
    struct Fields {
        std::string levelInfo;
    };

    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) {
            return false;
        }

        if (level == nullptr) {
            return true;
        }

        // GJGameLevel fields confirmed in the 2.2091 Geode bindings.
        auto levelName = level->m_levelName.empty()
            ? std::string("Unknown")
            : level->m_levelName;

        auto creatorName = level->m_creatorName.empty()
            ? std::string("Unknown")
            : level->m_creatorName;

        auto levelID = std::to_string(level->m_levelID.value());

        m_fields->levelInfo =
            "Level Name: " + levelName +
            "\nLevel ID: " + levelID +
            "\nCreator: " + creatorName;

        auto label = CCLabelBMFont::create("COPY INFO", "bigFont.fnt");
        if (!label) {
            log::warn("CopyLevelInfo: could not create button label");
            return true;
        }

        label->setScale(0.45f);

        auto button = CCMenuItemSpriteExtra::create(
            label,
            this,
            menu_selector(CopyLevelInfoLayer::onCopyLevelInfo)
        );

        auto menu = CCMenu::create();
        if (!button || !menu) {
            log::warn("CopyLevelInfo: could not create copy button");
            return true;
        }

        menu->addChild(button);
        menu->setID("copy-level-info-menu"_spr);

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        menu->setPosition({winSize.width - 62.f, winSize.height - 42.f});
        this->addChild(menu, 100);

        return true;
    }

    void onCopyLevelInfo(CCObject*) {
        if (m_fields->levelInfo.empty()) {
            Notification::create("No level information available", nullptr, 1.5f)->show();
            return;
        }

        clipboard::write(m_fields->levelInfo);
        Notification::create(
            "Level information copied!",
            CCSprite::createWithSpriteFrameName("GJ_completesIcon_001.png"),
            1.5f
        )->show();
    }
};
