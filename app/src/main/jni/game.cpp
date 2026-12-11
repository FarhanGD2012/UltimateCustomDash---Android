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
    CCRect rects[4];
    CCLabelTTF* mk(const char* t, float x, float y, float s) {
        CCLabelTTF* l = CCLabelTTF::create(t, "sans-serif", s);
        l->setPosition(ccp(x, y)); addChild(l, 20); return l;
    }
    void box(int i, float x, float y, float w, float h, const char* t) {
        CCLayerColor* b = CCLayerColor::create(ccc4(30, 30, 40, 200), w, h);
        b->setPosition(ccp(x, y)); addChild(b, 19);
        mk(t, x + w / 2, y + h / 2, 14); rects[i] = CCRectMake(x, y, w, h);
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
        clock = mk("12 AM", win.width - 70, win.height - 22, 20);
        timer = mk("0:00.0", win.width - 70, win.height - 44, 12);
        powerLabel = CCLabelBMFont::create("100%", UCD "clickteamBig.fnt"); powerLabel->setScale(0.8f);
        powerLabel->setAnchorPoint(ccp(0, 0.5f)); powerLabel->setPosition(ccp(8, 58)); addChild(powerLabel, 20);
        mk("usage", 24, 34, 10); mk("noise", 24, 14, 10);
        usageBar = CCLayerColor::create(ccc4(255, 120, 0, 255), 10, 6); usageBar->setPosition(ccp(8, 28)); addChild(usageBar, 20);
        noiseBar = CCLayerColor::create(ccc4(240, 240, 200, 255), 10, 6); noiseBar->setPosition(ccp(8, 8)); addChild(noiseBar, 20);
        box(0, 8, 190, 40, 40, "L"); box(1, 52, 190, 40, 40, "R"); box(2, 8, 146, 84, 38, "FAN");
        box(3, win.width - 130, win.height - 52, 56, 40, "QUIT");
        info = mk("", win.width / 2, win.height / 2, 24); info->setZOrder(30);
        SimpleAudioEngine::sharedEngine()->playBackgroundMusic(UCD "ambiance2.mp3", true);
        fanId = SimpleAudioEngine::sharedEngine()->playEffect(UCD "fan.mp3", true);
        setTouchEnabled(true); scheduleUpdate(); return true;
    }
    void registerWithTouchDispatcher() override { CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, 0, true); }
    void toggleDoor(int s) { if (powerOut) return; closed[s] = !closed[s]; SimpleAudioEngine::sharedEngine()->playEffect(UCD "doorFX.mp3"); }
    bool ccTouchBegan(CCTouch* t, CCEvent*) override {
        CCPoint p = t->getLocation(); CCSize win = CCDirector::sharedDirector()->getWinSize();
        if (over) return true;
        if (rects[0].containsPoint(p)) toggleDoor(0);
        else if (rects[1].containsPoint(p)) toggleDoor(1);
        else if (rects[2].containsPoint(p) && !powerOut) {
            fan = !fan; SimpleAudioEngine::sharedEngine()->playEffect(UCD "click2.mp3");
            if (fan) fanId = SimpleAudioEngine::sharedEngine()->playEffect(UCD "fan.mp3", true); else SimpleAudioEngine::sharedEngine()->stopEffect(fanId);
        } else if (rects[3].containsPoint(p)) quitHold = 0.001f;
        else panDir = p.x < win.width * 0.25f ? 1 : p.x > win.width * 0.75f ? -1 : 0;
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
        clock->setString(CCString::createWithFormat("%d AM", min == 0 ? 12 : min)->getCString());
        timer->setString(CCString::createWithFormat("%d:%04.1f", min, night - min * 60)->getCString());
        if (night >= 360) { over = true; endTime = 4; info->setString("6 AM  -  You survived!"); SimpleAudioEngine::sharedEngine()->stopAllEffects(); SimpleAudioEngine::sharedEngine()->playEffect(UCD "winnight.mp3"); return; }
        int usage = (fan ? 1 : 0) + closed[0] + closed[1], noise = fan ? 1 : 0;
        if (opt("unlimitedPower")) power = 100;
        if (power > 0) power -= dt * (usage + 1) / 7.5f;   // rumus asli
        else if (!powerOut) {
            powerOut = true; closed[0] = closed[1] = fan = false; outTime = 10;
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
