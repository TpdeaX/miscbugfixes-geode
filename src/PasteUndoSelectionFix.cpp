#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include "_Utils.hpp"

using namespace geode::prelude;

STATIC_BOOL_SETTING(pasteUndoSelectionFix, paste-undo-selection-fix);

class $modify(EditorUI) {
    // a selection step marked like this gets undone together with the step recorded after it
    CCObject* saveSelection() {
        if (!s_pasteUndoSelectionFix || this->getSelectedObjects()->count() == 0) return nullptr;
        this->createUndoSelectObject(true);
        return m_editorLayer->m_undoObjects->lastObject();
    }

    // nothing was pasted (object limit, empty clipboard)
    void dropUnusedSelection(CCObject* saved) {
        if (saved && m_editorLayer->m_undoObjects->lastObject() == saved) m_editorLayer->m_undoObjects->removeLastObject();
    }

    $override void onDuplicate(CCObject* sender) {
        auto saved = this->saveSelection();
        EditorUI::onDuplicate(sender);
        this->dropUnusedSelection(saved);
    }

    $override void doPasteObjects(bool withColor) {
        auto saved = this->saveSelection();
        EditorUI::doPasteObjects(withColor);
        this->dropUnusedSelection(saved);
    }
};
