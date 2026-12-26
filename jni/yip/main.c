/**
 * Main entry point to the loader.
 * 
 * -----------------------------------------------------------------------------
 * 
 * This file is part of YipLoader. Copyright (c) 2024 - 2026 Knot126.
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
#include "mods.h"

typedef void (*AndroidMainFunc)(struct android_app *app) __attribute__((sysv_abi));

void android_main(struct android_app *app) {
	const char *status;
	
#ifdef ANDROID
	app_dummy();
	
	// Set gApp to android app structure. If we're not on Android, this will be
	// set later by the CSM.
	gApp = app;
#else
	printf("======================\n");
	printf("YipLoader starting up!\n");
	printf("======================\n");
#endif
	
	// Early shim init
	status = YipLoader_EarlyInit();
	
	if (status) {
		YipLoader_FatalError(status);
	}
	
	// Load game
	status = YipLoader_LoadGame();
	
	if (status) {
		YipLoader_FatalError(status);
	}
	
	// Post load game
	status = YipLoader_PostLoadGame();
	
	if (status) {
		YipLoader_FatalError(status);
	}
	
	// Load mods + later shim init
	status = YipLoader_LoadMods();
	
	if (status) {
		YipLoader_FatalError(status);
	}
	
	// Get main func and call
	AndroidMainFunc func = (AndroidMainFunc) LeafSymbolAddr(gLeaf, "android_main");
	
	if (!func) {
		YipLoader_FatalError("Could not find symbol android_main");
	}
	
	func(gApp);
}

#ifndef ANDROID
#include "args.h"
#include "debug.h"

int main(int argc, const char *argv[]) {
	YipLoader_SetupDebug();
	
	YipLoader_ParseArguments(argc, argv);
	
	android_main(NULL);
	
	return 0;
}
#endif
