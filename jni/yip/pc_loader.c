/**
 * This does the same job as loader.c, but is for the PC version of the loader.
 * It simpily has too many differences to make them the same file.
 * 
 * -----------------------------------------------------------------------------
 * 
 * This file is part of KnShim. Copyright (c) 2025 - 2026 Knot126.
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
#include <dirent.h>
#include "module.h"

#define LEAF_IMPLEMENTATION
#include "extern/leaf.h"
#undef LEAF_IMPLEMENTATION

#include "util.h"
#include "arch.h"
#include "loader.h"
#include "args.h"
#include "yiploader_internal.h"

/* Shim-wide globals. They are kept here since they are used here most. */
struct android_app *gApp;
Leaf *gLeaf;
char *gBasePath;
char *gGameName;
Module *gCompatibilityModuleHandle;
YipLoader_LinearAllocator gPreSegmentAllocator;
YipLoader_LinearAllocator gPostSegmentAllocator;

void *gBasePointer;

/* Early init, init, and release */
const char *YipLoader_EarlyInit(void) {
	/**
	 * Initialise some core stuff the shim needs. This happens *before* Smash
	 * Hit is loaded.
	 */
	
	gBasePath = gArgs->base_path;
	
	return NULL;
}

const char *YipLoader_Init(void) {
	atexit(&YipLoader_Release);
	return NULL;
}

void YipLoader_Release(void) {
	LeafFree(gLeaf);
}

/* Game loading */
char *YipLoader_FindGameObject_SearchDir(const char *dir_part) {
	DIR *directory = opendir(dir_part);
	
	if (!directory) {
		return NULL;
	}
	
	struct dirent *ent;
	
	while (true) {
		ent = readdir(directory);
		
		if (ent == NULL) {
			break;
		}
		else if (!strcmp(ent->d_name, "libYipLoader.so") || !strcmp(ent->d_name, "..") || !strcmp(ent->d_name, ".")) {
			ent = NULL;
		}
		else {
			break;
		}
	}
	
	if (!ent) {
		closedir(directory);
		return NULL;
	}
	
	char lib_path[strlen(dir_part) + strlen(ent->d_name) + 1];
	strcpy(lib_path, dir_part);
	strcat(lib_path, ent->d_name);
	
	closedir(directory);
	
	return strdup(lib_path);
}

char *YipLoader_FindGameObject(void) {
	// Try to find x86 library in the regular libs folder
	const char *middle = "/lib/" KN_ARCH_STRING "/";
	char dir_part[strlen(gBasePath) + strlen(middle) + 1];
	strcpy(dir_part, gBasePath);
	strcat(dir_part, middle);
	char *lib_path = YipLoader_FindGameObject_SearchDir(dir_part);
	
	if (lib_path) {
		return lib_path;
	}
	
	// Try to find x86 library in the Android YipLoader location
	middle = "/assets/native/" KN_ARCH_STRING "/";
	char andr_dir_part[strlen(gBasePath) + strlen(middle) + 1];
	strcpy(andr_dir_part, gBasePath);
	strcat(andr_dir_part, middle);
	return YipLoader_FindGameObject_SearchDir(andr_dir_part);
}

// Because the main use of the pre and post segments is for trampolines, which
// are generally shorter on 32-bit arches, we specify less pre and post space
// for them than 64-bit arches.
#if defined(__arm__) || defined(__i386__)
#define YIP_PRE_SPACE (32 * 1024) // 32 KiB
#define YIP_POST_SPACE (16 * 1024) // 16 KiB
#else
#define YIP_PRE_SPACE (64 * 1024) // 64 KiB
#define YIP_POST_SPACE (16 * 1024) // 16 KiB
#endif

#if defined(__aarch64__)
#define DFL_MODULE_ARCH "ARM64"
#elif defined(__i386__)
#define DFL_MODULE_ARCH "32"
#endif

#ifndef _WIN32
#define DFL_MODULE_NAME "./libCompat" DFL_MODULE_ARCH ".so"
#else
#define DFL_MODULE_NAME "Compat" DFL_MODULE_ARCH ".dll"
#endif

