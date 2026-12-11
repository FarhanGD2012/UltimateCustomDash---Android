LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)
LOCAL_MODULE := ucd
LOCAL_SRC_FILES := main.cpp menu.cpp game.cpp ucd/AnimatronicCell.cpp ucd/AnimatronicCellContainer.cpp ucd/discriptionBox.cpp
LOCAL_C_INCLUDES := $(LOCAL_PATH)/ucd
LOCAL_WHOLE_STATIC_LIBRARIES := cocos2dx_static cocosdenshion_static
include $(BUILD_SHARED_LIBRARY)
$(call import-module,cocos2dx)
$(call import-module,CocosDenshion/android)
