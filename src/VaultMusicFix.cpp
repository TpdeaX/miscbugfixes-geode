#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include "_Utils.hpp"

using namespace geode::prelude;

STATIC_BOOL_SETTING(vaultMusicFix, vault-music-fix);

class $modify(PlayLayer) {
    $override void onQuit() {
        // The Challenge is the only level played from the Secret Vault
        bool fromVault = m_level->m_levelID.value() == 3001;
        PlayLayer::onQuit();
        // returnToLastScene keeps the vault music, but onQuit starts the menu music anyway
        if (s_vaultMusicFix && fromVault) GameManager::get()->fadeInMusic("secretLoop02.mp3");
    }
};
