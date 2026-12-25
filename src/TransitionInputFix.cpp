#include <Geode/Geode.hpp>
#include <Geode/modify/CCKeypadDispatcher.hpp>
#include <Geode/modify/CCTouchDispatcher.hpp>
#include <Geode/utils/Keyboard.hpp>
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

// the modify header of CCKeyboardDispatcher does not compile, so this uses Geode's input event
$on_mod(Loaded) {
    KeyboardInputEvent().listen([](KeyboardInputData& data) {
        // releases always go through so nothing stays held
        if (data.action == KeyboardInputData::Action::Release || !changingScenes()) return ListenerResult::Propagate;
        if (data.key == KEY_Escape) return ListenerResult::Stop;
        // in levels these are jump, which has to keep buffering through the fade
        // 0x3f1 is the controller button the Play screens treat like Space
        bool confirm = data.key == KEY_Enter || data.key == KEY_Space || static_cast<int>(data.key) == 0x3f1;
        return confirm && !GJBaseGameLayer::get() ? ListenerResult::Stop : ListenerResult::Propagate;
    }).leak();
}
