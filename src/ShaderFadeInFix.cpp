#include <Geode/Geode.hpp>
#include <Geode/binding/ShaderLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include "_Utils.hpp"

using namespace geode::prelude;

STATIC_BOOL_SETTING(shaderFadeInFix, shader-fade-in-fix);

// Smooth Level Enter fades in the sprite that shows the shader layer, but that sprite is only in the
// scene while an effect is active. The fade waits for the first one, and cocos does not draw a sprite
// at opacity 0, so the level goes black. Without such a mod the sprite is already fully opaque here
class $modify(PlayLayer) {
    $override void onEnterTransitionDidFinish() {
        PlayLayer::onEnterTransitionDidFinish();
        auto sprite = m_shaderLayer ? m_shaderLayer->m_sprite : nullptr;
        // an effect that is active from the start is in the scene and its fade plays normally
        if (s_shaderFadeInFix && sprite && !sprite->isRunning()) {
            sprite->stopAllActions();
            sprite->setOpacity(255);
        }
    }
};
