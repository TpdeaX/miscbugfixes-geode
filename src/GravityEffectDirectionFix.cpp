#include <Geode/modify/PlayLayer.hpp>
#include "_Utils.hpp"

using namespace geode::prelude;

STATIC_BOOL_SETTING(gravityEffectDirectionFix, gravity-effect-direction-fix);

class $modify(PlayLayer) {
    // the gravity streaks are drawn in screen space, so vanilla ignores the camera rotation,
    // and during sideways gameplay it also moves them against gravity
    $override void playGravityEffect(bool flip) {
        int index = m_gravityEffectIndex;
        int active = m_activeGravityEffects;
        PlayLayer::playGravityEffect(flip);
        if (!s_gravityEffectDirectionFix || m_activeGravityEffects == active) return;

        bool sideways = m_player1->m_isSideways;
        float angle = m_gameState.m_cameraAngle;
        if (!sideways && angle == 0.f) return;

        // where the player now falls towards in the level: sideways gameplay swaps x and y
        float sign = flip ? 1.f : -1.f;
        CCPoint fall = sideways ? CCPoint{sign, 0.f} : CCPoint{0.f, sign};
        // mirror portals mirror the level horizontally, then the camera rotates it clockwise
        if (m_gameState.m_isFlipped) fall.x = -fall.x;
        float rad = CC_DEGREES_TO_RADIANS(angle);
        CCPoint dir{
            fall.x * std::cos(rad) + fall.y * std::sin(rad),
            fall.y * std::cos(rad) - fall.x * std::sin(rad)
        };

        auto win = CCDirector::get()->getWinSize();
        CCPoint center{win.width / 2, win.height / 2};
        auto reach = dir * (std::abs(dir.x) * center.x + std::abs(dir.y) * center.y + 95.f);

        auto sprite = static_cast<CCSprite*>(m_gravityEffects->objectAtIndex(index));
        sprite->stopAllActions();
        sprite->setRotation(CC_RADIANS_TO_DEGREES(std::atan2(dir.x, dir.y)));
        sprite->setPosition(center - reach);
        sprite->runAction(CCSequence::create(
            CCMoveTo::create(.4f, center + reach),
            CCCallFunc::create(sprite, callfunc_selector(CCNode::removeMeAndCleanup)),
            nullptr
        ));
    }
};
