#include <Geode/Geode.hpp>
#include <Geode/modify/FMODAudioEngine.hpp>
#include <algorithm>
#include "_Utils.hpp"

using namespace geode::prelude;

STATIC_BOOL_SETTING(negativeMusicOffsetFix, negative-music-offset-fix);

class $modify(FMODAudioEngine) {
    static void onModify(auto& self) {
        // run after other mods have shifted the time, so only the final value gets clamped
        (void) self.setHookPriorityPre("FMODAudioEngine::setMusicTimeMS", Priority::Last);
    }

    $override void setMusicTimeMS(unsigned int time, bool dontWait, int musicID) {
        if (s_negativeMusicOffsetFix) {
            // the game seeks to time + m_musicOffset (+40 for non-ogg) as unsigned, so FMOD rejects negatives
            int padding = m_fmodMusic[musicID].m_ogg ? 0 : 40;
            if (static_cast<int>(time) + m_musicOffset + padding < 0)
                time = std::max(0, -m_musicOffset);
        }
        FMODAudioEngine::setMusicTimeMS(time, dontWait, musicID);
    }
};
