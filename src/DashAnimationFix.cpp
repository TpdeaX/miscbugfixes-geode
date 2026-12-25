#include <Geode/Geode.hpp>
#include <Geode/modify/CCAnimatedSprite.hpp>
#include "_Utils.hpp"

using namespace geode::prelude;

STATIC_BOOL_SETTING(dashAnimationFix, dash-animation-fix);

// dashing puts robot and spider in fall_loop, but whatever was already scheduled still replaces it:
// a pending tween, jump_start chaining into jump_loop, or platformer run and idle
static bool replacesDashPose(CCAnimatedSprite* sprite, std::string_view animation) {
    if (!s_dashAnimationFix || animation == "fall_loop") return false;

    auto layer = GameManager::get()->m_gameLayer;
    if (!layer) return false;

    for (auto player : {layer->m_player1, layer->m_player2}) {
        if (player && player->m_isDashing && (sprite == player->m_robotSprite || sprite == player->m_spiderSprite))
            return true;
    }
    return false;
}

class $modify(CCAnimatedSprite) {
    $override void runAnimation(std::string animation) {
        if (!replacesDashPose(this, animation))
            CCAnimatedSprite::runAnimation(std::move(animation));
    }

    $override void tweenToAnimation(std::string animation, float duration) {
        if (!replacesDashPose(this, animation))
            CCAnimatedSprite::tweenToAnimation(std::move(animation), duration);
    }
};
