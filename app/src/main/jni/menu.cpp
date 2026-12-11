#include <AnimatronicCellContainer.h>
#include "customNightLayer.h"
void startNight(customNightLayer* menu);
#define UCD "abb2k.ultimatecustomdash/"
using CocosDenshion::SimpleAudioEngine;

static const int SETS[] = {5, 10, 15, 20, 1}, ADDS[] = {1, 5};
static const ccColor4B BLUE = {10, 40, 90, 255}, GRAY = {45, 45, 45, 255}, GREEN = {60, 130, 20, 255};
static const char* KEYS[] = {"sound", "background", "unlimitedPower", "fastNights", "unlimitedCoins"};
static const char* NAMES[] = {"Sound", "Moving Background", "Unlimited Power", "Fast Nights", "Unlimited Coins"};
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
    float sx = MIN(1.45f, (px - 6) / 400.f), sy = 1.2f;   // 5 baris pas di tinggi layar
    cells->setPosition(ccp((px - 400 * sx) / 2 + 20 * sx, 160 + 104 * sy));
    cells->setScaleX(sx);
    cells->setScaleY(sy);
    cells->dad = this;
    addChild(cells, 1);

    button(this, mainBtns, 0, px, 291, 70, 27, GRAY, "SET", 14);
    button(this, mainBtns, 1, px + 71, 291, 38, 27, GRAY, "5", 14, &setLabel);
    button(this, mainBtns, 2, px, 262, 70, 27, GRAY, "ADD", 14);
    button(this, mainBtns, 3, px + 71, 262, 38, 27, GRAY, "1", 14, &addLabel);
    button(this, mainBtns, 4, px, 231, 109, 28, BLUE, "ALL 0", 13);
    button(this, mainBtns, 5, px, 200, 109, 28, BLUE, "RANDOM", 13);
    label(this, "Point Value:", px + 70, 185, 11);
    points = CCLabelBMFont::create("0", UCD "clickteamBig.fnt");
    points->setPosition(ccp(px + 70, 163));
    addChild(points);
    label(this, "High Score:", px + 70, 138, 11);
    label(this, "0", px + 70, 118, 20);
    button(this, mainBtns, 6, px, 62, 109, 44, GREEN, "GO!", 22);
    button(this, mainBtns, 7, px, 32, 109, 28, BLUE, "OPTIONS", 13);
    button(this, mainBtns, 8, px, 2, 109, 28, BLUE, "HELP", 13);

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
    select(nullptr);
    if (!page) return;
    CCSize win = CCDirector::sharedDirector()->getWinSize();
    float mid = win.width / 2;
    overlay = CCLayerColor::create(ccc4(0, 0, 0, 248), win.width, win.height);
    addChild(overlay, 100);
    _settingsLayer = overlay;
    if (page == 1) {            // OPTIONS
        for (int i = 0; i < 2; i++) {
            float x = mid - 200 + i * 220;
            label(overlay, NAMES[i], x + 90, 232, 18);
            button(overlay, overBtns, 10 + i, x, 175, 180, 42, GRAY, option(i) ? "ON" : "OFF", 18);
        }
        button(overlay, overBtns, 8, win.width - 130, 102, 120, 36, BLUE, "CONTROLS", 15);
        button(overlay, overBtns, 20, win.width - 130, 64, 120, 36, BLUE, "CHEATS", 15);
    } else if (page == 3) {     // CHEATS
        label(overlay, "CHEATS", mid, 285, 22);
        label(overlay, "Unlimited Power: never run out of electricity.\nFast Nights: time passes 2x faster.\nUnlimited Coins: never run out of coins.", mid, 225, 15);
        for (int i = 2; i < 5; i++) {
            float x = mid - 235 + (i - 2) * 165;
            label(overlay, NAMES[i], x + 70, 150, 15);
            button(overlay, overBtns, 10 + i, x, 96, 140, 38, GRAY, option(i) ? "ON" : "OFF", 17);
        }
        label(overlay, "Saved now, takes effect once gameplay is added.", mid, 60, 11);
    } else {                    // CONTROLS
        CCSprite* office = CCSprite::create("office.png");
        office->setScaleX(440 / office->getContentSize().width);
        office->setScaleY(220 / office->getContentSize().height);
        office->setPosition(ccp(mid, 175));
        office->setOpacity(110);
        overlay->addChild(office);
        const char* t[] = {"Pan Left (hold)", "Pan Right (hold)", "Doors", "Desk Fan", "Vents", "Mask", "Flashlight", "Monitor", "Quit (hold)", "Devices"};
        const float pos[][2] = {{-130, 298}, {130, 298}, {-175, 220}, {-175, 175}, {-175, 130}, {-130, 78}, {0, 78}, {130, 78}, {175, 260}, {175, 175}};
        for (int i = 0; i < 10; i++) label(overlay, t[i], mid + pos[i][0], pos[i][1], 15);
        label(overlay, "Planned layout: gameplay is not available yet.", mid, 48, 11);
        label(overlay, "Tap a character for info. Tap or hold the arrows to change AI.", mid, 22, 11);
    }
    button(overlay, overBtns, 9, win.width - 130, 8, 120, 36, BLUE, "BACK", 16);
}
void customNightLayer::select(AnimatronicCell* cell) {
    if (picked) {
        picked->CellOutlineSelected->setVisible(false);
        picked->CellOutline->setVisible(true);
    }
    if (popup) popup->removeFromParent();
    popup = nullptr;
    picked = cell;
    holdDir = 0;
    if (!cell) return;
    cell->CellOutlineSelected->setVisible(true);
    cell->CellOutline->setVisible(false);
    CCSize win = CCDirector::sharedDirector()->getWinSize();
    CCPoint c = cell->convertToWorldSpace(CCPointZero);
    popup = CCNode::create();
    addChild(popup, 50);
    std::string text = cell->Name + ": " + cell->Discription;
    float w = 230, h = 165, size = text.size() > 240 ? 12.f : 15.f;
    float x = c.x - 32 - w >= 2 ? c.x - 32 - w : c.x + 32;   // info di kiri, panah di kanan
    float y = MAX(3.f, MIN(c.y + 31 - h, 317 - h));
    boxRect = CCRectMake(x, y, w, h);
    CCLayerColor* edge = CCLayerColor::create(ccc4(235, 240, 245, 255), w, h);
    edge->setPosition(ccp(x, y));
    popup->addChild(edge);
    CCLayerColor* fill = CCLayerColor::create(ccc4(8, 20, 60, 255), w - 4, h - 4);
    fill->setPosition(ccp(x + 2, y + 2));
    popup->addChild(fill);
    CCLabelTTF* info = CCLabelTTF::create(text.c_str(), "sans-serif", size, CCSizeMake(w - 14, h - 12), kCCTextAlignmentLeft, kCCVerticalTextAlignmentTop);
    info->setPosition(ccp(x + w / 2, y + h / 2));
    popup->addChild(info, 2);
    float up = c.y > 100 ? c.y - 66 : c.y + 68;
    std::vector<Btn> unused;
    CCLabelTTF *a1, *a2;
    button(popup, unused, 0, c.x - 29, up, 58, 33, GRAY, "\u25B2", 24, &a1);
    button(popup, unused, 0, c.x - 29, up - 34, 58, 33, GRAY, "\u25BC", 24, &a2);
    a1->setColor(ccc3(30, 110, 255));
    a2->setColor(ccc3(30, 110, 255));
    upRect = CCRectMake(c.x - 29, up, 58, 33);
    downRect = CCRectMake(c.x - 29, up - 34, 58, 33);
}
void customNightLayer::change(int by) {
    if (!picked) return;
    int v = MAX(0, MIN(20, picked->AILevel + by));
    if (v != picked->AILevel) SimpleAudioEngine::sharedEngine()->playEffect(UCD "blip.mp3");
    picked->AILevel = v;
}
void customNightLayer::press(int id) {
    SimpleAudioEngine::sharedEngine()->playEffect(UCD "blip.mp3");
    if (id == 0) cells->SetAll(SETS[setIndex]);
    if (id == 1) { setIndex = (setIndex + 1) % 5; setLabel->setString(CCString::createWithFormat("%d", SETS[setIndex])->getCString()); }
    if (id == 2) cells->AddAll(ADDS[addIndex]);
    if (id == 3) { addIndex = (addIndex + 1) % 2; addLabel->setString(CCString::createWithFormat("%d", ADDS[addIndex])->getCString()); }
    if (id == 4) cells->SetAll(0);
    if (id == 5) cells->SetAll(-1);
    if (id == 6) { startNight(this); }
    if (id == 7) openPage(1);
    if (id == 8) openPage(2);
    if (id == 20) openPage(3);
    if (id == 9) openPage(0);
    if (id >= 10 && id < 15) {
        int i = id - 10;
        CCUserDefault::sharedUserDefault()->setBoolForKey(KEYS[i], !option(i));
        CCUserDefault::sharedUserDefault()->flush();
        SimpleAudioEngine::sharedEngine()->setEffectsVolume(option(0) ? 1.f : 0.f);
        bg->setVisible(option(1));
        openPage(i < 2 ? 1 : 3);
    }
}
void customNightLayer::registerWithTouchDispatcher() {
    CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, 0, true);
}
bool customNightLayer::ccTouchBegan(CCTouch* t, CCEvent*) {
    CCPoint p = t->getLocation();
    ucd::pointerPos() = p;
    if (popup && !overlay) {
        int dir = upRect.containsPoint(p) ? 1 : downRect.containsPoint(p) ? -1 : 0;
        if (dir) {
            change(dir);
            holdDir = dir;
            holdTime = 0.4f;
            return true;
        }
        if (boxRect.containsPoint(p)) return true;
    }
    for (const Btn& b : overlay ? overBtns : mainBtns) {
        if (!b.r.containsPoint(p)) continue;
        if (!overlay) select(nullptr);
        press(b.id);
        return true;
    }
    if (overlay) return true;
    CCObject* o = nullptr;
    CCARRAY_FOREACH(cells->getChildren(), o) {
        AnimatronicCell* cell = dynamic_cast<AnimatronicCell*>(o);
        if (cell && cell->AnimatronicSprite->boundingBox().containsPoint(cell->convertToNodeSpace(p))) {
            select(cell);
            return true;
        }
    }
    select(nullptr);
    return true;
}
void customNightLayer::ccTouchMoved(CCTouch* t, CCEvent*) {
    if (holdDir && !(holdDir > 0 ? upRect : downRect).containsPoint(t->getLocation())) holdDir = 0;
}
void customNightLayer::ccTouchEnded(CCTouch*, CCEvent*) { holdDir = 0; }
void customNightLayer::ccTouchCancelled(CCTouch*, CCEvent*) { holdDir = 0; }
void customNightLayer::update(float dt) {
    if (holdDir && (holdTime -= dt) <= 0) { change(holdDir); holdTime = 0.08f; }
    if (toastTime > 0 && (toastTime -= dt) <= 0) toast->setString("");
    points->setString(CCString::createWithFormat("%d", _MenuSideBar->OverallPoints)->getCString());
}
