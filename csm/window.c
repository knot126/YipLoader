/**
 * Stuff for managing the window and OpenGL
 */

#include "window.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "config.h"
#include "util.h"
#include "keymap.h"

#define STBI_ONLY_PNG
#define STB_IMAGE_IMPLEMENTATION
#include "vendor/stb_image.h"

CMWindow *gWindow;

void cm_process_mouse_button(GLFWwindow *window, int button, int action, int mods) {
	CMWindow *self = glfwGetWindowUserPointer(window);
	
	if (button != GLFW_MOUSE_BUTTON_LEFT) {
		return;
	}
	
	self->fakeTouchEvent.type = AINPUT_EVENT_TYPE_MOTION;
	self->fakeTouchEvent.source = AINPUT_SOURCE_CLASS_POINTER;
	
	if (action == GLFW_PRESS) {
		self->isDown = 1;
		self->fakeTouchEvent.action = AMOTION_EVENT_ACTION_POINTER_DOWN;
		self->app->onInputEvent(self->app, &self->fakeTouchEvent);
	}
	else if (action == GLFW_RELEASE) {
		self->isDown = 0;
		self->fakeTouchEvent.action = AMOTION_EVENT_ACTION_POINTER_UP;
		self->app->onInputEvent(self->app, &self->fakeTouchEvent);
	}
}

void cm_process_mouse_position(GLFWwindow *window, double x, double y) {
	CMWindow *self = glfwGetWindowUserPointer(window);
	
	int winX = 0, winY = 0;
	int fbX = 0, fbY = 0;
	glfwGetWindowSize(window, &winX, &winY);
	glfwGetFramebufferSize(window, &fbX, &fbY);
	
	float scaleX = (float)fbX / (float)winX;
	float scaleY = (float)fbY / (float)winY;
	
	self->fakeTouchEvent.x = scaleX * x;
	self->fakeTouchEvent.y = scaleY * y;
	
	if (self->isDown) {
		self->fakeTouchEvent.type = AINPUT_EVENT_TYPE_MOTION;
		self->fakeTouchEvent.source = AINPUT_SOURCE_CLASS_POINTER;
		self->fakeTouchEvent.action = AMOTION_EVENT_ACTION_MOVE;
		self->app->onInputEvent(self->app, &self->fakeTouchEvent);
	}
}

int mapGlfwActionToAndroidAction[] = {
	[GLFW_PRESS] = AKEY_EVENT_ACTION_DOWN,
	[GLFW_RELEASE] = AKEY_EVENT_ACTION_UP,
	[GLFW_REPEAT] = AKEY_EVENT_ACTION_MULTIPLE,
};

void cm_process_key(GLFWwindow *window, int key, int scancode, int action, int mods) {
	CMWindow *self = glfwGetWindowUserPointer(window);
	
	self->fakeKeyEvent.type = AINPUT_EVENT_TYPE_KEY;
	self->fakeKeyEvent.source = AINPUT_SOURCE_CLASS_BUTTON;
	self->fakeKeyEvent.action = mapGlfwActionToAndroidAction[action];
	self->fakeKeyEvent.keyCode = gGlfwToAndroidKeymap[key];
	self->fakeKeyEvent.modifiers = mapKeyModifiers(mods);
	
	if (self->fakeKeyEvent.keyCode) {
		self->app->onInputEvent(self->app, &self->fakeKeyEvent);
	}
}

void cm_process_window_size_change(GLFWwindow *window, int x, int y) {
	CMWindow *self = glfwGetWindowUserPointer(window);
	
	self->app->onAppCmd(self->app, APP_CMD_TERM_WINDOW);
	self->app->onAppCmd(self->app, APP_CMD_INIT_WINDOW);
}

