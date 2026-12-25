#include <Geode/Geode.hpp>
#include <Geode/modify/MusicDownloadManager.hpp>
#include <Geode/modify/CCHttpClient.hpp>
#include "_Utils.hpp"

using namespace geode::prelude;

STATIC_BOOL_SETTING(slowDownloadFix, slow-download-fix);

// set while the game is building a song or sfx request
static bool s_downloadingAudio = false;

class $modify(MusicDownloadManager) {
    $override void downloadSong(int songID) {
        bool previous = std::exchange(s_downloadingAudio, true);
        MusicDownloadManager::downloadSong(songID);
        s_downloadingAudio = previous;
    }

    $override void downloadCustomSong(int songID) {
        bool previous = std::exchange(s_downloadingAudio, true);
        MusicDownloadManager::downloadCustomSong(songID);
        s_downloadingAudio = previous;
    }

    $override void downloadSFX(int sfxID) {
        bool previous = std::exchange(s_downloadingAudio, true);
        MusicDownloadManager::downloadSFX(sfxID);
        s_downloadingAudio = previous;
    }
};

class $modify(cocos2d::extension::CCHttpClient) {
    void send(cocos2d::extension::CCHttpRequest* request) {
        // the read timeout limits the whole transfer (10s to 120s), which cuts off slow connections
        if (s_slowDownloadFix && s_downloadingAudio && request) request->_readTimeout = 600;
        CCHttpClient::send(request);
    }
};
