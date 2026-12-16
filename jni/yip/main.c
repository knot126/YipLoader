/**
 * Shit file
 * 
 * -----------------------------------------------------------------------------
 * 
 * This file is part of KnShim. Copyright (c) 2024 - 2025 Knot126.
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

#include "platform.h"
#include <string.h>
#include <stdlib.h>

#include "util.h"
#include "arch.h"
#include "loader.h"

typedef void (*AndroidMainFunc)(struct android_app *app) __attribute__((sysv_abi));

void android_main(struct android_app *app) {
	const char *status;
	
	// Set gApp to android app structure
	gApp = app;
	
	// Early shim init
	status = YipLoader_EarlyInit();
	
	if (status) {
		LogF("Early init failed: %s", status);
		abort();
	}
	
	// LogI("YipLoader (on %s); App SDK %d, Device SDK %d", SHIM_VERSION, KN_ARCH_STRING, YipLoader_GetAppSDK(), YipLoader_GetDeviceSDK());
	
	// Load game
	status = YipLoader_LoadGame();
	
	if (status) {
		LogF("Loading game failed: %s", status);
		abort();
	}
	
	// Post load game
	status = YipLoader_PostLoadGame();
	
	if (status) {
		LogF("Post load game setup failed: %s", status);
		abort();
	}
	
	// Load mods + later shim init
	status = YipLoader_LoadMods();
	
	if (status) {
		LogF("Failed to load mods: %s", status);
		abort();
	}
	
	// Get main func and call
	AndroidMainFunc func = LeafSymbolAddr(gLeaf, "android_main");
	
	if (!func) {
		LogF("Could not find android_main()!!!");
		abort();
	}
	
	func(app);
}

#ifndef ANDROID
#ifdef __linux__
#include <linux/limits.h>
#endif

#ifdef _WIN32
#include <conio.h>
#include <direct.h>
#endif

static char *get_real_path(const char *path) {
#ifndef _WIN32
	char out[PATH_MAX];
	return strdup(realpath(path, out));
#else
	return _fullpath(NULL, path, 0x1000);
#endif
}

int main(int argc, const char *argv[]) {
	if (argc < 2) {
		LogF("First argument should be path to extracted APK");
		return 1;
	}
	
	gBasePath = get_real_path(argv[1]);
	
	struct android_app *app = malloc(sizeof *app);
	
	if (!app) {
		LogF("Could not initialise struct android_app");
		return 1;
	}
	
	android_main(app);
	
	return 0;
}
#endif
