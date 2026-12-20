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

void *(*YipLookupSymbol)(const char *symbol);
void *(*YipHookFunction)(const char *symbol, void *hook, bool replace);
void *(*YipHookFunctionAt)(size_t vaddr, void *hook, bool replace);
void *(*YipHookFunctionPointer)(void *funcptr, void *hook, bool replace);
bool  (*YipPatch)(size_t vaddr, YipBuffer buffer);
bool  (*YipPatchv2)(size_t vaddr, YipBuffer buffer, YipBuffer *original);
void *(*YipAllocate)(YipMemoryRegion region, size_t size);
bool  (*YipDetourFunction)(YipDetour *self, const char *symbol, void *detour);
bool  (*YipDetourFunctionAt)(YipDetour *self, size_t vaddr, size_t funcsize, void *detour);
bool  (*YipDetourFunctionPointer)(YipDetour *self, void *funcptr, size_t funcsize, void *detour);
void  (*YipDetourSwap)(YipDetour *self);
void *(*YipHookPLT)(const char *symbol, void *hook);

// Expose a subset of Leaf for mods
void    *(*LeafSymbolAddr)(Leaf *self, const char *symbol_name);
LeafSym *(*LeafSymbolInfo)(Leaf *self, const char *symbol_name);
bool     (*LeafGetAddrInfo)(Leaf *self, LeafAddrInfo *info, const void *address);
void    *(*LeafGetRealAddr)(Leaf *self, size_t virt_addr);
void    *(*LeafGetSegment)(Leaf *self, int64_t index, size_t *segment_size);

#endif // __YIPSTUB_H
