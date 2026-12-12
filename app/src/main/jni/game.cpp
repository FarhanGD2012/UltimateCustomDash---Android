// Gameplay tahap A: kantor + pintu + kipas + daya + jam. Rumus diambil dari CNGameLayer.cpp asli.
#include <AnimatronicCellContainer.h>
#include "customNightLayer.h"
#define UCD "abb2k.ultimatecustomdash/"
using CocosDenshion::SimpleAudioEngine;
static bool opt(const char* k) { return CCUserDefault::sharedUserDefault()->getBoolForKey(k, false); }

class GameLayer : public CCLayer {
public:
    CCNode* world; CCSprite *office, *down, *doors[2][11];
    CCLabelTTF *clock, *timer, *info; CCLabelBMFont* powerLabel;
    CCLayerColor *usageBar, *noiseBar;
    float night = 0, power = 100, door[2] = {0, 0}, pan = 0, quitHold = 0, outTime = 0, endTime = 0;
    bool closed[2] = {false, false}, fan = true, over = false, powerOut = false;
    int panDir = 0, fanId = 0;
    bool quitting = false;
    CCRect rects[10];
    CCLayerColor* lamp[6];
    int dev = 5;   // 0 generator, 1 silent vent, 2 heater, 3 AC, 4 music box, 5 OFF
    CCLabelTTF* mk(const char* t, float x, float y, float s) {
        CCLabelTTF* l = CCLabelTTF::create(t, "sans-serif", s);
        l->setPosition(ccp(x, y)); addChild(l, 20); return l;
    }
    void rect(float x, float y, float w, float h, ccColor4B fill, ccColor4B edge, const char* t, float s, int i = -1) {
        CCLayerColor* e = CCLayerColor::create(edge, w, h); e->setPosition(ccp(x, y)); addChild(e, 18);
        CCLayerColor* b = CCLayerColor::create(fill, w - 2, h - 2); b->setPosition(ccp(x + 1, y + 1)); addChild(b, 19);
        if (*t) mk(t, x + w / 2, y + h / 2, s);
        if (i >= 0) rects[i] = CCRectMake(x, y, w, h);
    }
    bool init() override {
        if (!CCLayer::init()) return false;
        CCSize win = CCDirector::sharedDirector()->getWinSize();
        world = CCNode::create(); world->setPosition(ccp(win.width / 2, win.height / 2)); addChild(world);
        office = CCSprite::create("office.png"); office->setScale(1.2f); world->addChild(office);
        down = CCSprite::create(UCD "Main Office Down.png"); down->setScale(1.2f); down->setVisible(false); world->addChild(down);
        for (int s = 0; s < 2; s++) for (int f = 0; f < 11; f++) {
            doors[s][f] = CCSprite::create(CCString::createWithFormat(UCD "door%s%d.png", s ? "Right" : "Left", f + 1)->getCString());
            doors[s][f]->setScale(1.2f);
            doors[s][f]->setPosition(ccp(s ? 274 : -274, -3));
            doors[s][f]->setVisible(false); world->addChild(doors[s][f]);
        }
        float cs[3] = {1.f, 1.3f, 1.6f}, k = cs[CCUserDefault::sharedUserDefault()->getIntegerForKey("ctrlSize", 1)];
        float W = win.width, H = win.height, bw = 36 * k, bh = 30 * k;
        ccColor4B olive = ccc4(110, 100, 25, 255), white = ccc4(235, 235, 235, 255), dark = ccc4(10, 10, 14, 230), teal = ccc4(70, 150, 140, 255);
        rect(8, 196, bw, bh, olive, white, "L", 14, 0);  rect(8 + bw + 2, 196, bw, bh, olive, white, "R", 14, 1);
        rect(8 + bw / 2, 196 - bh - 4, bw + 2 + bw / 2 - 0, bh, olive, white, "FAN", 13, 2);
        rect(8, 196 - 2 * bh - 8, bw, bh, dark, white, "F", 13);  rect(8 + bw + 2, 196 - 2 * bh - 8, bw, bh, dark, white, "S", 13);
        mk("F  99", 36, H - 22, 15)->setOpacity(150);
        powerLabel = CCLabelBMFont::create("100%", UCD "clickteamBig.fnt"); powerLabel->setScale(0.7f);
        powerLabel->setAnchorPoint(ccp(0, 0.5f)); powerLabel->setPosition(ccp(8, 54)); addChild(powerLabel, 20);
        mk("usage", 20, 36, 9); mk("noise", 20, 14, 9);
        usageBar = CCLayerColor::create(ccc4(255, 120, 0, 255), 10, 6); usageBar->setPosition(ccp(8, 30)); addChild(usageBar, 20);
        noiseBar = CCLayerColor::create(ccc4(240, 240, 200, 255), 10, 6); noiseBar->setPosition(ccp(8, 8)); addChild(noiseBar, 20);
        rect(W - 108, H - 44, 50, 38, dark, white, "\u25C0", 22, 3);
        clock = mk("12 am", W - 30, H - 16, 16); timer = mk("0:00.0", W - 30, H - 34, 10);
        const char* names[] = {"Power\nGenerator", "Silent\nVentilation", "Heater", "Power A/C", "Global\nMusic Box", "OFF"};
        for (int i = 0; i < 6; i++) { rect(W - 108, H - 50 - 31 * (i + 1), 104, 29, dark, teal, names[i], 9, 4 + i);
            lamp[i] = CCLayerColor::create(ccc4(90, 220, 200, 255), 8, 8); lamp[i]->setPosition(ccp(W - 103, H - 50 - 31 * (i + 1) + 10)); lamp[i]->setVisible(i == 5); addChild(lamp[i], 21); }
        rect(110, 4, 130, 26, dark, ccc4(150, 100, 100, 255), "", 1);  rect(W - 240, 4, 130, 26, dark, ccc4(150, 100, 100, 255), "", 1);
        rect(W / 2 - 32, 4, 64, 26, ccc4(120, 105, 20, 255), white, "", 1);
        mk("60\u00B0", W - 24, 18, 14)->setOpacity(120);
        info = mk("", win.width / 2, win.height / 2, 24); info->setZOrder(30);
        SimpleAudioEngine::sharedEngine()->playBackgroundMusic(UCD "ambiance2.mp3", true);
        fanId = SimpleAudioEngine::sharedEngine()->playEffect(UCD "fan.mp3", true);
        setTouchEnabled(true); scheduleUpdate(); return true;
    }
    void registerWithTouchDispatcher() override { CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, 0, true); }
    void toggleDoor(int s) { if (powerOut) return; closed[s] = !closed[s]; SimpleAudioEngine::sharedEngine()->playEffect(UCD "doorFX.mp3"); }
    void setDevice(int d) {   // aturan dari setSpacialMode di mod
        if (powerOut) return;
        dev = (d == dev) ? 5 : d;
        for (int i = 0; i < 6; i++) lamp[i]->setVisible(i == dev);
        SimpleAudioEngine::sharedEngine()->playEffect(UCD "blip.mp3");
    }
    bool ccTouchBegan(CCTouch* t, CCEvent*) override {
        CCPoint p = t->getLocation(); CCSize win = CCDirector::sharedDirector()->getWinSize();
        if (over) return true;
        if (rects[0].containsPoint(p)) toggleDoor(0);
        else if (rects[1].containsPoint(p)) toggleDoor(1);
        else if (rects[2].containsPoint(p) && !powerOut) {
            fan = !fan; SimpleAudioEngine::sharedEngine()->playEffect(UCD "click2.mp3");
            if (fan) fanId = SimpleAudioEngine::sharedEngine()->playEffect(UCD "fan.mp3", true); else SimpleAudioEngine::sharedEngine()->stopEffect(fanId);
        } else if (rects[3].containsPoint(p)) quitHold = 0.001f;
        else {
            for (int i = 0; i < 6; i++) if (rects[4 + i].containsPoint(p)) { setDevice(i); return true; }
            panDir = p.x < win.width * 0.25f ? 1 : p.x > win.width * 0.75f ? -1 : 0;
        }
        return true;
    }
    void ccTouchEnded(CCTouch*, CCEvent*) override { panDir = 0; quitHold = 0; }
    void ccTouchCancelled(CCTouch*, CCEvent*) override { panDir = 0; quitHold = 0; }
    void leave() {
        if (quitting) return; quitting = true;
        SimpleAudioEngine::sharedEngine()->stopBackgroundMusic(); SimpleAudioEngine::sharedEngine()->stopAllEffects();
        CCScene* s = CCScene::create(); s->addChild(customNightLayer::create());
        CCDirector::sharedDirector()->replaceScene(s);
    }
    void update(float dt) override {
        CCSize win = CCDirector::sharedDirector()->getWinSize();
        if (quitHold > 0 && (quitHold += dt) > 1.f) leave();
        if (over) { if ((endTime -= dt) <= 0) leave(); return; }
        float lim = MAX(0.f, (750 - win.width) / 2);
        pan = MAX(-lim, MIN(lim, pan + panDir * 120 * dt)); world->setPositionX(win.width / 2 + pan);
        night += opt("fastNights") ? dt * 2 : dt;
        int min = (int)night / 60;
        clock->setString(CCString::createWithFormat("%d am", min == 0 ? 12 : min)->getCString());
        timer->setString(CCString::createWithFormat("%d:%04.1f", min, night - min * 60)->getCString());
        if (night >= 360) { over = true; endTime = 4; info->setString("6 AM  -  You survived!"); SimpleAudioEngine::sharedEngine()->stopAllEffects(); SimpleAudioEngine::sharedEngine()->playEffect(UCD "winnight.mp3"); return; }
        int usage = (fan ? 1 : 0) + closed[0] + closed[1] + (dev >= 1 && dev <= 4 ? 1 : 0);
        int noise = (fan ? 1 : 0) + (dev == 0 ? 2 : dev == 2 || dev == 3 ? 1 : 0);
        if (opt("unlimitedPower")) power = 100;
        if (dev == 0 && !powerOut && power > 0) power = MIN(100.f, power + dt * 0.75f / 7.5f);
        if (power > 0) power -= dt * (usage + 1) / 7.5f;   // rumus asli
        else if (!powerOut) {
            powerOut = true; closed[0] = closed[1] = fan = false; outTime = 10;
            dev = 5; for (int i = 0; i < 6; i++) lamp[i]->setVisible(i == 5);
            SimpleAudioEngine::sharedEngine()->stopAllEffects(); SimpleAudioEngine::sharedEngine()->playEffect(UCD "powerdown.mp3");
            office->setVisible(false); down->setVisible(true);
        }
        if (powerOut && (outTime -= dt) <= 0) { over = true; endTime = 4; info->setString("Out of power (placeholder ending)"); }
        powerLabel->setString(CCString::createWithFormat("%d%%", (int)MAX(0.f, ceilf(power)))->getCString());
        usageBar->setContentSize(CCSizeMake(15 * usage, 6)); noiseBar->setContentSize(CCSizeMake(15 * noise, 6));
        for (int s = 0; s < 2; s++) {
            door[s] = MAX(0.f, MIN(1.f, door[s] + (closed[s] ? 1 : -1) * dt / 0.33f));
            int f = (int)(door[s] * 10.f + 0.5f);
            for (int i = 0; i < 11; i++) doors[s][i]->setVisible(i == f && f > 0);
        }
    }
    CREATE_FUNC(GameLayer);
};
void startNight(customNightLayer*) {
    CCScene* s = CCScene::create(); s->addChild(GameLayer::create());
    CCDirector::sharedDirector()->replaceScene(s);
}
