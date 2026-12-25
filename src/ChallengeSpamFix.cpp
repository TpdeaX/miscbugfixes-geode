#include <Geode/Geode.hpp>
#include <Geode/modify/SecretLayer2.hpp>
#include "_Utils.hpp"

using namespace geode::prelude;

STATIC_BOOL_SETTING(challengeSpamFix, challenge-spam-fix);

class $modify(SecretLayer2) {
    // extra clicks build another PlayLayer whose transition the game rejects, leaving it orphaned
    // as the current one, which crashes on pause
    $override void onSecretLevel(CCObject* sender) {
        if (s_challengeSpamFix && CCDirector::get()->getIsTransitioning()) return;
        SecretLayer2::onSecretLevel(sender);
    }
};
