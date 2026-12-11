#include <AnimatronicCellContainer.h>
#include "customNightLayer.h"
#define UCD "abb2k.ultimatecustomdash/"

// posisi dan skala mengikuti MenuSideBar.cpp asli
struct Item { const char* file; float x, y, sx, sy; };
static const Item ITEMS[11] = {
    {"setall0Off", 0, 149, 1.15f, 1.15f}, {"addall1Off", 0, 127, 1.15f, 1.15f}, {"setall5Off", 0, 105, 1.15f, 1.15f},
    {"setall10Off", 0, 83, 1.15f, 1.15f}, {"setall20Off", 0, 61, 1.15f, 1.15f}, {"setallRandomOff", 0, 43, 1.15f, 1.15f},
    {"goMediumOff", 0, -130, 1.1f, 1.1f}, {"Office", 0, 27, 1, 1}, {"powerUps", 0, 15, 1, 1}, {"Challanges", 0, 3, 1, 1},
    {"settingButtOff", 21, -95, 0.6f, 0.6f}};

static CCSprite* animated(const char* base, int count, float delay) {
    CCSprite* s = CCSprite::create(CCString::createWithFormat(UCD "%s1.png", base)->getCString());
    CCArray* frames = CCArray::create();
    for (int i = 1; i <= count; i++)
        frames->addObject(CCSpriteFrame::create(CCString::createWithFormat(UCD "%s%d.png", base, i)->getCString(), s->getTextureRect()));
    s->runAction(CCRepeatForever::create(CCAnimate::create(CCAnimation::createWithSpriteFrames(frames, delay))));
    return s;
}
static CCSprite* still(CCNode* parent, const char* name, float x, float y) {
    CCSprite* s = CCSprite::create(CCString::createWithFormat(UCD "%s.png", name)->getCString());
    s->setPosition(ccp(x, y));
    parent->addChild(s);
    return s;
}

bool customNightLayer::init() {
    if (!CCLayer::init()) return false;
    CCSize win = CCDirector::sharedDirector()->getWinSize();
    float dx = MAX(0.f, (win.width - 568.f) / 2.f);

    CCNode* bg = CCNode::create();
    for (int i = 0; i < 300; i++) {
        int pick = rand() % 5;
        if (pick == 2) continue;
        bool blue = pick == 0 || pick == 3;
        CCSprite* tile = blue ? animated("bgtilesBlue", 9, 0.2f) : animated("bgtilesRed", 13, 0.15f);
        tile->setPosition(ccp(24.f * (i % 30) - 360 + 12, 26.75f * (i / 30) - 134 + 13));
        tile->setOpacity(130);
        bg->addChild(tile);
    }
    bg->setPosition(ccp(win.width / 2, win.height / 2));
    bg->setScale(1.21f);
    bg->setRotation(1);
    addChild(bg, -50);

    _MenuSideBar = new MenuSideBar();
    cells = AnimatronicCellContainer::create(std::vector<AnimatronicCell*>{
#include "cells.inc"
    }, 50, 10, 2);
    cells->setPosition(ccp(28 + dx, 285));
    cells->setScale(1.2f);
    cells->dad = this;
    addChild(cells);

    bar = CCNode::create();
    bar->setPosition(ccp(524 + dx, 157));
    addChild(bar, -5);
    for (int i = 0; i < 11; i++) {
        items[i] = still(bar, ITEMS[i].file, ITEMS[i].x, ITEMS[i].y);
        items[i]->setScaleX(ITEMS[i].sx);
        items[i]->setScaleY(ITEMS[i].sy);
    }
    still(bar, "pointVal", -4, -9);
    still(bar, "highS", -4, -42);
    still(bar, "btt", -2, -68)->setScale(1.1f);
    const char* texts[3] = {"0", "0", "0:00.0"};
    const char* fonts[3] = {UCD "clickteamBig.fnt", UCD "clickteamBig.fnt", UCD "clickteamMedium.fnt"};
    float pos[3][3] = {{42, -25, 0.85f}, {39, -54, 0.575f}, {32, -77, 0.5f}};
    for (int i = 0; i < 3; i++) {
        CCLabelBMFont* l = CCLabelBMFont::create(texts[i], fonts[i], 300, kCCTextAlignmentRight);
        l->setAnchorPoint(ccp(1.0f, 0.5f));
        l->setScale(pos[i][2]);
        l->setPosition(ccp(pos[i][0], pos[i][1]));
        bar->addChild(l);
        if (i == 0) points = l;
    }
    toast = CCLabelTTF::create("", "sans-serif", 18);
    toast->setPosition(ccp(win.width / 2, 160));
    addChild(toast, 90);
    setTouchEnabled(true);
    scheduleUpdate();
    return true;
}
void customNightLayer::registerWithTouchDispatcher() {
    CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, 0, true);
}
bool customNightLayer::ccTouchBegan(CCTouch* t, CCEvent*) {
    ucd::pointerPos() = t->getLocation();
    CCPoint p = bar->convertTouchToNodeSpace(t);
    for (int i = 0; i < 11; i++) {
        if (!items[i]->boundingBox().containsPoint(p)) continue;
        CocosDenshion::SimpleAudioEngine::sharedEngine()->playEffect(UCD "blip.mp3");
        if (i == 0) cells->SetAll(0);
        else if (i == 1) cells->AddAll(1);
        else if (i == 2) cells->SetAll(5);
        else if (i == 3) cells->SetAll(10);
        else if (i == 4) cells->SetAll(20);
        else if (i == 5) cells->SetAll(-1);
        else {
            toast->setString(i == 6 ? "Gameplay belum diport (tahap berikutnya)" : "Menu ini belum diport");
            toastTime = 2;
        }
        return true;
    }
    clicking = true;
    release = false;
    return true;
}
void customNightLayer::ccTouchMoved(CCTouch* t, CCEvent*) { ucd::pointerPos() = t->getLocation(); }
void customNightLayer::ccTouchEnded(CCTouch*, CCEvent*) { release = true; }
void customNightLayer::ccTouchCancelled(CCTouch*, CCEvent*) { release = true; }
void customNightLayer::update(float dt) {
    if (release) { clicking = false; release = false; }
    if (doubleClickTimer > 0) doubleClickTimer -= dt;
    if (toastTime > 0 && (toastTime -= dt) <= 0) toast->setString("");
    points->setString(CCString::createWithFormat("%d", _MenuSideBar->OverallPoints)->getCString());
}