void cm_process_window_focus(GLFWwindow *window, int focused) {
	CMWindow *self = glfwGetWindowUserPointer(window);
	
	/**
	 * The behaviour that results from the window actually loosing focus on
	 * Android isn't really desireable on PC, instead it's better to just
	 * quickly send the unfocus and focus event so the game pauses itself.
	 */
#ifdef PROPER_WINDOW_FOCUSING
	if (focused) {
		self->app->onAppCmd(self->app, APP_CMD_INIT_WINDOW);
		self->app->onAppCmd(self->app, APP_CMD_GAINED_FOCUS);
	}
	else {
		self->app->onAppCmd(self->app, APP_CMD_LOST_FOCUS);
		self->app->onAppCmd(self->app, APP_CMD_TERM_WINDOW);
	}
#else
	self->app->onAppCmd(self->app, APP_CMD_LOST_FOCUS);
	self->app->onAppCmd(self->app, APP_CMD_GAINED_FOCUS);
#endif
}

static void CMWindow_fixXY(int *x, int *y) {
	/**
	 * Smash hit crashes if y > x, so let's make it not do that.
	 */
	
	if (*y > *x) {
		*y = *x;
	}
}

static int CMWindow_getConfig(int *x, int *y, GLFWmonitor **fullScreenDisplay) {
	GLFWmonitor *primary = glfwGetPrimaryMonitor();
	
	if (!primary) {
		return 100;
	}
	
	const GLFWvidmode *videoMode = glfwGetVideoMode(primary);
	
	if (!videoMode) {
		return 101;
	}
	
	// Handle full screen which should be simple enough
	int fullscreen = CMConfig_getIntegerWithDefault(gConfig, "fullscreen", 0);
	
	if (fullscreen) {
		// Needed for the "windowed full screen" thing which I hear many are a
		// fan of
		// https://www.glfw.org/docs/latest/window_guide.html#window_windowed_full_screen
		glfwWindowHint(GLFW_RED_BITS, videoMode->redBits);
		glfwWindowHint(GLFW_GREEN_BITS, videoMode->greenBits);
		glfwWindowHint(GLFW_BLUE_BITS, videoMode->blueBits);
		glfwWindowHint(GLFW_REFRESH_RATE, videoMode->refreshRate);
		
		*x = videoMode->width;
		*y = videoMode->height;
		*fullScreenDisplay = primary;
		CMWindow_fixXY(x, y);
		return 0;
	}
	
	// Now get the default width and height, which I have arbitrarily decided is
	// 0.75 * dimension as a "nice number".
	
	// It really pisses me off when games have a display size option but the
	// OS decides to scale the size of the window you specifically requested...
	// Let's try to fix that.
	float monScaleX = 1.0f, monScaleY = 1.0f;
	
	// NOTE: Under wayland fractional scaling doesn't work and
	// glfwGetMonitorContentScale just returns integer values... fuck me! Can't
	// even fix the one issue I had because wayland devs are exceptionally
	// stupid people. They should really win an award for that... I'll let
	// people have the option to use a really bad hack around it.
#ifndef _WIN32
	int wayland_scale_fix = CMConfig_getIntegerWithDefault(gConfig, "wayland_scale_fix_mode", 2);
	
	if (wayland_scale_fix == 1) {
		// For normal people with non-fractional scaling...
		glfwGetMonitorContentScale(primary, &monScaleX, &monScaleY);
	}
	else if (wayland_scale_fix == 2) {
		GLFWwindow *tmp = glfwCreateWindow(100, 100, "We're creating this window because wayland sucks.", NULL, NULL);
		if (tmp) {
			int wx = 100, wy = 100;
			glfwGetFramebufferSize(tmp, &wx, &wy);
			monScaleX = ((float)wx / 100.0f);
			monScaleY = ((float)wy / 100.0f);
			glfwDestroyWindow(tmp);
		}
	}
#endif
	
	int monX = videoMode->width;
	int monY = videoMode->height;
	
	fprintf(stderr, "[CM] Monitor size = x=%d y=%d sx=%0.2f sy=%0.2f\n", monX, monY, monScaleX, monScaleY);
	
	// Get the effective XY and dont use a full screen monitor
	*x = ((float)CMConfig_getIntegerInRangeWithDefault(gConfig, "width", 480, monX, (0.75f * (float)monX))) / monScaleX;
	*y = ((float)CMConfig_getIntegerInRangeWithDefault(gConfig, "height", 360, monY, (0.75f * (float)monY))) / monScaleY;
	*fullScreenDisplay = NULL;
	CMWindow_fixXY(x, y);
	return 0;
}

