#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include "_Utils.hpp"

using namespace geode::prelude;

STATIC_BOOL_SETTING(practiceExitMusicFix, practice-exit-music-fix);

class $modify(PlayLayer) {
    $override void togglePracticeMode(bool practiceMode) {
        bool leftBeforeStart = m_isPracticeMode && !practiceMode && !m_started;
        PlayLayer::togglePracticeMode(practiceMode);
        // entering practice cancels the pending startGame and nothing schedules it again
        if (s_practiceExitMusicFix && leftBeforeStart && !m_started) this->startGame();
    }
};
