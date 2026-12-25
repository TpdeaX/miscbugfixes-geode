#include <Geode/Geode.hpp>
#include <Geode/modify/EditLevelLayer.hpp>
#include <Geode/modify/LevelSelectLayer.hpp>
#include "_Utils.hpp"

using namespace geode::prelude;

STATIC_BOOL_SETTING(quickBackSoftlockFix, quick-back-softlock-fix);

// Play starts the level after a delay. Leaving in that time starts another transition, so the game
// rejects the one into the level after already having hidden the cursor and stopped the music.

// only true while the delayed actions are still queued, so Back can never stay blocked.
// The page is looked up in the current scene each time: keeping a pointer to it across scenes
// crashed, since reassigning a WeakRef does not retain the new object
static bool levelIsStarting(CCNode* node) {
    auto children = node->getChildren();
    if (!s_quickBackSoftlockFix || !children) return false;
    for (auto child : CCArrayExt<CCNode*>(children)) {
        auto page = typeinfo_cast<LevelPage*>(child);
        if (page ? page->m_isBusy && page->numberOfRunningActions() > 0 : levelIsStarting(child))
            return true;
    }
    return false;
}

class $modify(LevelSelectLayer) {
    $override void keyBackClicked() {
        if (levelIsStarting(this)) return;
        LevelSelectLayer::keyBackClicked();
    }

#ifndef GEODE_IS_IOS
    $override void onBack(CCObject* sender) {
        if (levelIsStarting(this)) return;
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
