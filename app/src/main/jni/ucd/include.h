#pragma once
#include <string>
#include <vector>
#include <sstream>
#include "cocos2d.h"
#include "SimpleAudioEngine.h"
using namespace cocos2d;
#define GEODE_IS_MOBILE 1
#define removeMeAndCleanup removeFromParent
inline const char* operator""_spr(const char* s, size_t) {
    static std::vector<std::string*> keep;
    keep.push_back(new std::string(std::string("abb2k.ultimatecustomdash/") + s));
    return keep.back()->c_str();
}
struct Mod {
    static Mod* get() { static Mod m; return &m; }
    template <class T> T getSavedValue(const char*, T def) { return def; }
};
struct AudioSource {
    enum class VolumeChannel { Custom };
    static CCNode* createEffect(const char* file, VolumeChannel, float, float) {
        CocosDenshion::SimpleAudioEngine::sharedEngine()->playEffect(file);
        return CCNode::create();
    }
};
namespace ucd { inline CCPoint& pointerPos() { static CCPoint p; return p; } }
