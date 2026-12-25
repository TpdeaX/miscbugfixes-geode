#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include "_Utils.hpp"

using namespace geode::prelude;

STATIC_BOOL_SETTING(enterEffectCrashFix, enter-effect-crash-fix);

class $modify(GJBaseGameLayer) {
    // to replace an effect with the same Effect ID the game erases begin() + 1 instead of that effect,
    // which crashes when it's the only one, so remove it with the game's own (correct) stop function first
    void removeReplacedEffect(EnterEffectObject* object, bool enter) {
        int channel = object->m_enterChannel;
        if (channel < 0 || channel > 100) return;

        auto& effects = enter ? m_gameState.m_enterEffectInstanceVectors : m_gameState.m_exitEffectInstanceVectors;
        auto found = effects.find(channel);
        if (found == effects.end()) return;

        for (auto& instance : found->second) {
            auto other = instance.m_gameObject;
            if (other->m_effectID != object->m_effectID) continue;
            // same trigger and targets only reloads the values, which works fine
            if (other->m_uniqueID == object->m_uniqueID && instance.m_targetID == object->m_targetGroupID && instance.m_centerID == object->m_centerGroupID) return;

            auto& channelTypes = enter ? m_gameState.m_enterChannelMap : m_gameState.m_exitChannelMap;
            int type = channelTypes[channel];
            this->stopCustomEnterEffect(object, enter);
            channelTypes[channel] = type; // stopping the last effect also turns the channel off
            return;
        }
    }

    $override void addCustomEnterEffect(EnterEffectObject* object, bool enter) {
        if (s_enterEffectCrashFix && object->m_effectID > 0) this->removeReplacedEffect(object, enter);
        GJBaseGameLayer::addCustomEnterEffect(object, enter);
    }
};
