/**
 * Various utility functions that don't belong elsewhere.
 * 
 * -----------------------------------------------------------------------------
 * 
 * This file is part of KnShim. Copyright (c) 2024 - 2026 Knot126.
 * 
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 * 
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 * 
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "log.h"

#ifdef _WIN32
	#define WIN32_LEAN_AND_MEAN
	#include <windows.h>
#endif

#ifdef ANDROID

#include <dlfcn.h>

#include "util.h"

extern void *gLibAndroid;

#define LOAD_LIBANDROID_FUNC(RET, NAME, SIG) RET (*NAME)SIG = dlsym(gLibAndroid, #NAME);

int YipLoader_GetDeviceSDK(void) {
	/**
	 * Get the SDK level of the device this app is running on. If less than 24,
	 * this returns -1.
	 */
	
	LOAD_LIBANDROID_FUNC(int, android_get_device_api_level, (void));
	
	if (android_get_device_api_level) {
		return android_get_device_api_level();
	}
	else {
		return -1;
	}
}

int YipLoader_GetAppSDK(void) {
	/**
	 * Get the target SDK of the currently running app. This may return -1 if
	 * the system is running target SDK less than 24.
	 */
	
	LOAD_LIBANDROID_FUNC(int, android_get_application_target_sdk_version, (void));
	
	if (android_get_application_target_sdk_version) {
		return android_get_application_target_sdk_version();
	}
	else {
		return -1;
	}
}

#else

int YipLoader_GetDeviceSDK(void) {
	/**
	 * Get the SDK level of the device this app is running on. If less than 24,
	 * this returns -1.
	 */
	
	return -1;
}

int YipLoader_GetAppSDK(void) {
	/**
	 * Get the target SDK of the currently running app. This may return -1 if
	 * the system is running target SDK less than 24.
	 */
	
	return -1;
}

#endif

// If possible, we dynamically load SDL to show a dialogue, otherwise we just
// log to console.
#ifdef __linux__
#include <dlfcn.h>

typedef uint32_t SDL_MessageBoxFlags;
#define SDL_MESSAGEBOX_ERROR                    0x00000010u
typedef bool (*SDL_ShowSimpleMessageBoxFunc)(SDL_MessageBoxFlags flags, const char *title, const char *message, void *window);

void YipLoader_TryToShowDialougeBoxOnLinux(const char *message) {
	SDL_ShowSimpleMessageBoxFunc SDL_ShowSimpleMessageBox;
	
	void *sdl3 = dlopen("libSDL3.so", RTLD_NOW | RTLD_LOCAL);
	
	if (sdl3) {
		SDL_ShowSimpleMessageBox = (SDL_ShowSimpleMessageBoxFunc) dlsym(sdl3, "SDL_ShowSimpleMessageBox");
		
		if (SDL_ShowSimpleMessageBox) {
			SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "RipLoader", message, NULL);
		}
		
		dlclose(sdl3);
	}
}
#endif

#define MAX_FATAL_ERROR_MESSAGE_SIZE 2048

void YipLoader_FatalError(const char *format, ...) {
	char fatal_error_buf[MAX_FATAL_ERROR_MESSAGE_SIZE];
	va_list args;
	va_start(args, format);
	vsnprintf(fatal_error_buf, MAX_FATAL_ERROR_MESSAGE_SIZE, format, args);
	va_end(args);
	
#ifdef _WIN32
	MessageBoxExA(NULL, fatal_error_buf, "RipLoader", MB_OK | MB_ICONERROR, 0);
#else
	YipLoader_TryToShowDialougeBoxOnLinux(fatal_error_buf);
	printf("[YipLoader Fatal Error] %s\n", fatal_error_buf);
#endif
	
	exit(EXIT_FAILURE);
}
