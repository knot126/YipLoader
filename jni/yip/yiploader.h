/**
 * The YipLoader API as used by mods
 */

// Unfortunately since the API is expressed as regular function declarations
// interally but function pointers externally we need to hack around things
// resulting in this kind of ugly header setup...

#ifndef _YIP_LOADER_H_
#define _YIP_LOADER_H_

#if defined(_WIN32) && !defined(LEAF_INCLUDE_ELF_HEADER)
	#define LEAF_INCLUDE_ELF_HEADER
#endif

// We declare the subset of functions that mods can use ourselves as function pointers
#ifndef _YIP_LOADER_INTERNAL_H_
	#define LEAF_NO_FUNCTION_DECLARATIONS
#endif

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#include "extern/leaf.h"

// Mods can't use Leaf detours directly though it would be nice not to include
// delcarations for something that is unavailable...
#include "extern/leaf_detours.h" 

#if defined(__i386__) || defined(__x86_64__)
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

typedef const char **YipModReplacements;
typedef const char **YipModPointers;

/**
 * Init, tick and destroy mod function types
 */
typedef int (*YipModInitFunc)(YipModInit *info);
typedef void (*YipModDestroyFunc)(void);

/**
 * This structure is passed to a compatibility module when it is supposed to
 * init. Unlike YipModInit this is allocated on the stack and should be copied
 * if it needs to be kept around by the CSM.
 */
typedef struct {
	// The android app structure. Please note: unlike the earlier versions of
	// the CSM init functions, you must allocate and fill in this field in the
	// CSM!
	struct android_app *app;
	
	// The path to the folder containing the game's extracted APK
	const char *base_path;
	
	// Argument passed to the CSM in order to configure it
	int csm_argc;
	const char **csm_argv;
} YipCsmInit;

/**
 * Init and destroy functions for compatiblity modules.
 * 
 * - csm_init() is called before the ELF init functions are called in the main
 *   game.
 * - csm_destroy() is not called at the moment.
 */
typedef int (*YipCsmInitFunc)(YipCsmInit *info);
typedef void (*YipCsmDestroyFunc)(void);

/**
 * YipLoader Detours are mostly just wrappers for Leaf Detours that specify the
 * allocation function automatically.
 */
typedef LeafDetour YipDetour;

#ifndef YIPLOADER_NO_FUNCTION_POINTERS
	#ifdef _YIP_LOADER_INTERNAL_H_
		// Normal function declarations for users from YipLoader
		#define YIPSTUB_EXPORT
		#define YIPSTUB_FUNC(NAME) NAME
	#else
		// Extern function pointers for users outside of YipLoader
		#define YIPSTUB_EXPORT extern
		#define YIPSTUB_FUNC(NAME) (*NAME)
	#endif
	
	#include "yipstub.h"
#endif

#if 0
// Find the loaded address of a symbol given its name.
void *YipLookupSymbol(const char *symbol);

// Function hooking. Please note that replacement works only on ARM platforms.
// Use the alternative Detours API for something like that on all platforms.
void *YipHookFunction(const char *symbol, void *hook, bool replace);
void *YipHookFunctionAt(size_t vaddr, void *hook, bool replace);
void *YipHookFunctionPointer(void *funcptr, void *hook, bool replace);

// Function detouring is often a synonym for function hooking but here we use it
// to mean a specific kind of function hook where the function is not
// reassembled, and so the detour must be temporarily uninstalled to call the
// original function. As a result of this it's less compatible with recursive
// functions, but much simpler to implement especially on architectures like
// x86.
bool YipDetourFunction(YipDetour *self, const char *symbol, void *detour);
bool YipDetourFunctionAt(YipDetour *self, size_t vaddr, size_t funcsize, void *detour);
bool YipDetourFunctionPointer(YipDetour *self, void *funcptr, size_t funcsize, void *detour);

void YipDetourSwap(YipDetour *self);

// Hook an imported function (that is, one from a system library) by changing
// the address in the Procedure Linkage Table.
void *YipHookPLT(const char *symbol, void *hook);

// Raw patching
bool YipPatch(size_t vaddr, YipBuffer buffer);
bool YipPatchv2(size_t vaddr, YipBuffer buffer, YipBuffer *original);

// Allocate memory inside the special near regions.
void *YipAllocate(YipMemoryRegion region, size_t size);
#endif

#endif
