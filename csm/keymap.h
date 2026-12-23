#ifndef CM_KEYMAP_H
#define CM_KEYMAP_H

#include <GLFW/glfw3.h>
#include "android/misc.h"

extern const unsigned gGlfwToAndroidKeymap[GLFW_KEY_LAST+1];
unsigned mapKeyModifiers(unsigned in);

#endif
