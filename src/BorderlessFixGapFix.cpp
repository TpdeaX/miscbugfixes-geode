#include <Geode/Geode.hpp>

#ifdef GEODE_IS_WINDOWS

#include <Geode/modify/CCEGLView.hpp>
#include <Geode/modify/GraphicsReloadLayer.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include "_Utils.hpp"

using namespace geode::prelude;

STATIC_BOOL_SETTING(borderlessFixGapFix, borderless-fix-gap-fix);

// Borderless Fix asks for a window one pixel bigger than the monitor, but GD's own resize shrinks it
// to fit inside at the same aspect ratio, leaving a column on the right that clicks through
static void restoreBorderlessFixSize(bool fix) {
    auto view = CCEGLView::get();
    if (!s_borderlessFixGapFix || !fix || !view->getIsFullscreen() || !view->getIsBorderless()) return;

    HWND window = WindowFromDC(wglGetCurrentDC());
    MONITORINFO monitor{};
    monitor.cbSize = sizeof(monitor);
    RECT client;
    if (!window || IsIconic(window) || !GetClientRect(window, &client)
        || !GetMonitorInfoW(MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST), &monitor)) return;

    auto const& screen = monitor.rcMonitor;
    int width = screen.right - screen.left + 1;
    int height = screen.bottom - screen.top + 1;
    if (client.right == width && client.bottom == height) return;

    SetWindowPos(window, nullptr, screen.left, screen.top, width, height, SWP_NOZORDER | SWP_NOACTIVATE);
    GetClientRect(window, &client);

    // what CCEGLView::updateWindow does, minus the resize call that would shrink the window again
    view->CCEGLViewProtocol::setFrameSize(client.right, client.bottom);
    auto director = CCDirector::get();
    director->updateScreenScale(CCSize(client.right, client.bottom));
    director->setViewport();
    director->setProjection(kCCDirectorProjection2D);
}

class $modify(CCEGLView) {
    $override void toggleFullScreen(bool fullscreen, bool borderless, bool fix) {
        CCEGLView::toggleFullScreen(fullscreen, borderless, fix);
        restoreBorderlessFixSize(fix);
    }
};

class $modify(GraphicsReloadLayer) {
    $override void performReload() {
        GraphicsReloadLayer::performReload();
        restoreBorderlessFixSize(GameManager::get()->getGameVariable("0175"));
    }
};

class $modify(MenuLayer) {
    // the window already exists at launch, so check it before the menu is laid out
    $override bool init() {
        restoreBorderlessFixSize(GameManager::get()->getGameVariable("0175"));
        return MenuLayer::init();
    }
};

#endif
