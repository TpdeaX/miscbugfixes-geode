#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include "_Utils.hpp"

using namespace geode::prelude;

STATIC_BOOL_SETTING(dashTrailFix, dash-trail-fix);

class $modify(PlayerObject) {
    $override void stopDashing() {
        bool wasDashing = m_isDashing;
        PlayerObject::stopDashing();
        // startDashing stops the trail, and these modes never restart it on their own
        if (s_dashTrailFix && wasDashing && (m_isShip || m_isBird || m_isSwing))
            this->activateStreak();
    }
};
