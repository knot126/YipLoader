/**
 * Handle loading the mods (using the system loader)
 * 
 * -----------------------------------------------------------------------------
 * 
 * This file is part of YipLoader. Copyright (c) 2025 - 2026 Knot126.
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

#include "mods.h"

#include "log.h"
#include "loader.h" // We need global state from here, unfortunately.
#include "util.h"
#include "module.h"
#include "arch.h"
#include "yiploader_internal.h"

#include <stdlib.h>
#include <string.h>

static YipModInfo **mods; // Array of pointers to mod info structures
static size_t mods_count; // Number of loaded mods

// Interface that needs to be implemented per platform for the otherwise generic
// mod loading code to work
// 
// The path/name of a mod should be useable with YipLoader_Module_Load

typedef void (*YipModIterationCallback)(void *context, const char *name);
void YipLoader_IterateMods(void *context, YipModIterationCallback callback);

#ifdef ANDROID

#include "apkiter.h"
#include "jnistuff.h"

typedef struct YipAndroidModIterationContext {
	void *genericContext;
	YipModIterationCallback callback;
} YipAndroidModIterationContext;

static int YipLoader_ZIPFileNameIterationCallback(YipAndroidModIterationContext *context, const char *name) {
	// Check if this is a mod
	if (strncmp(name, "lib/" KN_ARCH_STRING "/lib", strlen("lib/" KN_ARCH_STRING "/lib"))) {
		return 1;
	}
	
	char suffix[128];
	snprintf(suffix, 128, ".%s.so", gGameName);
	
	if (strlen(name) < strlen(suffix) || strcmp(name + strlen(name) - strlen(suffix), suffix)) {
		LogI("Excluding possible mod %s: not named like a module (missing '%s')", name, suffix);
		return 1;
	}
	
	// skip the "lib/" KN_ARCH_STRING "/" bit
	name += 4 + strlen(KN_ARCH_STRING) + 1;
	
	// Call the generic "mod name found" callback
	context->callback(context->genericContext, name);
	
	return 1;
}

void YipLoader_IterateMods(void *context, YipModIterationCallback callback) {
	YipAndroidModIterationContext ctx = {
		.genericContext = context,
		.callback = callback,
	};
	
	gPackageCodePath = YipLoader_GetPackageCodePath();
	
	if (gPackageCodePath) {
		LogI("Found package code path: %s", gPackageCodePath);
	}
	else {
		YipLoader_FatalError("Could not get path to APK on device");
	}
	
	int error = YipLoader_ForEachZIPFileEntry(gPackageCodePath, &ctx, (void *) YipLoader_ZIPFileNameIterationCallback);
	
	if (error) {
		YipLoader_FatalError("Failed to list mods for loading (error %d)", error);
	}
}

#else

#include <sys/stat.h>
#include <dirent.h>

#ifdef _WIN32
#define mkdir(PATH, MODE) mkdir(PATH)
#define LIB_EXT ".dll"
#else
#define LIB_EXT ".so"
#endif

static bool endsWith(const char *str, const char *test) {
	size_t str_len = strlen(str);
	size_t test_len = strlen(test);
	
	if (str_len < test_len) {
		return false;
	}
	
	return !strcmp(str + str_len - test_len, test);
}

void YipLoader_IterateMods(void *context, YipModIterationCallback callback) {
	char mod_directory[strlen(gBasePath) + strlen("/mods/" KN_ARCH_STRING) + 1];
	strcpy(mod_directory, gBasePath);
	strcat(mod_directory, "/mods");
	
	// Make sure the mod dir exists
	mkdir(mod_directory, 0777);
	strcat(mod_directory, "/" KN_ARCH_STRING);
	mkdir(mod_directory, 0777);
	
	DIR *moddir = opendir(mod_directory);
	
	if (!moddir) {
		YipLoader_FatalError("Failed to open mod directory for listing");
	}
	
	struct dirent *file;
	
	while ((file = readdir(moddir))) {
		if (endsWith(file->d_name, LIB_EXT)) {
			char mod_path[strlen(mod_directory) + 1 + strlen(file->d_name) + 1];
			strcpy(mod_path, mod_directory);
			strcat(mod_path, "/");
			strcat(mod_path, file->d_name);
			
			callback(context, mod_path);
		}
	}
	
	closedir(moddir);
}

#endif

void YipLoader_CountMods_Iter(size_t *counter, const char *name) {
	*counter += 1;
}

size_t YipLoader_CountMods(void) {
	/**
	 * Count the number of mods in the mods directory.
	 */
	
	size_t count = 0;
	YipLoader_IterateMods(&count, (YipModIterationCallback) YipLoader_CountMods_Iter);
	return count;
}

typedef struct {
	size_t current_index;
} ModLoadingContext;

void YipLoader_LoadMods_Iter(ModLoadingContext *self, const char *name) {
	/**
	 * Link in the mods, get their info and fill in their function pointers.
	 */
	
	if (self->current_index >= mods_count) {
		YipLoader_FatalError("The number of mods increased between the time of checking the number of mods to load and starting to load them. Not continuing for security reasons.");
	}
	
	Module *mod = YipLoader_Module_Load(name);
	
	if (!mod) {
		YipLoader_FatalError("Could not load %s: %s", name, YipLoader_Module_GetLastError());
	}
	
	YipModInfo *info = YipLoader_Module_FindSymbol(mod, "mod_info");
	
	if (!info) {
		YipLoader_FatalError("Could not find mod info for %s", name);
	}
	
	// fill in function pointers
	void YipLoader_FillFunctionPointers(Module *mod);
	YipLoader_FillFunctionPointers(mod);
	
	info->handle = mod;
	mods[self->current_index] = info;
	self->current_index++;
}

void YipLoader_InitMods(void) {
	/**
	 * Call the mod_init function for all loaded mods
	 */
	
	for (size_t i = 0; i < mods_count; i++) {
		Module *mod = mods[i]->handle;
		
		YipModInitFunc mod_init = (YipModInitFunc) YipLoader_Module_FindSymbol(mod, "mod_init");
		
		if (mod_init) {
			YipModInit *init_info = malloc(sizeof *init_info);
			
			if (!init_info) {
				YipLoader_FatalError("Could not allocate memory for mod init info");
			}
			
			init_info->app = gApp;
			init_info->leaf = gLeaf;
			init_info->loader_version = 2;
			init_info->flags = 0;
			
			int status = mod_init(init_info);
			
			if (status) {
				YipLoader_FatalError("Initialising mod at index %zu failed: error code %s", i, status);
			}
		}
	}
}

const char *YipLoader_LoadMods(void) {
	// Get the number of mods
	mods_count = YipLoader_CountMods();
	
	LogI("Loading %zx mods", mods_count);
	
	// Allocate a buffer large enough to hold the mod pointers
	mods = malloc(mods_count * sizeof *mods);
	
	if (!mods) {
		YipLoader_FatalError("Could not allocate memory for a list of all mods. The system is probably out of resources, or there are too many mods.");
	}
	
	// Load the mod SO/DLLs
	ModLoadingContext mlc = {
		.current_index = 0,
	};
	
	YipLoader_IterateMods(&mlc, (YipModIterationCallback) YipLoader_LoadMods_Iter);
	
	if (mlc.current_index != mods_count) {
		YipLoader_FatalError("The number of mods decreased between the time of checking the number of mods to load and starting to load them. Not continuing for security reasons.");
	}
	
	// TODO: Reimplement mod loading order
	
	YipLoader_InitMods();
	
	return NULL;
}
