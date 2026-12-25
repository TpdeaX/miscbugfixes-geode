#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include "_Utils.hpp"

using namespace geode::prelude;

STATIC_BOOL_SETTING(lateRetryPopupFix, late-retry-popup-fix);

class $modify(PlayLayer) {
    $override void showRetryLayer() {
        // queued on death and not cancelled by a reset, so it can fire mid attempt or twice
        if (s_lateRetryPopupFix && (!m_player1->m_isDead || this->getChildByType<RetryLevelLayer>(0))) return;
        PlayLayer::showRetryLayer();
    }

    // the restart keybind resets the level under an open popup, which nothing else closes
    $override void resetLevel() {
        PlayLayer::resetLevel();
        if (!s_lateRetryPopupFix) return;

        auto popup = this->getChildByType<RetryLevelLayer>(0);
        if (!popup) return;

        // the Replay button removes itself after resetting, so the popup has to outlive this call
        popup->retain();
        popup->autorelease();
        popup->removeFromParentAndCleanup(true);
#ifdef GEODE_IS_DESKTOP
        if (!GameManager::get()->getGameVariable("0024")) CCEGLView::get()->showCursor(false);
#endif
    }
};
