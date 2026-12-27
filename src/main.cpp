
#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

class $modify(IconBleedsPlayer, PlayerObject) {
    struct Fields {
        CCDrawNode* armorDraw = nullptr;
    };

    void update(float dt) {
        PlayerObject::update(dt);

        if (!Mod::get()->getSettingValue<bool>("enable-armor")) {
            if (m_fields->armorDraw) {
                m_fields->armorDraw->clear();
            }
            return;
        }

        if (!m_fields->armorDraw) {
            m_fields->armorDraw = CCDrawNode::create();
            this->addChild(m_fields->armorDraw, 100);
        }

        auto draw = m_fields->armorDraw;
        draw->clear();

        int count = static_cast<int>(
            Mod::get()->getSettingValue<int64_t>("armor-count")
        );

        count = std::clamp(count, 0, 20);

        for (int i = 0; i < count; i++) {
            float radius = 22.f + i * 5.f;

            draw->drawCircle(
                CCPointZero,
                radius,
                0.f,
                48,
                false,
                2.f,
                ccc4f(1.f, 0.15f, 0.15f, 0.9f)
            );
        }
    }
};
