/**
 * Implementations of YipLoader features provided for mods to use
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

/// WARNING: Due to zome bizzare compiler bug with GCC 16, or maybe some really
/// nieche thing, this needs to be placed here to compile in mingw.
/// @section leaf_detours_setup
#define LEAF_DETOURS_IMPLEMENTATION
#include "extern/leaf_detours.h"
/// end of that

#include "loader.h"
#include "util.h"
#include "module.h"
#include "yiploader_internal.h"

/// @section leafhook_setup
#ifdef ANDROID // LeafHook is deprecated and only used on Android

#if defined(__ARM_ARCH_7A__)
#define LH_AARCH32
#define LH_HOOK_SIZE 12
#elif defined(__aarch64__)
#define LH_AARCH64
#define LH_HOOK_SIZE 16
#else
#define LH_HOOK_SIZE (-1)
#endif

#define LEAFHOOK_IMPLEMENTATION
#include "extern/leafhook.h"

#endif
/// end of that

void *YipLookupSymbol(const char *symbol) {
	/**
	 * Get the address of a symbol in the main game binary.
	 */
	
	return LeafSymbolAddr(gLeaf, symbol);
}

#ifdef ANDROID
LHHooker *gHookingContext;

static bool YipLoader_HookInit(void) {
	gHookingContext = LHHookerCreate();
	
	return !!gHookingContext;
}

#define ENSURE_HOOKING_CONTEXT() if (!gHookingContext) {\
		if (!YipLoader_HookInit()) {\
			LogE("Could not start LeafHook library");\
			return NULL;\
		}\
	}

static void *YipHookFunction_LeafHookImpl(void *function, size_t function_size, void *hook) {
	/**
	 * Hook a function using Leaf Hook. This assumes the function is not being
	 * replaced entirely since we use Detours for that now.
	 */
	
	// We can't hook small functions for now.
	if (function_size < LH_HOOK_SIZE) {
		return NULL;
	}
	
	ENSURE_HOOKING_CONTEXT();
	
	void *orig = function;
	
	if (LHHookerHookFunction(gHookingContext, function, hook, &orig)) {
		return orig;
	}
	
	return NULL;
}
#endif

static void *YipReplaceFunction_DetoursImpl(void *function, size_t function_size, void *hook) {
	/**
	 * Replace a function with another using Leaf Detours.
	 */
	
	LeafDetourAlloc alloc_info = {
		.context = &gPreSegmentAllocator,
		.func = (LeafDetourNearBlockFunction) YipLoader_LinearAllocator_Alloc,
	};
	
	LeafDetour discarded;
	
	if (LeafDetourCreateEx(&discarded, function, function_size, hook, 0, &alloc_info)) {
		return NULL;
	}
	else {
		return function;
	}
}

void *YipHookFunction(const char *symbol, void *hook, bool replace) {
	/**
	 * Hook a function given the symbol name, the hook to use, and weather or
	 * not to replace the function entirely or to return a pointer to the
	 * original.
	 * 
	 * If replace is false, then the original function pointer is returned on
	 * success. If replace is true, then the address of the symbol is returned
	 * on success. If the function fails, it always returns NULL.
	 */
	
	LeafSym *sym_info = LeafSymbolInfo(gLeaf, symbol);
	
	if (!sym_info) {
		return NULL;
	}
	
	if (replace) {
		return YipReplaceFunction_DetoursImpl((void *) sym_info->st_value, sym_info->st_size, hook);
	}
	else {
#ifdef ANDROID
		return YipHookFunction_LeafHookImpl((void *) sym_info->st_value, sym_info->st_size, hook);
#else
		LogW("Failed to hook function '%s': this type of hook is not supported on this arch", symbol);
#endif
	}
	
	return NULL;
}

void *YipHookFunctionAt(size_t vaddr, void *hook, bool replace) {
	/**
	 * Hook a function given its base address, the hook to use, and weather or
	 * not to replace the function entirely or to return a pointer to the
	 * original.
	 * 
	 * In almost all cases, you should be using YipHookFunction as it's far more
	 * version agonostic.
	 * 
	 * If replace is false, then the original function pointer is returned on
	 * success. If replace is true, then the address of the symbol is returned
	 * on success. If the function fails, it always returns NULL.
	 */
	
	void *function = LeafGetRealAddr(gLeaf, vaddr);
	
	if (replace) {
		return YipReplaceFunction_DetoursImpl(function, 0xffffff, hook);
	}
	else {
#ifdef ANDROID
		return YipHookFunction_LeafHookImpl(function, 0xffffff, hook);
#else
		LogW("Failed to hook function at <game>+0x%x: this type of hook is not supported on this arch", vaddr);
#endif
	}
	
	return NULL;
}