#define GLFW_ERROR_CHECK(WHAT) { const char *msg; int code = glfwGetError(&msg); if (code != GLFW_NO_ERROR) { FatalError("GLFW error during %s: %s (code 0x%08x)", WHAT, msg, code); } }

CMWindow *CMWindow_create(const char *title, struct android_app *app) {
	CMWindow *self = malloc(sizeof *self);
	
	if (!self) {
		FatalError("Could not allocate memory for window");
		return NULL;
	}
	
	memset(self, 0, sizeof *self);
	self->app = app;
	
	int x, y;
	GLFWmonitor *fullScreenDisplay;
	int error = CMWindow_getConfig(&x, &y, &fullScreenDisplay);
	
	if (error) {
		FatalError("CMWindow_getConfig error %d\n", error);
		return NULL;
	}
	
	fprintf(stderr, "[CM] Window Config x=%d  y=%d  fullscreen monitor=<%p>", x, y, fullScreenDisplay);
	
	glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_ES_API);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
	glfwWindowHint(GLFW_RESIZABLE, 0);
	self->window = glfwCreateWindow(x, y, title, fullScreenDisplay, NULL);
	
	if (!self->window) {
		free(self);
		const char *msg;
		int code = glfwGetError(&msg);
		FatalError("Could not create GLFW window (code %d): %s", code, msg);
		return NULL;
	}
	
	glfwSetWindowUserPointer(self->window, self);
	glfwSetMouseButtonCallback(self->window, cm_process_mouse_button);
	glfwSetCursorPosCallback(self->window, cm_process_mouse_position);
	glfwSetWindowSizeCallback(self->window, cm_process_window_size_change);
	glfwSetWindowFocusCallback(self->window, cm_process_window_focus);
	glfwSetKeyCallback(self->window, cm_process_key);
	glfwMakeContextCurrent(self->window);
	
	GLFW_ERROR_CHECK("making context current");
	
	if (!gladLoadGLES2((GLADloadfunc) glfwGetProcAddress)) {
		glfwDestroyWindow(self->window);
		free(self);
		FatalError("Could not load OpenGL ES 2.0");
		return NULL;
	}
	
	glfwMakeContextCurrent(self->window);
	
	GLFW_ERROR_CHECK("making context current");
	
	return self;
}

void CMWindow_setWindowIcon(CMWindow *self, const char *path) {
	int x, y, n;
	unsigned char *data = stbi_load(path, &x, &y, &n, 4);
	
	if (!data) {
		Log("Window", "Could not load window icon at %s", path);
		return;
	}
	
	if (n != 4) {
		Log("Window", "Icon is not RGBA", path);
		free(data);
		return;
	}
	
	GLFWimage icon = {
		.width = x,
		.height = y,
		.pixels = data,
	};
	
	glfwSetWindowIcon(self->window, 1, &icon);
	
	free(data);
}

void CMWindow_setTitle(CMWindow *self, const char *title) {
	glfwSetWindowTitle(self->window, title);
}

float CMWindow_getX(CMWindow *self) {
	int size;
	glfwGetFramebufferSize(self->window, &size, NULL);
	return (float) size;
}

float CMWindow_getY(CMWindow *self) {
	int size;
	glfwGetFramebufferSize(self->window, NULL, &size);
	return (float) size;
}

void CMWindow_makeContextCurrent(CMWindow *self) {
	glfwMakeContextCurrent(self->window);
}

void CMWindow_swapBuffers(CMWindow *self) {
	glfwMakeContextCurrent(self->window);
	glfwSwapBuffers(self->window);
}

int CMWindow_shouldClose(CMWindow *self) {
	return glfwWindowShouldClose(self->window);
}

void CMWindow_pollEvents(void) {
	glfwPollEvents();
}

void CMWindow_destroy(CMWindow *self) {
	if (self->window) {
		glfwDestroyWindow(self->window);
	}
	
	free(self);
}
