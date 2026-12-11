APP_STL := c++_static
APP_PLATFORM := android-21
APP_CPPFLAGS := -std=c++17 -frtti -fexceptions -Wno-register -Wno-c++11-narrowing -DCC_ENABLE_CHIPMUNK_INTEGRATION=0
APP_CFLAGS := -Wno-error=format-security
APP_LDFLAGS := -Wl,-z,max-page-size=16384
