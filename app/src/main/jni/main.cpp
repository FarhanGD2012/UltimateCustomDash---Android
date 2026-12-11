#include <jni.h>
#include "cocos2d.h"
#include "SimpleAudioEngine.h"
#include "platform/android/jni/JniHelper.h"
using namespace cocos2d;
using CocosDenshion::SimpleAudioEngine;

class TestLayer : public CCLayer {
public:
    bool init() override {
        if (!CCLayer::init()) return false;
        CCSize win = CCDirector::sharedDirector()->getWinSize();
        CCSprite* office = CCSprite::create("office.png");
        office->setPosition(ccp(win.width / 2, win.height / 2));
        office->setScale(win.height / office->getContentSize().height);
        addChild(office);
        CCLabelTTF* label = CCLabelTTF::create("Tahap 1 - ketuk layar", "sans-serif", 22);
        label->setPosition(ccp(win.width / 2, win.height - 24));
        addChild(label);
        SimpleAudioEngine::sharedEngine()->preloadEffect("coin.mp3");
        setTouchEnabled(true);
        return true;
    }
    void ccTouchesEnded(CCSet*, CCEvent*) override {
        SimpleAudioEngine::sharedEngine()->playEffect("coin.mp3");
    }
    CREATE_FUNC(TestLayer);
};

class AppDelegate : private CCApplication {
    bool applicationDidFinishLaunching() override {
        CCDirector* d = CCDirector::sharedDirector();
        d->setOpenGLView(CCEGLView::sharedOpenGLView());
        CCSize f = CCEGLView::sharedOpenGLView()->getFrameSize();
        CCEGLView::sharedOpenGLView()->setDesignResolutionSize(320 * f.width / f.height, 320, kResolutionExactFit);
        d->setContentScaleFactor(2.0f);
        CCScene* scene = CCScene::create();
        scene->addChild(TestLayer::create());
        d->runWithScene(scene);
        return true;
    }
    void applicationDidEnterBackground() override {
        CCDirector::sharedDirector()->stopAnimation();
        SimpleAudioEngine::sharedEngine()->pauseAllEffects();
    }
    void applicationWillEnterForeground() override {
        CCDirector::sharedDirector()->startAnimation();
        SimpleAudioEngine::sharedEngine()->resumeAllEffects();
    }
};

extern "C" {
jint JNI_OnLoad(JavaVM* vm, void*) { JniHelper::setJavaVM(vm); return JNI_VERSION_1_4; }
void Java_org_cocos2dx_lib_Cocos2dxRenderer_nativeInit(JNIEnv*, jobject, jint w, jint h) {
    if (!CCDirector::sharedDirector()->getOpenGLView()) {
        CCEGLView::sharedOpenGLView()->setFrameSize(w, h);
        new AppDelegate();
        CCApplication::sharedApplication()->run();
    } else {
        ccGLInvalidateStateCache();
        CCShaderCache::sharedShaderCache()->reloadDefaultShaders();
        ccDrawInit();
        CCTextureCache::reloadAllTextures();
        CCDirector::sharedDirector()->setGLDefaultValues();
    }
}
}