void *YipHookFunctionPointer(void *funcptr, void *hook, bool replace) {
	/**
	 * Hook a function given a pointer to the function directly.
	 */
	
	if (replace) {
		return YipReplaceFunction_DetoursImpl(funcptr, 0xffffff, hook);
	}
	else {
#ifdef ANDROID
		return YipHookFunction_LeafHookImpl(funcptr, 0xffffff, hook);
#else
		LogW("Failed to hook function at <%p>: this type of hook is not supported on this arch", funcptr);
#endif
	}
	
	return NULL;
}

bool YipDetourFunction(YipDetour *self, const char *symbol, void *detour) {
	LeafSym *info = LeafSymbolInfo(gLeaf, symbol);
	
	if (!info) {
		return false;
	}
	
	return YipDetourFunctionPointer(self, (void *) info->st_value, info->st_size, detour);
}

bool YipDetourFunctionAt(YipDetour *self, size_t vaddr, size_t funcsize, void *detour) {
	void *function = LeafGetRealAddr(gLeaf, vaddr);
	
	if (!function) {
		return false;
	}
	
	return YipDetourFunctionPointer(self, function, funcsize, detour);
}

bool YipDetourFunctionPointer(YipDetour *self, void *funcptr, size_t funcsize, void *detour) {
	LeafDetourAlloc lda = {
		.context = &gPreSegmentAllocator,
		.func = (LeafDetourNearBlockFunction) YipLoader_LinearAllocator_Alloc,
	};
	
	return LeafDetourCreateEx(self, funcptr, funcsize, detour, 0, &lda) == LEAF_DETOUR_SUCCESS;
}

void YipDetourSwap(YipDetour *self) {
	LeafDetourSwap(self);
}

void *YipHookPLT(const char *symbol, void *hook) {
	/**
	 * Hook a PLT entry. This can be used to hook imported functions (those not
	 * in the lib itself) very effectively.
	 */
	
	return LeafHookPLT(gLeaf, symbol, hook);
}

bool YipPatch(size_t vaddr, YipBuffer buffer) {
	/**
	 * Patch the bytes starting at the virtual address vaddr by replacing them
	 * with the bytes from the given `buffer`.
	 */
	
	return YipPatchv2(vaddr, buffer, NULL);
}

bool YipPatchv2(size_t vaddr, YipBuffer buffer, YipBuffer *original) {
	/**
	 * Patch the bytes starting at the virtual address vaddr by replacing them
	 * with the bytes from the given `buffer`. If original is not NULL, then
	 * a copy of the original bytes is put into a malloc()'d buffer (which must
	 * be freed by the user).
	 */
	
	char *addr = LeafGetRealAddr(gLeaf, vaddr);
	
	if (!addr) {
		return false;
	}
	
	if (original) {
		original->size = buffer.size;
		original->data = malloc(buffer.size);
		
		if (!original->data) {
			return false;
		}
		
		memcpy(original->data, addr, buffer.size);
	}
	
	memcpy(addr, buffer.data, buffer.size);
	
	return true;
}

void *YipAllocate(YipMemoryRegion region, size_t size) {
	/**
	 * Allocate memory from a special area. Currently, this supports allocating
	 * from Leaf's extra segments.
	 */
	
	switch (region) {
		case YIP_MEMORY_REGION_PRE_SEGMENT: {
			return YipLoader_LinearAllocator_Alloc(&gPreSegmentAllocator, NULL, size);
		}
		case YIP_MEMORY_REGION_POST_SEGMENT: {
			return YipLoader_LinearAllocator_Alloc(&gPostSegmentAllocator, NULL, size);
		}
		default: {
			return NULL;
		}
	}
}

#define FILL(SYM) { \
	size_t *ptr = YipLoader_Module_FindSymbol(mod, #SYM); \
	if (ptr) { \
		*ptr = (size_t) (void *) SYM; \
	} \
	else { \
		LogW("Couldn't load symbol %s (at <%p>) into mod's function table: %s", #SYM, &SYM, YipLoader_Module_GetLastError()); \
	} \
}

void YipLoader_FillFunctionPointers(Module *mod) {
	FILL(YipLookupSymbol);
	FILL(YipHookFunction);
	FILL(YipHookFunctionAt);
	FILL(YipHookFunctionPointer);
	FILL(YipDetourFunction);
	FILL(YipDetourFunctionAt);
	FILL(YipDetourFunctionPointer);
	FILL(YipDetourSwap);
	FILL(YipHookPLT);
	FILL(YipPatch);
	FILL(YipPatchv2);
	FILL(YipAllocate);
	
	FILL(LeafSymbolAddr);
	FILL(LeafSymbolInfo);
	FILL(LeafGetAddrInfo);
	FILL(LeafGetRealAddr);
	FILL(LeafGetSegment);
}
