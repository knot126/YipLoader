/**
 * The YipLoader API as used by mods
 */

#ifndef _YIP_LOADER_H_
#define _YIP_LOADER_H_

#if defined(_WIN32) && !defined(LEAF_INCLUDE_ELF_HEADER)
#define LEAF_INCLUDE_ELF_HEADER
#endif

#include <stdint.h>
#include "extern/leaf.h"

struct android_app;

/**
 * A generic buffer type
 */
typedef struct YipBuffer {
	size_t size;
	uint8_t *data;
} YipBuffer;

#define YipDestroyBuffer(BUFFER) (free((BUFFER).data))

/**
 * Mod info for v1 mods. This type is only supported on android and is loaded
 * with the system linker.
 */
#ifdef ANDROID
typedef struct YipModInfo YipModInfo;

typedef struct YipModInfo {
	/* To be filled by the mod itself */
	const char *name; // e.g. "KnotUtils"
	const char *author; // e.g. "knot126"
	const char *description; // e.g. "Provides extra utilities for in-game scripts"
	const char *game; // e.g. "smashhit" (or "*" for all games)
	uint32_t version; // verison code e.g. 10402 for 1.4.2
	YipModInfo *assumes; // List of partial mod infos that this mod assumes already exists or NULL
	YipModInfo *conflicts; // List of partial mod infos describing mods that this mod conflicts with or NULL
	YipModInfo *next; // Next mod in the chain
	
	/* YipLoader internal */
	void *dl_handle;
} YipModInfo;
#endif

/**
 * Mod info for v2 mods. This type is supported on all platforms and is loaded
 * with Leaf.
 */
typedef struct YipModInfov2 YipModInfov2;

typedef struct YipModInfov2 {
	const char *id; // Unique ID for this mod (ex: "org.knot126.katielib")
	const char *game; // Library name for the game this mod is for (e.g. "smashhit")
	uint32_t version; // verison code e.g. 10402 for 1.4.2
	uint32_t flags; // Flags
	
	YipModInfov2 *depends; // Mods that this mod depends on
	size_t        depends_count;
	
	YipModInfov2 *recommends; // Mods that this mod recommends be installed, but does not require
	size_t        recommends_count;
	
	YipModInfov2 *conflicts; // Mods that this mod is known to conflict with
	size_t        conflicts_count;
	
	/* Reserved space for YipLoader internal data */
	Leaf *leaf;
} YipModInfov2;

enum {
	YIP_MOD_PLATFORM_ANDROID = (1 << 0),
	YIP_MOD_PLATFORM_PC = (1 << 1),
};

/**
 * Same as the previous struct but readonly and containing only public fields
 * 
 * @deprecated Please just use YipModInfo now.
 */
#ifdef ANDROID
typedef YipModInfo YipModInfoStatic;
#endif

/**
 * Enum of special regions of memory that are managed by YipLoader
 */
typedef enum YipMemoryRegion {
	YIP_MEMORY_REGION_PRE_SEGMENT = 1,
	YIP_MEMORY_REGION_POST_SEGMENT = 2,
} YipMemoryRegion;

/**
 * Init, tick and destroy mod function types
 */
typedef void (*YipModConstructor)(void);
typedef void (*YipCsmInitFunc)(struct android_app *app, const char *basePath);

// Utilities for mods (symbol lookup, getting current game, etc.)
void *YipLookupSymbol(const char *symbol);
void *YipHookFunction(const char *symbol, void *hook, bool replace);
void *YipHookFunctionAt(size_t vaddr, void *hook, bool replace);
void *YipHookFunctionPointer(void *funcptr, void *hook, bool replace);

bool YipPatch(size_t vaddr, YipBuffer buffer);
bool YipPatchv2(size_t vaddr, YipBuffer buffer, YipBuffer *original);

void *YipAllocate(YipMemoryRegion region, size_t size);

const char *YipGetGameName(void);
struct android_app *YipGetAndroidAppStruct(void);
Leaf *YipGetLeafInstance(void);

#ifdef ANDROID
// Get first mod in the linked list of mods kept by YipLoader
const YipModInfoStatic *YipGetModList(void);
#endif

#endif
