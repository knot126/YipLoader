#include "module.h"

#include <stdlib.h>
#include <stdio.h>

#ifdef _WIN32
#include <errhandlingapi.h>
#endif

static char YipLoader_Module_InternalErrorString[1024];

#define Error(...) snprintf(YipLoader_Module_InternalErrorString, 1024, __VA_ARGS__);

Module *YipLoader_Module_Load(const char *path) {
	Module *self = malloc(sizeof *self);
	
	if (!self) {
		Error("Memory allocation failed");
		return NULL;
	}
	
#ifndef _WIN32
	self->handle = dlopen(path, RTLD_NOW | RTLD_GLOBAL);
#else
	self->handle = LoadLibraryA(path);
#endif
	
	if (!self->handle) {
#ifndef _WIN32
		Error("Error loading library: %s", dlerror());
#else
		Error("Error loading library: 0x%08X", GetLastError());
#endif
		free(self);
		return NULL;
	}
	
	return self;
}


void *YipLoader_Module_FindSymbol(Module *self, const char *name) {
	if (!self) {
#ifndef _WIN32
		return dlsym(RTLD_DEFAULT, name);
#else
		HMODULE module = GetModuleHandle(NULL);
		
		if (module) {
			return GetProcAddress(module, name);
		}
		else {
#ifndef _WIN32
			Error("Error finding symbol: %s", dlerror());
#else
			Error("Error finding symbol: 0x%08X", GetLastError());
#endif
		}
#endif
	}
	else if (self->handle) {
#ifndef _WIN32
		void *addr = dlsym(self->handle, name);
#else
		void *addr = GetProcAddress(self->handle, name);
#endif
		
		if (!addr) {
#ifndef _WIN32
			Error("Error finding symbol: %s", dlerror());
#else
			Error("Error finding symbol: 0x%08X", GetLastError());
#endif
		}
		
		return addr;
	}
	
	return NULL;
}

void YipLoader_Module_Unload(Module *self) {
#ifndef _WIN32
	dlclose(self->handle);
#else
	FreeLibrary(self->handle);
#endif
	
	free(self);
}

const char *YipLoader_Module_GetLastError(void) {
	return YipLoader_Module_InternalErrorString;
}
