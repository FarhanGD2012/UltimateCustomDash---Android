#include <AnimatronicCellContainer.h>
#include "customNightLayer.h"
#define UCD "abb2k.ultimatecustomdash/"
using CocosDenshion::SimpleAudioEngine;

static const int SETS[] = {5, 10, 15, 20, 1}, ADDS[] = {1, 5};
static const ccColor4B BLUE = {10, 40, 90, 255}, GRAY = {45, 45, 45, 255}, GREEN = {60, 130, 20, 255};
static const char* KEYS[] = {"sound", "background", "unlimitedPower", "fastNights", "unlimitedCoins"};
static const char* NAMES[] = {"Suara", "Latar bergerak", "Daya tanpa batas*", "Malam cepat*", "Koin tanpa batas*"};
static bool option(int i) { return CCUserDefault::sharedUserDefault()->getBoolForKey(KEYS[i], i < 2); }

static CCSprite* animated(const char* base, int count, float delay) {
    CCSprite* s = CCSprite::create(CCString::createWithFormat(UCD "%s1.png", base)->getCString());
    CCArray* frames = CCArray::create();
    for (int i = 1; i <= count; i++)
        frames->addObject(CCSpriteFrame::create(CCString::createWithFormat(UCD "%s%d.png", base, i)->getCString(), s->getTextureRect()));
    s->runAction(CCRepeatForever::create(CCAnimate::create(CCAnimation::createWithSpriteFrames(frames, delay))));
    return s;
}
static CCLabelTTF* label(CCNode* parent, const char* text, float x, float y, float size) {
    CCLabelTTF* l = CCLabelTTF::create(text, "sans-serif", size);
    l->setPosition(ccp(x, y));
    parent->addChild(l, 2);
    return l;
}
void customNightLayer::button(CCNode* parent, std::vector<Btn>& list, int id, float x, float y, float w, float h, ccColor4B color, const char* text, float size, CCLabelTTF** out) {
    CCLayerColor* edge = CCLayerColor::create(ccc4(210, 220, 230, 255), w, h);
    edge->setPosition(ccp(x, y));
    parent->addChild(edge);
    CCLayerColor* fill = CCLayerColor::create(color, w - 2, h - 2);
    fill->setPosition(ccp(x + 1, y + 1));
    parent->addChild(fill, 1);
    CCLabelTTF* l = label(parent, text, x + w / 2, y + h / 2, size);
    if (out) *out = l;
    list.push_back({CCRectMake(x, y, w, h), id});
}

