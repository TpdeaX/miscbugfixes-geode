#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include "_Utils.hpp"

using namespace geode::prelude;

STATIC_BOOL_SETTING(dashTrailFix, dash-trail-fix);

// dying, finishing and resetting also end the dash, but the trail has to stay off there
static bool s_leaving = false;

class $modify(PlayerObject) {
    $override void stopDashing() {
        bool wasDashing = m_isDashing;
        PlayerObject::stopDashing();
        // startDashing stops the trail, and these modes never restart it on their own
        if (s_dashTrailFix && !s_leaving && wasDashing && (m_isShip || m_isBird || m_isSwing))
            this->activateStreak();
    }

    $override void playerDestroyed(bool noEffects) {
        s_leaving = true;
        PlayerObject::playerDestroyed(noEffects);
        s_leaving = false;
    }

    $override void playCompleteEffect(bool noEffects, bool instant) {
        s_leaving = true;
        PlayerObject::playCompleteEffect(noEffects, instant);
        s_leaving = false;
    }

    $override void resetObject() {
        s_leaving = true;
        PlayerObject::resetObject();
        s_leaving = false;
    }
};
