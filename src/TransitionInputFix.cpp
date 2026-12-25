#include <Geode/Geode.hpp>
#include <Geode/modify/CCKeypadDispatcher.hpp>
#include <Geode/modify/CCTouchDispatcher.hpp>
#ifndef GEODE_IS_IOS
#include <Geode/modify/CCKeyboardDispatcher.hpp>
#endif
#include "_Utils.hpp"

using namespace geode::prelude;

STATIC_BOOL_SETTING(transitionInputFix, transition-input-fix);

// no state to restore: input works again as soon as no transition scene is running or queued
static bool changingScenes() {
    if (!s_transitionInputFix) return false;
    auto director = CCDirector::get();
    return typeinfo_cast<CCTransitionScene*>(director->getRunningScene())
        || typeinfo_cast<CCTransitionScene*>(director->getNextScene());
}

// the game already ignores touches while a transition runs, but not in the frame before it starts,
// which is where clicks made while a level loads end up
class $modify(CCTouchDispatcher) {
    $override void touchesBegan(CCSet* touches, CCEvent* event) {
        if (changingScenes()) return;
        CCTouchDispatcher::touchesBegan(touches, event);
    }
};

class $modify(CCKeypadDispatcher) {
    $override bool dispatchKeypadMSG(ccKeypadMSGType type) {
        if (changingScenes()) return true;
        return CCKeypadDispatcher::dispatchKeypadMSG(type);
    }
};

#ifndef GEODE_IS_IOS
class $modify(CCKeyboardDispatcher) {
    $override bool dispatchKeyboardMSG(enumKeyCodes key, bool down, bool repeat, double time) {
        // releases always go through so nothing stays held
        if (down && changingScenes()) {
            if (key == KEY_Escape) return true;
            // in levels these are jump, which has to keep buffering through the fade
            // 0x3f1 is the controller button the Play screens treat like Space
            bool confirm = key == KEY_Enter || key == KEY_Space || static_cast<int>(key) == 0x3f1;
            if (confirm && !GJBaseGameLayer::get()) return true;
        }
        return CCKeyboardDispatcher::dispatchKeyboardMSG(key, down, repeat, time);
    }
};
#endif
