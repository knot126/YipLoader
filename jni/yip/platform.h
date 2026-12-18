#ifndef YIPLOADER_PLATFORM_H
#define YIPLOADER_PLATFORM_H

#ifdef ANDROID

#include <android_native_app_glue.h>
#include <android/asset_manager.h>

#else

#include "pc/android.h"

#endif

#endif // YIPLOADER_PLATFORM_H
