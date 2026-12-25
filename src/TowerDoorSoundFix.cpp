#include <Geode/Geode.hpp>
#include <Geode/modify/LevelAreaLayer.hpp>
#include "_Utils.hpp"

using namespace geode::prelude;

STATIC_BOOL_SETTING(towerDoorSoundFix, tower-door-sound-fix);

class $modify(LevelAreaLayer) {
    // the door button plays its sound on every click, even though only the first one does anything
    $override void onClickDoor(CCObject* sender) {
        bool wasEntering = m_enteringTower;
        LevelAreaLayer::onClickDoor(sender);
        if (!s_towerDoorSoundFix || wasEntering || !m_enteringTower) return;
        if (auto button = typeinfo_cast<CCMenuItem*>(sender)) button->setEnabled(false);
    }
};
