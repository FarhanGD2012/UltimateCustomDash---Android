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
    float sx = MIN(1.45f, (px - 6) / 400.f), sy = 1.2f;
    gsx = sx; gsy = sy;   // 5 baris pas di tinggi layar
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
static void frame(CCNode* n, float x, float y, float w, float h, ccColor4B c, float t = 2) {
    float r[4][4] = {{x, y, w, t}, {x, y + h - t, w, t}, {x, y, t, h}, {x + w - t, y, t, h}};
    for (auto& q : r) { CCLayerColor* l = CCLayerColor::create(c, q[2], q[3]); l->setPosition(ccp(q[0], q[1])); n->addChild(l, 5); }
}
static int ctrlSize() { return CCUserDefault::sharedUserDefault()->getIntegerForKey("ctrlSize", 1); }
static CCLabelTTF* leftLabel(CCNode* p, const char* t, float x, float y, float s) { CCLabelTTF* l = label(p, t, x, y, s); l->setAnchorPoint(ccp(0, 0.5f)); return l; }
void customNightLayer::openPage(int page) {
    if (overlay) overlay->removeFromParent();
    overlay = nullptr;
    _settingsLayer = nullptr;
    overBtns.clear();
    select(nullptr);
    if (!page) return;
    CCSize win = CCDirector::sharedDirector()->getWinSize();
    float mid = win.width / 2;
    overlay = CCLayerColor::create(ccc4(0, 0, 0, 215), win.width, win.height);
    addChild(overlay, 100);
    _settingsLayer = overlay;
    if (page == 1) {            // OPTIONS
        const char* sizes[] = {"100%", "130%", "160%"};
        label(overlay, "Sound", 120, 282, 15);            button(overlay, overBtns, 10, 40, 238, 160, 34, GRAY, option(0) ? "ON" : "OFF", 15);
        label(overlay, "Moving Background", 120, 218, 15); button(overlay, overBtns, 11, 40, 174, 160, 34, GRAY, option(1) ? "ON" : "OFF", 15);
        label(overlay, "Controller Size", 120, 154, 15);   button(overlay, overBtns, 21, 40, 110, 160, 34, GRAY, sizes[ctrlSize()], 15);
        label(overlay, "UCD Port v0.2", 60, 14, 11);
        button(overlay, overBtns, 8, win.width - 130, 90, 120, 34, BLUE, "CONTROLS", 15);
        button(overlay, overBtns, 20, win.width - 130, 49, 120, 34, BLUE, "CHEATS", 15);
    } else if (page == 3) {     // CHEATS
        leftLabel(overlay, "Cheats", 40, 292, 22);
        leftLabel(overlay, "- Unlimited power: never run out of electricity.\n- Fast nights: time elapses 2x faster.\n- Unlimited coins: never run out of coins.\nUsable simultaneously or separately.", 40, 228, 13);
        const char* nm[] = {"Unlimited\nPower", "Fast\nNights", "Unlimited\nCoins"};
        for (int i = 0; i < 3; i++) {
            label(overlay, nm[i], 90 + i * 150, 120, 14);
            button(overlay, overBtns, 12 + i, 30 + i * 150, 50, 120, 34, GRAY, option(2 + i) ? "ON" : "OFF", 15);
        }
    } else {                    // CONTROLS
        float cx = mid, cy = 168, w = 300, h = 130;
        CCSprite* office = CCSprite::create("office.png");
        office->setScaleX(w / office->getContentSize().width); office->setScaleY(h / office->getContentSize().height);
        office->setPosition(ccp(cx, cy)); office->setOpacity(120); overlay->addChild(office);
        frame(overlay, cx - w / 2, cy - h / 2, w, h, ccc4(230, 200, 20, 255));
        const char* t[] = {"Pan Left (hold)", "Pan Right (hold)", "Quit (hold)", "Doors *", "Desk Fan *", "Vents *", "Devices", "Mask", "Flashlight", "Monitor"};
        const float p[][2] = {{-70, 248}, {70, 248}, {(win.width/2-50), 218}, {-(win.width/2-50), 200}, {-(win.width/2-50), 168}, {-(win.width/2-50), 136}, {(win.width/2-50), 168}, {-90, 85}, {0, 85}, {90, 85}};
        for (int i = 0; i < 10; i++) label(overlay, t[i], cx + p[i][0], p[i][1], 13);
        label(overlay, "* or tap directly on object (if enabled in the options)", mid, 30, 12);
    }
    button(overlay, overBtns, 9, win.width - 130, 8, 120, 34, BLUE, "BACK", 16);
}
void customNightLayer::select(AnimatronicCell* cell) {
    if (popup) popup->removeFromParent();
    popup = nullptr; aiLabel = nullptr;
    picked = cell;
    holdDir = 0;
    if (!cell) return;
    CCSize win = CCDirector::sharedDirector()->getWinSize();
    float pw = 40 * gsx, ph = 52 * gsy, cw = pw - 3.5f, ch = ph - 3.5f;
    CCPoint c = cell->convertToWorldSpace(CCPointZero);
    bool mirror = c.x - 2 * pw - cw / 2 < 2, lower = c.y - ph - ch / 2 < 2;
    float bx = mirror ? c.x - cw / 2 : c.x - 2 * pw - cw / 2, bw = 2 * pw + cw;
    float by = lower ? c.y - ch / 2 : c.y - ph - ch / 2, bh = ph + ch;
    float ay = lower ? c.y + ph : c.y - ph;
    popup = CCNode::create();
    addChild(popup, 50);
    CCLayerColor* fill = CCLayerColor::create(ccc4(8, 20, 60, 255), bw, bh);
    fill->setPosition(ccp(bx, by));
    popup->addChild(fill);
    frame(popup, bx, by, bw, bh, ccc4(235, 240, 245, 255));
    std::string text = cell->Name + ": " + cell->Discription;
    float tw = 2 * pw - 8, tx = mirror ? c.x + cw / 2 + 4 : bx + 4;
    CCLabelTTF* info = CCLabelTTF::create(text.c_str(), "sans-serif", text.size() > 200 ? 9.f : 10.5f, CCSizeMake(tw, bh - 8), kCCTextAlignmentLeft, kCCVerticalTextAlignmentTop);
    info->setPosition(ccp(tx + tw / 2, by + bh / 2));
    popup->addChild(info, 2);
    CCSprite* src = cell->AnimatronicSprite;
    CCSprite* th = CCSprite::createWithTexture(src->getTexture(), src->getTextureRect());
    th->setPosition(c);
    th->setScaleX(cw / th->getContentSize().width);
    th->setScaleY(ch / th->getContentSize().height);
    popup->addChild(th, 3);
    frame(popup, c.x - cw / 2, c.y - ch / 2, cw, ch, ccc4(255, 255, 255, 255), 2.5f);   // kotak pilihan
    aiLabel = label(popup, "0", c.x + cw / 2 - 10, c.y - ch / 2 + 10, 14);
    aiLabel->setZOrder(6);
    std::vector<Btn> unused;
    CCLabelTTF *a1, *a2;
    float hh = ch / 2 - 1;
    button(popup, unused, 0, c.x - cw / 2, ay + 1, cw, hh, ccc4(120, 120, 128, 255), "\u25B2", hh * 0.8f, &a1);
    button(popup, unused, 0, c.x - cw / 2, ay - ch / 2, cw, hh, ccc4(120, 120, 128, 255), "\u25BC", hh * 0.8f, &a2);
    a1->setColor(ccc3(30, 110, 255)); a2->setColor(ccc3(30, 110, 255));
    upRect = CCRectMake(c.x - cw / 2, ay + 1, cw, hh);
    downRect = CCRectMake(c.x - cw / 2, ay - ch / 2, cw, hh);
    boxRect = CCRectMake(bx, by, bw, bh);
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
    if (id == 21) { CCUserDefault::sharedUserDefault()->setIntegerForKey("ctrlSize", (ctrlSize() + 1) % 3); openPage(1); }
    if (id >= 10 && id < 15) {
        int i = id - 10;
        CCUserDefault::sharedUserDefault()->setBoolForKey(KEYS[i], !option(i));
        CCUserDefault::sharedUserDefault()->flush();
        SimpleAudioEngine::sharedEngine()->setEffectsVolume(option(0) ? 1.f : 0.f);
        if (i == 0 || i == 1) { bg->setVisible(option(1));
        } else { }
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
    if (aiLabel && picked) aiLabel->setString(CCString::createWithFormat("%d", picked->AILevel)->getCString());
    points->setString(CCString::createWithFormat("%d", _MenuSideBar->OverallPoints)->getCString());
}
