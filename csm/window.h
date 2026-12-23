#ifndef CM_WINDOW_H
#define CM_WINDOW_H

#include "android/android.h"
#include "vendor/gles2.h"
#include <GLFW/glfw3.h>

typedef struct CMWindow {
	GLFWwindow *window;
	struct android_app *app;
	AInputEvent fakeTouchEvent;
	AInputEvent fakeKeyEvent;
	int isDown;
} CMWindow;

extern CMWindow *gWindow;

CMWindow *CMWindow_create(const char *title, struct android_app *app);
void CMWindow_setWindowIcon(CMWindow *self, const char *path);
void CMWindow_setTitle(CMWindow *self, const char *title);
float CMWindow_getX(CMWindow *self);
float CMWindow_getY(CMWindow *self);
void CMWindow_makeContextCurrent(CMWindow *self);
void CMWindow_swapBuffers(CMWindow *self);
int CMWindow_shouldClose(CMWindow *self);
void CMWindow_pollEvents(void);
void CMWindow_destroy(CMWindow *self);


#endif
