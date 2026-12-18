/***
 * WARNING: DO NOT REMOVE THE INCLUDE OF THIS FILE FROM mod_info.c!!!!!!!!!!!!!
 * 
 * (And if you're updating your mod from before v0.2.0, make sure to add it.)
 * 
 * It contains the definitions of function pointers for all YipLoader functions
 * and is the way that your mod "links" with YipLoader since it can no longer
 * do so using the system's own dynamic linker (YipLoader is an executable on
 * Linux and Windows, not a library).
 ***/

#ifndef __YIPSTUB_H
#define __YIPSTUB_H

#ifndef YIP_STUB_EXTERNAL
#define YIP_STUB_EXTERNAL
#endif

YIP_STUB_EXTERNAL void *(*YipLookupSymbol)(const char *symbol);
YIP_STUB_EXTERNAL void *(*YipHookFunction)(const char *symbol, void *hook, bool replace);
YIP_STUB_EXTERNAL void *(*YipHookFunctionAt)(size_t vaddr, void *hook, bool replace);
YIP_STUB_EXTERNAL void *(*YipHookFunctionPointer)(void *funcptr, void *hook, bool replace);
YIP_STUB_EXTERNAL bool  (*YipPatch)(size_t vaddr, YipBuffer buffer);
YIP_STUB_EXTERNAL bool  (*YipPatchv2)(size_t vaddr, YipBuffer buffer, YipBuffer *original);
YIP_STUB_EXTERNAL void *(*YipAllocate)(YipMemoryRegion region, size_t size);

#endif // __YIPSTUB_H
