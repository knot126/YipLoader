/**
 * yiploader.h for private use by yiploader itself
 */

#ifndef _YIP_LOADER_INTERNAL_H_
#define _YIP_LOADER_INTERNAL_H_

#define YIPLOADER_NO_FUNCTION_POINTERS
#include "yiploader.h"

// Find the loaded address of a symbol given its name.
void *YipLookupSymbol(const char *symbol);

// Function hooking. Please note that replacement works only on ARM platforms.
// Use the alternative Detours API for something like that on all platforms.
void *YipHookFunction(const char *symbol, void *hook, bool replace);
void *YipHookFunctionAt(size_t vaddr, void *hook, bool replace);
void *YipHookFunctionPointer(void *funcptr, void *hook, bool replace);

// Raw patching
bool YipPatch(size_t vaddr, YipBuffer buffer);
bool YipPatchv2(size_t vaddr, YipBuffer buffer, YipBuffer *original);

// Allocate memory inside the special near regions.
void *YipAllocate(YipMemoryRegion region, size_t size);

#endif
