/**
 * Shared library loading abstractions
 */

#ifndef _YIPLOADER_MODULE_H
#define _YIPLOADER_MODULE_H

#ifndef _WIN32
#include <dlfcn.h>
#else
#include <libloaderapi.h>
#endif

typedef struct {
#ifndef _WIN32
	void *handle;
#else
	HMODULE handle;
#endif
} Module;

Module *YipLoader_Module_Load(const char *path);
void *YipLoader_Module_FindSymbol(Module *self, const char *name);
void YipLoader_Module_Unload(Module *self);
const char *YipLoader_Module_GetLastError(void);

#endif
