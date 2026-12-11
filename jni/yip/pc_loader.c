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
#include <dlfcn.h>
#include <string.h>
#include <stdlib.h>

#define LEAF_IMPLEMENTATION
#include "extern/leaf.h"
#undef LEAF_IMPLEMENTATION

#include "util.h"
#include "arch.h"
#include "loader.h"
#include "yiploader.h"

#ifdef ANDROID
#include "jnistuff.h"
#include "apkiter.h"
#endif

/* Shim-wide globals. They are kept here since they are used here most. */
struct android_app *gApp;
Leaf *gLeaf;
char *gGameName;
YipLoader_LinearAllocator gPreSegmentAllocator;
YipLoader_LinearAllocator gPostSegmentAllocator;

/* Early init, init, and release */
const char *YipLoader_EarlyInit(void) {
	/**
	 * Initialise some core stuff the shim needs. This happens *before* Smash
	 * Hit is loaded.
	 */
	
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
// TODO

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

const char *YipLoader_LoadGame(void) {
	/**
	 * Find and load the main game binary
	 */
	
	// Create an instance of Leaf for loading the main binary
	LeafParams params = {
		.pre_extra_size = YIP_PRE_SPACE,
		.post_extra_size = YIP_POST_SPACE,
	};
	
	gLeaf = LeafInit(&params);
	
	if (!gLeaf) {
		return "Leaf init failed";
	}
	
	// Find shared object path for this game
	char *so_path = NULL; //YipLoader_FindGameObject();
	
	if (!so_path) {
		return "Could not find any shared object for the current archiecture";
	}
	
	LogI("Found game object: %s", so_path);
	
	// Find name of game
	gGameName = NULL;//YipLoader_NameOfGameFromObjectPath(so_path);
	
	if (!gGameName) {
		return "Could not parse game name from object path";
	}
	
	LogI("Found game name: %s", gGameName);
	
	// Load the contents of the game's library
	const void *data;
	size_t length;
// 	AAsset *asset = NULL;//YipLoader_LoadMainSharedObject(so_path, &data, &length);
// 	
// 	if (!asset) {
// 		return "Failed to load game shared object from shim native dir";
// 	}
	
	// Load from the buffer we just read
	const char *error = LeafLoadFromBuffer(gLeaf, (void *) data, length);
	
	if (error) {
		LogF("Leaf loading elf failed: %s", error);
		return "Leaf loading elf failed";
	}
	
	// Close asset handle, its not needed anymore
	// AAsset_close(asset);
	free(so_path);
	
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

const char *YipLoader_LoadMods(void) {
	return NULL;
}
