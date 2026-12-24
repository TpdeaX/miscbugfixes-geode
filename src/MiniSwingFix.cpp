#include <Geode/modify/PlayerObject.hpp>
#include "_Utils.hpp"

using namespace geode::prelude;

STATIC_BOOL_SETTING(fixMiniSwing, fix-mini-swing);

class $modify(MyPlayerObject, PlayerObject) {
	void togglePlayerScale(bool p0, bool p1) {
		PlayerObject::togglePlayerScale(p0, p1);
		if (!m_isSwing || !m_defaultMiniIcon || !m_gameLayer || !s_fixMiniSwing || (this != m_gameLayer->m_player1 && this != m_gameLayer->m_player2)) return;
		PlayerObject::updatePlayerSwingFrame(GameManager::get()->getPlayerSwing());
	}

	void toggleSwingMode(bool enable, bool noEffects) {
		bool wasSwing = m_isSwing;
		PlayerObject::toggleSwingMode(enable, noEffects);
		// leaving swing restores the saved cube frame without checking Default Mini Icon
		if (!s_fixMiniSwing || enable || !wasSwing || !m_defaultMiniIcon || m_vehicleSize == 1.f) return;
		if (!m_isBall && !m_isDart && !m_isRobot && !m_isSpider)
			PlayerObject::updatePlayerFrame(0);
	}
};