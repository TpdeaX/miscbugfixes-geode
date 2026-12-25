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
};
