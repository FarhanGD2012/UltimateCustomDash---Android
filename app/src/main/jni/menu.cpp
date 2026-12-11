#include <AnimatronicCellContainer.h>
#include "customNightLayer.h"

static const char* NAMES[] = {"Semua 0", "+1", "Semua 5", "Semua 20", "Acak", "Info"};

bool customNightLayer::init() {
    if (!CCLayer::init()) return false;
    CCSize win = CCDirector::sharedDirector()->getWinSize();
    float dx = MAX(0.f, (win.width - 568.f) / 2.f);
    _MenuSideBar = new MenuSideBar();
    cells = AnimatronicCellContainer::create(std::vector<AnimatronicCell*>{
#include "cells.inc"
    }, 50, 10, 2);
    cells->setPosition(ccp(28 + dx, 285));
    cells->setScale(1.2f);
    cells->dad = this;
    addChild(cells);
    for (int i = 0; i < 6; i++) {
        CCLabelTTF* b = CCLabelTTF::create(NAMES[i], "sans-serif", 13);
        b->setPosition(ccp(528 + dx, 270 - i * 38));
        addChild(b, 5);
        if (i == 5) infoLabel = b;
    }
    points = CCLabelTTF::create("0", "sans-serif", 14);
    points->setPosition(ccp(528 + dx, 30));
    addChild(points, 5);
    setTouchEnabled(true);
    scheduleUpdate();
    return true;
}
void customNightLayer::registerWithTouchDispatcher() {
    CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, 0, true);
}
bool customNightLayer::ccTouchBegan(CCTouch* t, CCEvent*) {
    CCPoint p = t->getLocation();
    ucd::pointerPos() = p;
    float x = 528 + MAX(0.f, (CCDirector::sharedDirector()->getWinSize().width - 568.f) / 2.f);
    for (int i = 0; i < 6; i++) {
        if (fabsf(p.x - x) > 36 || fabsf(p.y - (270 - i * 38)) > 17) continue;
        if (i == 0) cells->SetAll(0);
        if (i == 1) cells->AddAll(1);
        if (i == 2) cells->SetAll(5);
        if (i == 3) cells->SetAll(20);
        if (i == 4) cells->SetAll(-1);
        if (i == 5) {
            _MenuSideBar->UsingcharInfo = !_MenuSideBar->UsingcharInfo;
            infoLabel->setString(_MenuSideBar->UsingcharInfo ? "Info: ON" : "Info");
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
    points->setString(CCString::createWithFormat("Poin %d", _MenuSideBar->OverallPoints)->getCString());
}
