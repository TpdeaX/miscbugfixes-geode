#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include "_Utils.hpp"

using namespace geode::prelude;

STATIC_BOOL_SETTING(dashScaleFix, dash-scale-fix);

// based on cgytrus' fix (#44)
// dashing shrinks the cube icon to 0.9 and stopping only restores it while still a cube or ball,
// and unlike the other portals, leaving robot or ball never resets the icon
class $modify(DashScalePlayer, PlayerObject) {
    void restoreIconScale() {
        // a dash still in progress restores it by itself when it stops
        if (!s_dashScaleFix || m_isDashing) return;
        m_iconSprite->setScale(1.f);
        m_iconGlow->setScale(1.f);
    }

    $override void toggleRobotMode(bool on, bool noEffects) {
        bool leaving = !on && m_isRobot;
        PlayerObject::toggleRobotMode(on, noEffects);
        if (leaving) restoreIconScale();
    }

    $override void toggleRollMode(bool on, bool noEffects) {
        bool leaving = !on && m_isBall;
        PlayerObject::toggleRollMode(on, noEffects);
        if (leaving) restoreIconScale();
    }
};