bool customNightLayer::init() {
    if (!CCLayer::init()) return false;
    CCSize win = CCDirector::sharedDirector()->getWinSize();
    bg = CCNode::create();
    for (int i = 0; i < 300; i++) {
        int pick = rand() % 5;
        if (pick == 2) continue;
        CCSprite* tile = (pick == 0 || pick == 3) ? animated("bgtilesBlue", 9, 0.2f) : animated("bgtilesRed", 13, 0.15f);
        tile->setPosition(ccp(24.f * (i % 30) - 348, 26.75f * (i / 30) - 121));
        tile->setOpacity(90);
        bg->addChild(tile);
    }
    bg->setPosition(ccp(win.width / 2, win.height / 2));
    bg->setScale(1.21f);
    bg->setVisible(option(1));
    addChild(bg, -50);

    float px = win.width - 112;
    _MenuSideBar = new MenuSideBar();
    cells = AnimatronicCellContainer::create(std::vector<AnimatronicCell*>{
#include "cells.inc"
    }, 50, 10, 2);
    float s = MIN(1.52f, (px - 6) / 400.f);
    cells->setPosition(ccp((px - 400 * s) / 2 + 20 * s, 160 + 80 * s));
    cells->setScale(s);
    cells->dad = this;
    addChild(cells, 1);

    button(this, mainBtns, 0, px, 291, 70, 27, GRAY, "SET", 14);
    button(this, mainBtns, 1, px + 71, 291, 38, 27, GRAY, "5", 14, &setLabel);
    button(this, mainBtns, 2, px, 262, 70, 27, GRAY, "ADD", 14);
    button(this, mainBtns, 3, px + 71, 262, 38, 27, GRAY, "1", 14, &addLabel);
    button(this, mainBtns, 4, px, 231, 109, 28, BLUE, "SEMUA 0", 13);
    button(this, mainBtns, 5, px, 200, 109, 28, BLUE, "ACAK", 13);
    label(this, "Point Value:", px + 70, 185, 11);
    points = CCLabelBMFont::create("0", UCD "clickteamBig.fnt");
    points->setPosition(ccp(px + 70, 163));
    addChild(points);
    label(this, "High Score:", px + 70, 138, 11);
    label(this, "0", px + 70, 118, 20);
    button(this, mainBtns, 6, px, 62, 109, 44, GREEN, "GO!", 22);
    button(this, mainBtns, 7, px, 32, 109, 28, BLUE, "OPTIONS", 13);
    button(this, mainBtns, 8, px, 2, 109, 28, BLUE, "BANTUAN", 13);

    toast = label(this, "", px / 2, 160, 18);
    toast->setZOrder(90);
    SimpleAudioEngine::sharedEngine()->setEffectsVolume(option(0) ? 1.f : 0.f);
    setTouchEnabled(true);
    scheduleUpdate();
    return true;
}
void customNightLayer::openPage(int page) {
    if (overlay) overlay->removeFromParent();
    overlay = nullptr;
    _settingsLayer = nullptr;
    overBtns.clear();
    if (!page) return;
    CCSize win = CCDirector::sharedDirector()->getWinSize();
    overlay = CCLayerColor::create(ccc4(0, 0, 0, 245), win.width, win.height);
    addChild(overlay, 100);
    _settingsLayer = overlay;
    if (page == 1) {
        for (int i = 0; i < 5; i++) {
            float x = win.width / 2 + (i < 2 ? -190 : 40), y = i < 2 ? 220 - i * 70 : 255 - (i - 2) * 70;
            label(overlay, NAMES[i], x + 75, y + 40, 15);
            button(overlay, overBtns, 10 + i, x, y, 150, 30, GRAY, option(i) ? "ON" : "OFF", 15);
        }
        label(overlay, "* Cheat: pilihan disimpan, baru berpengaruh setelah gameplay ada", win.width / 2, 55, 11);
    } else {
        const char* lines[] = {"Ketuk karakter untuk melihat info dan tombol panah.", "Ketuk panah: AI naik atau turun satu.",
            "Tahan panah: AI berubah terus.", "SET: isi semua karakter dengan angka di sebelahnya.", "ADD: tambah semua karakter.",
            "Gameplay (GO) belum tersedia."};
        for (int i = 0; i < 6; i++) label(overlay, lines[i], win.width / 2, 260 - i * 32, 15);
    }
    button(overlay, overBtns, 9, win.width - 120, 8, 110, 32, BLUE, "BACK", 15);
}
void customNightLayer::press(int id) {
    SimpleAudioEngine::sharedEngine()->playEffect(UCD "blip.mp3");
    if (id == 0) cells->SetAll(SETS[setIndex]);
    if (id == 1) { setIndex = (setIndex + 1) % 5; setLabel->setString(CCString::createWithFormat("%d", SETS[setIndex])->getCString()); }
    if (id == 2) cells->AddAll(ADDS[addIndex]);
    if (id == 3) { addIndex = (addIndex + 1) % 2; addLabel->setString(CCString::createWithFormat("%d", ADDS[addIndex])->getCString()); }
    if (id == 4) cells->SetAll(0);
    if (id == 5) cells->SetAll(-1);
    if (id == 6) { toast->setString("Gameplay belum diport"); toastTime = 2; }
    if (id == 7) openPage(1);
    if (id == 8) openPage(2);
    if (id == 9) openPage(0);
    if (id >= 10) {
        int i = id - 10;
        CCUserDefault::sharedUserDefault()->setBoolForKey(KEYS[i], !option(i));
        CCUserDefault::sharedUserDefault()->flush();
        SimpleAudioEngine::sharedEngine()->setEffectsVolume(option(0) ? 1.f : 0.f);
        bg->setVisible(option(1));
        openPage(1);
    }
}
void customNightLayer::registerWithTouchDispatcher() {
    CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, 0, true);
}
bool customNightLayer::ccTouchBegan(CCTouch* t, CCEvent*) {
    CCPoint p = t->getLocation();
    ucd::pointerPos() = p;
    for (const Btn& b : overlay ? overBtns : mainBtns) {
        if (!b.r.containsPoint(p)) continue;
        press(b.id);
        return true;
    }
    if (!overlay) { clicking = true; release = false; }
    return true;
}
void customNightLayer::ccTouchMoved(CCTouch* t, CCEvent*) { ucd::pointerPos() = t->getLocation(); }
void customNightLayer::ccTouchEnded(CCTouch*, CCEvent*) { release = true; }
void customNightLayer::ccTouchCancelled(CCTouch*, CCEvent*) { release = true; }
void customNightLayer::update(float dt) {
    if (release) { clicking = false; release = false; }
    if (toastTime > 0 && (toastTime -= dt) <= 0) toast->setString("");
    points->setString(CCString::createWithFormat("%d", _MenuSideBar->OverallPoints)->getCString());
}