const char *YipLoader_LoadCompatibilityModule(void) {
	/**
	 * The compatibility module is library native to the platform that provides
	 * most of the actual compatibility layer. It provides hooks for functions
	 * in the game (which unlike normal mods, run before the binary is even
	 * initialised) and a custom symbol lookup function.
	 */
	
	gCompatibilityModuleHandle = YipLoader_Module_Load(gArgs->csm_path ? gArgs->csm_path : DFL_MODULE_NAME);
	
	if (!gCompatibilityModuleHandle) {
		YipLoader_FatalError("Compatibility module failed to load. %s", YipLoader_Module_GetLastError());
	}
	
	gLeaf->dl_open = (LeafDlopenFunction) YipLoader_Module_FindSymbol(gCompatibilityModuleHandle, "cm_library_open");
	gLeaf->dl_sym = (LeafDlsymFunction) YipLoader_Module_FindSymbol(gCompatibilityModuleHandle, "cm_library_lookup");
	gLeaf->dl_close = (LeafDlcloseFunction) YipLoader_Module_FindSymbol(gCompatibilityModuleHandle, "cm_library_close");
	
	if (!gLeaf->dl_open || !gLeaf->dl_sym || !gLeaf->dl_close) {
		YipLoader_FatalError("The compatibility module is missing the cm_library_open, cm_library_lookup, and/or cm_library_close function. Make sure the compatiblity module is actually a compatibility module.");
	}
	
	YipCsmInitFunc cm_init = (YipCsmInitFunc) YipLoader_Module_FindSymbol(gCompatibilityModuleHandle, "cm_init");
	
	if (cm_init) {
		void YipLoader_FillFunctionPointers(Module *mod);
		YipLoader_FillFunctionPointers(gCompatibilityModuleHandle);
		
		YipCsmInit csm_init_info = {
			.app = NULL,
			.base_path = gBasePath,
			.csm_argc = gArgs->csm_argc,
			.csm_argv = gArgs->csm_argv,
		};
		
		int status = cm_init(&csm_init_info);
		
		if (status) {
			YipLoader_FatalError("The compatibility module failed to initialise (cm_init returned %d)", status);
		}
		
		if (!csm_init_info.app) {
			YipLoader_FatalError("The compatibility module failed to set the android_app struct to something valid!");
		}
		
		gApp = csm_init_info.app;
	}
	else {
		YipLoader_FatalError("The compatibility module is missing the cm_init function. Make sure the compatiblity module is actually a compatibility module.");
	}
	
	return NULL;
}

const char *YipLoader_InstallCompatibilityHooks(void) {
	/**
	 * Install hooks provided by the compatibility module before the ELF is
	 * initted.
	 */
	
	const char * const *cm_detours = YipLoader_Module_FindSymbol(gCompatibilityModuleHandle, "cm_detours");
	
	if (cm_detours) {
		for (size_t i = 0; cm_detours[i] != NULL; i++) {
			void *func = YipLoader_Module_FindSymbol(gCompatibilityModuleHandle, cm_detours[i]);
			
			if (func) {
				if (!YipHookFunction(cm_detours[i], func, true)) {
					LogE("Failed to hook %s", cm_detours[i]);
				}
			}
		}
	}
	else {
		LogW("No compatibility detours are present");
	}
	
	const char * const *cm_pointers = YipLoader_Module_FindSymbol(gCompatibilityModuleHandle, "cm_pointers");
	
	if (cm_pointers) {
		for (size_t i = 0; cm_pointers[i] != NULL; i++) {
			void **ptr = YipLoader_Module_FindSymbol(gCompatibilityModuleHandle, cm_pointers[i]);
			
			if (ptr) {
				void *symbol = YipLookupSymbol(cm_pointers[i]);
				
				if (!symbol) {
					LogE("Pointer for %s cannot be filled: symbol not found in game", cm_pointers[i]);
				}
				else {
					*ptr = symbol;
				}
			}
			else {
				LogE("Pointer for %s cannot be filled: pointer not present in module", cm_pointers[i]);
			}
		}
	}
	
	return NULL;
}

const char *YipLoader_LoadGame(void) {
	/**
	 * Find and load the game and mods
	 */
	
	const char *error;
	
	// Create an instance of Leaf for loading the main binary
	LeafParams params = {
		.pre_extra_size = YIP_PRE_SPACE,
		.post_extra_size = YIP_POST_SPACE,
		.flags = LEAF_DONT_INIT,
	};
	
	gLeaf = LeafInit(&params);
	
	if (!gLeaf) {
		YipLoader_FatalError("Leaf initialisation failed");
	}
	
	char *so_path = YipLoader_FindGameObject();
	
	if (!so_path) {
		YipLoader_FatalError("Could not find any shared object for the current archiecture");
	}
	
	LogI("Found game object: %s", so_path);
	
	error = YipLoader_LoadCompatibilityModule();
	
	if (error) {
		return error;
	}
	
	error = LeafLoadFromFile(gLeaf, so_path);
	
	if (error) {
		YipLoader_FatalError("Loading %s failed: %s", so_path, error);
	}
	
	LogI("Loaded object from file: %s", so_path);
	
	YipLoader_InstallCompatibilityHooks();
	LeafDoInit(gLeaf);
	
	free(so_path);
	
	gBasePointer = LeafGetSegment(gLeaf, 0, NULL);
	
	return NULL;
}

const char *YipLoader_PostLoadGame(void) {
	// Setup linear allocators for pre and post segments
	size_t pre_size;
	void *pre = LeafGetSegment(gLeaf, LEAF_EXTRA_PRE, &pre_size);
	YipLoader_LinearAllocator_Init(&gPreSegmentAllocator, pre, pre_size, true);
	
	size_t post_size;
	void *post = LeafGetSegment(gLeaf, LEAF_EXTRA_POST, &post_size);
	YipLoader_LinearAllocator_Init(&gPostSegmentAllocator, post, post_size, false);
	
	return NULL;
}
