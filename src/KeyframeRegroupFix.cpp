#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include "_Utils.hpp"

using namespace geode::prelude;

STATIC_BOOL_SETTING(keyframeRegroupFix, keyframe-regroup-fix);

static bool s_regrouping = false;
static std::unordered_set<GameObject*> s_keyframes;
static std::unordered_set<int> s_newAnimGroups;

// build helper and regroup forget keyframe animations: the Animate Keyframe trigger keeps its old
// animation group, and copied keyframes stay part of the original animation
class $modify(EditorUI) {
    $override void replaceGroupID(GameObject* object, int oldID, int newID) {
        EditorUI::replaceGroupID(object, oldID, newID);
        if (!s_regrouping) return;

        if (object->m_objectID == 3032) {
            s_keyframes.insert(object);
        }
        else if (auto trigger = typeinfo_cast<KeyframeAnimTriggerObject*>(object)) {
            if (trigger->m_animationID == oldID) {
                trigger->m_animationID = newID;
                s_newAnimGroups.insert(newID);
            }
        }
    }

    $override void dynamicGroupUpdate(bool reGroup) {
        s_keyframes.clear();
        s_newAnimGroups.clear();
        s_regrouping = s_keyframeRegroupFix;
        EditorUI::dynamicGroupUpdate(reGroup);
        s_regrouping = false;
        if (!s_newAnimGroups.empty()) splitCopiedAnimations();
    }

    // only keyframes whose trigger was regrouped with them are moved out, into a new animation
    void splitCopiedAnimations() {
        std::map<int, std::vector<KeyframeGameObject*>> copies;
        for (auto object : s_keyframes) {
            for (int group : s_newAnimGroups) {
                if (!object->belongsToGroup(group)) continue;
                auto keyframe = static_cast<KeyframeGameObject*>(object);
                copies[keyframe->m_keyframeGroup].push_back(keyframe);
                break;
            }
        }

        auto layer = m_editorLayer;
        for (auto& [oldGroup, keyframes] : copies) {
            auto original = static_cast<CCArray*>(layer->m_keyframeGroups->objectForKey(oldGroup));
            // the whole animation was regrouped, there is nothing to separate it from
            if (!original || original->count() <= keyframes.size()) continue;

            std::ranges::sort(keyframes, {}, &KeyframeGameObject::m_keyframeIndex);
            int newGroup = layer->m_keyframeGroup++;
            auto moved = CCArray::create();
            moved->setTag(newGroup);
            layer->m_keyframeGroups->setObject(moved, newGroup);
            for (auto keyframe : keyframes) {
                moved->addObject(keyframe);
                original->removeObject(keyframe);
                keyframe->m_keyframeGroup = newGroup;
            }
            layer->updateKeyframeOrder(oldGroup);
            layer->updateKeyframeOrder(newGroup);
        }
    }
};
