#pragma once
#include <include.h>
struct MenuSideBar { bool UsingcharInfo = false; int OverallPoints = 0; };
class customNightLayer : public CCLayer {
public:
    bool clicking = false, release = false;
    float doubleClickTimer = 0;
    MenuSideBar* _MenuSideBar = nullptr;
    void *_creditsLayer = nullptr, *_settingsLayer = nullptr, *_officeLayer = nullptr, *_PowerUpsLayer = nullptr, *_challenges = nullptr;
    class AnimatronicCellContainer* cells = nullptr;
    CCLabelTTF *points = nullptr, *infoLabel = nullptr;
    bool init() override;
    void update(float dt) override;
    bool ccTouchBegan(CCTouch* t, CCEvent*) override;
    void ccTouchMoved(CCTouch* t, CCEvent*) override;
    void ccTouchEnded(CCTouch*, CCEvent*) override;
    void ccTouchCancelled(CCTouch*, CCEvent*) override;
    void registerWithTouchDispatcher() override;
    CREATE_FUNC(customNightLayer);
};
