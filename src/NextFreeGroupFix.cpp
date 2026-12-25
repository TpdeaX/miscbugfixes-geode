#include <Geode/Geode.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
#include "_Utils.hpp"

using namespace geode::prelude;

STATIC_BOOL_SETTING(nextFreeGroupFix, next-free-group-fix);

class $modify(LevelEditorLayer) {
    $override int getNextFreeGroupID(std::unordered_set<int> const& exclude) {
        if (!s_nextFreeGroupFix) return LevelEditorLayer::getNextFreeGroupID(exclude);

        auto used = exclude;
        // group ids the game remaps on spawn but leaves out of this count
        for (auto object : CCArrayExt<GameObject*>(m_objects)) {
            if (auto trigger = typeinfo_cast<EffectGameObject*>(object)) {
                if (trigger->m_targetModCenterID > 0) used.insert(trigger->m_targetModCenterID);
                if (trigger->m_rotationTargetID > 0) used.insert(trigger->m_rotationTargetID);
            }
        }
        return LevelEditorLayer::getNextFreeGroupID(used);
    }
};
