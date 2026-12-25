#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include "_Utils.hpp"

using namespace geode::prelude;

STATIC_BOOL_SETTING(waveCheckpointTrailFix, wave-checkpoint-trail-fix);

class $modify(PlayerObject) {
    $override void loadFromCheckpoint(PlayerCheckpoint* object) {
        PlayerObject::loadFromCheckpoint(object);
        // ends with resetStreak, which drops the first point so nothing draws until the next input
        if (s_waveCheckpointTrailFix && m_isDart) m_waveTrail->addPoint(this->getPosition());
    }
};
