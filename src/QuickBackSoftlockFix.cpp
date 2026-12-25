#include <Geode/Geode.hpp>
#include <Geode/modify/EditLevelLayer.hpp>
#include <Geode/modify/LevelPage.hpp>
#include <Geode/modify/LevelSelectLayer.hpp>
#include "_Utils.hpp"

using namespace geode::prelude;

STATIC_BOOL_SETTING(quickBackSoftlockFix, quick-back-softlock-fix);

// Play starts the level after a delay. Leaving in that time starts another transition, so the game
// rejects the one into the level after already having hidden the cursor and stopped the music.

static WeakRef<LevelPage> s_playingPage;

// only true while the delayed actions are still queued, so Back can never stay blocked
static bool levelIsStarting() {
    auto page = s_playingPage.lock();
    return s_quickBackSoftlockFix && page && page->numberOfRunningActions() > 0;
}

class $modify(LevelPage) {
    $override void onPlay(CCObject* sender) {
        LevelPage::onPlay(sender);
        if (m_isBusy) s_playingPage = this;
    }
};

class $modify(LevelSelectLayer) {
    $override void keyBackClicked() {
        if (levelIsStarting()) return;
        LevelSelectLayer::keyBackClicked();
    }

#ifndef GEODE_IS_IOS
    $override void onBack(CCObject* sender) {
        if (levelIsStarting()) return;
        LevelSelectLayer::onBack(sender);
    }
#endif
};

class $modify(EditLevelLayer) {
    $override void onBack(CCObject* sender) {
        if (s_quickBackSoftlockFix && m_exiting && this->numberOfRunningActions() > 0) return;
        EditLevelLayer::onBack(sender);
    }
};
