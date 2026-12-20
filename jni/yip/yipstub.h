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

#ifdef __YIPSTUB_H
	#error YipStub may not be included more than once as it should either be part of a regular C file or guarded by the YipLoader header!
#endif

#ifndef __YIPSTUB_H
	#define __YIPSTUB_H
#endif

// if these are not defined we *should* be bening included from mod_info.c in
// which case we define function pointers
#ifndef YIPSTUB_EXPORT
	#define YIPSTUB_EXPORT
#endif

#ifndef YIPSTUB_FUNC
	#define YIPSTUB_FUNC(NAME) (*NAME)
#endif

YIPSTUB_EXPORT void * YIPSTUB_FUNC(YipLookupSymbol)(const char *symbol);
YIPSTUB_EXPORT void * YIPSTUB_FUNC(YipHookFunction)(const char *symbol, void *hook, bool replace);
YIPSTUB_EXPORT void * YIPSTUB_FUNC(YipHookFunctionAt)(size_t vaddr, void *hook, bool replace);
YIPSTUB_EXPORT void * YIPSTUB_FUNC(YipHookFunctionPointer)(void *funcptr, void *hook, bool replace);
YIPSTUB_EXPORT bool   YIPSTUB_FUNC(YipPatch)(size_t vaddr, YipBuffer buffer);
YIPSTUB_EXPORT bool   YIPSTUB_FUNC(YipPatchv2)(size_t vaddr, YipBuffer buffer, YipBuffer *original);
YIPSTUB_EXPORT void * YIPSTUB_FUNC(YipAllocate)(YipMemoryRegion region, size_t size);
YIPSTUB_EXPORT bool   YIPSTUB_FUNC(YipDetourFunction)(YipDetour *self, const char *symbol, void *detour);
YIPSTUB_EXPORT bool   YIPSTUB_FUNC(YipDetourFunctionAt)(YipDetour *self, size_t vaddr, size_t funcsize, void *detour);
YIPSTUB_EXPORT bool   YIPSTUB_FUNC(YipDetourFunctionPointer)(YipDetour *self, void *funcptr, size_t funcsize, void *detour);
YIPSTUB_EXPORT void   YIPSTUB_FUNC(YipDetourSwap)(YipDetour *self);
YIPSTUB_EXPORT void * YIPSTUB_FUNC(YipHookPLT)(const char *symbol, void *hook);

// Expose a subset of Leaf for mods
YIPSTUB_EXPORT void    * YIPSTUB_FUNC(LeafSymbolAddr)(Leaf *self, const char *symbol_name);
YIPSTUB_EXPORT LeafSym * YIPSTUB_FUNC(LeafSymbolInfo)(Leaf *self, const char *symbol_name);
YIPSTUB_EXPORT bool      YIPSTUB_FUNC(LeafGetAddrInfo)(Leaf *self, LeafAddrInfo *info, const void *address);
YIPSTUB_EXPORT void    * YIPSTUB_FUNC(LeafGetRealAddr)(Leaf *self, size_t virt_addr);
YIPSTUB_EXPORT void    * YIPSTUB_FUNC(LeafGetSegment)(Leaf *self, int64_t index, size_t *segment_size);

#undef YIPSTUB_EXPORT

