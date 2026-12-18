/**
 * The YipLoader API as used by mods
 */

#ifndef _YIP_LOADER_H_
#define _YIP_LOADER_H_

#if defined(_WIN32) && !defined(LEAF_INCLUDE_ELF_HEADER)
#define LEAF_INCLUDE_ELF_HEADER
#endif

#include <stdint.h>
#include <stddef.h>
#include "extern/leaf.h"

#ifndef ANDROID
#define called_from_game __attribute__((sysv_abi))
#else
#define called_from_game
#endif

#define calls_into_game called_from_game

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
 * Mod info for v1 mods.
 */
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
	void *handle;
} YipModInfo;

/**
 * Enum of special regions of memory that are managed by YipLoader
 */
typedef enum YipMemoryRegion {
	YIP_MEMORY_REGION_PRE_SEGMENT = 1,
	YIP_MEMORY_REGION_POST_SEGMENT = 2,
} YipMemoryRegion;

/**
 * This structure is passed to the mod in mod_init and contains useful
 * information. This structure is dynamically allocated and can be kept around.
 * More fields can also be added to the end without breaking compatiblity.
 */
typedef struct YipModInit {
	// The android_app struct. On PC, please note that most feilds will probably
	// be NULL due to the compatibility layer not filling them in.
	struct android_app *app;
	
	// The instance of Leaf used to load the game
	Leaf *leaf;
	
	// An integer which encodes the version of YipLoader in use
	uint32_t loader_version;
	
	// Flags - currently unused
	uint32_t flags;
} YipModInit;

/**
 * Init, tick and destroy mod function types
 */
typedef int (*YipModInitFunc)(YipModInit *info);
typedef void (*YipModDestroyFunc)(void);

typedef int (*YipCsmInitFunc)(struct android_app *app, const char *basePath);
typedef void (*YipCsmDestroyFunc)(void);

#if !defined(YIPLOADER_NO_FUNCTION_POINTERS) && !defined(YIPLOADER_NO_FUNCTION_DECLARATIONS)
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

#endif
