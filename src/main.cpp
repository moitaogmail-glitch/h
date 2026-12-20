#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>

using namespace geode::prelude;

class $modify(MyPlayLayer, PlayLayer) {
    struct Fields {
        int m_clicks = 0;
        CCLabelBMFont* m_counterLabel = nullptr;
    };

    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) {
            return false;
        }

        auto winSize = CCDirector::get()->getWinSize();

        m_fields->m_counterLabel = CCLabelBMFont::create("Clicks: 0", "bigFont.fnt");
        m_fields->m_counterLabel->setScale(0.4f);
        m_fields->m_counterLabel->setAnchorPoint({0.f, 1.f});
        m_fields->m_counterLabel->setPosition({10.f, winSize.height - 10.f});
        m_fields->m_counterLabel->setOpacity(180);
        m_fields->m_counterLabel->setZOrder(100);

        this->addChild(m_fields->m_counterLabel);
        return true;
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        m_fields->m_clicks = 0;
        if (m_fields->m_counterLabel) {
            m_fields->m_counterLabel->setString("Clicks: 0");
        }
    }

    void incrementClicks() {
        m_fields->m_clicks++;
        if (m_fields->m_counterLabel) {
            m_fields->m_counterLabel->setString(
                fmt::format("Clicks: {}", m_fields->m_clicks).c_str()
            );
        }
    }
};

class $modify(GJBaseGameLayer) {
    void handleButton(bool down, int button, bool isPlayer1) {
        GJBaseGameLayer::handleButton(down, button, isPlayer1);

        if (down) {
            if (auto playLayer = typeinfo_cast<MyPlayLayer*>(PlayLayer::get())) {
                playLayer->incrementClicks();
            }
        }
    }
};
