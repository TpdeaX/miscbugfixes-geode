#include <Geode/Geode.hpp>
#include <Geode/modify/GameManager.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/SecretLayer2.hpp>
#include "_Utils.hpp"

using namespace geode::prelude;

STATIC_BOOL_SETTING(vaultMusicFix, vault-music-fix);

static bool s_quitting = false;
static bool s_backInVault = false;

class $modify(PlayLayer) {
    $override void onQuit() {
        s_quitting = s_vaultMusicFix;
        PlayLayer::onQuit();
        s_quitting = s_backInVault = false;
    }
};

class $modify(SecretLayer2) {
    $override bool init() {
        if (s_quitting) s_backInVault = true;
        return SecretLayer2::init();
    }
};

class $modify(GameManager) {
    // menu music mods hook this too, so skip it before they run
    static void onModify(auto& self) {
        (void) self.setHookPriorityPre("GameManager::fadeInMenuMusic", Priority::VeryEarly);
    }

    // onQuit returns to the vault, which starts its own music, and then starts the menu music over it
    $override void fadeInMenuMusic() {
        if (s_backInVault) return;
        GameManager::fadeInMenuMusic();
    }
};
