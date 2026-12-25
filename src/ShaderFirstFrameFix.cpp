#include <Geode/Geode.hpp>

#ifdef GEODE_IS_WINDOWS

#include <Geode/binding/ShaderLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include "_Utils.hpp"

using namespace geode::prelude;

STATIC_BOOL_SETTING(shaderFirstFrameFix, shader-first-frame-fix);

// The first frame a level draws through its shader layer comes out black: every level load makes a new
// program and render texture, and nothing draws with them until the first shader trigger.
// Drawing once while loading gets that first use out of the way; the next frame clears what it drew
class $modify(PlayLayer) {
    $override void setupHasCompleted() {
        PlayLayer::setupHasCompleted();
        if (s_shaderFirstFrameFix && m_shaderLayer) m_shaderLayer->visit();
    }
};

#endif
