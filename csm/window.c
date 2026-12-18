/**
 * Stuff for managing the window and OpenGL
 */

#include "window.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"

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

CMWindow *CMWindow_create(int x, int y, const char *fallbackTitle, struct android_app *app) {
	CMWindow *self = malloc(sizeof *self);
	
	if (!self) {
		fprintf(stderr, "[CM] Could not allocate memory for window\n");
		return NULL;
	}
	
	memset(self, 0, sizeof *self);
	self->app = app;
	
	glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_ES_API);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
	glfwWindowHint(GLFW_RESIZABLE, 0);
	self->window = glfwCreateWindow(x, y, fallbackTitle, NULL, NULL);
	
	if (!self->window) {
		free(self);
		fprintf(stderr, "[CM] Could not create glfw window\n");
		return NULL;
	}
	
	glfwSetWindowUserPointer(self->window, self);
	glfwSetMouseButtonCallback(self->window, cm_process_mouse_button);
	glfwSetCursorPosCallback(self->window, cm_process_mouse_position);
	glfwSetWindowSizeCallback(self->window, cm_process_window_size_change);
	glfwSetWindowFocusCallback(self->window, cm_process_window_focus);
	glfwMakeContextCurrent(self->window);
	
	if (!gladLoadGLES2((GLADloadfunc) glfwGetProcAddress)) {
		glfwDestroyWindow(self->window);
		free(self);
		fprintf(stderr, "[CM] Could not load GLESv2\n");
		return NULL;
	}
	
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
