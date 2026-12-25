#include <Geode/Geode.hpp>
#include <Geode/modify/CCMotionStreak.hpp>
#include <cmath>
#include "_Utils.hpp"

using namespace geode::prelude;

STATIC_BOOL_SETTING(trailTextureWrapFix, trail-texture-wrap-fix);

class $modify(CCMotionStreak) {
    $override void update(float dt) {
        CCMotionStreak::update(dt);
        // the game only wraps repeating trails after 1024 texture repeats, too far for mobile GPUs to sample;
        // dropping whole repeats looks the same
        if (s_trailTextureWrapFix && m_bRepeatMode && m_fRepeatSpeed > 0.f) {
            float period = 1.f / m_fRepeatSpeed;
            if (m_fRepeatTime >= period) m_fRepeatTime = std::fmod(m_fRepeatTime, period);
        }
    }
};
