#pragma once
#include <include.h>
struct MenuSideBar { bool UsingcharInfo = true; int OverallPoints = 0; };
struct Btn { CCRect r; int id; };
class customNightLayer : public CCLayer {
public:
    bool clicking = false, release = false;
    float doubleClickTimer = 0;
    MenuSideBar* _MenuSideBar = nullptr;
    void *_creditsLayer = nullptr, *_settingsLayer = nullptr, *_officeLayer = nullptr, *_PowerUpsLayer = nullptr, *_challenges = nullptr;
    class AnimatronicCellContainer* cells = nullptr;
    CCNode *bg = nullptr, *overlay = nullptr;
    CCLabelBMFont* points = nullptr;
    CCLabelTTF *setLabel = nullptr, *addLabel = nullptr, *toast = nullptr;
    std::vector<Btn> mainBtns, overBtns;
    int setIndex = 0, addIndex = 0;
    float toastTime = 0, holdTime = 0, gsx = 1, gsy = 1;
    CCLabelTTF* aiLabel = nullptr;
    int holdDir = 0;
    class AnimatronicCell* picked = nullptr;
    CCNode* popup = nullptr;
    CCRect upRect, downRect, boxRect;
    void select(class AnimatronicCell* cell);
    void change(int by);
    void button(CCNode* parent, std::vector<Btn>& list, int id, float x, float y, float w, float h, ccColor4B color, const char* text, float size, CCLabelTTF** out = nullptr);
    void openPage(int page);
    void press(int id);
    bool init() override;
    void update(float dt) override;
    bool ccTouchBegan(CCTouch* t, CCEvent*) override;
    void ccTouchMoved(CCTouch* t, CCEvent*) override;
    void ccTouchEnded(CCTouch*, CCEvent*) override;
    void ccTouchCancelled(CCTouch*, CCEvent*) override;
    void registerWithTouchDispatcher() override;
    CREATE_FUNC(customNightLayer);
};
