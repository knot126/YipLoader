#include <stdio.h>
#include <yiploader.h>
#include <GLFW/glfw3.h>
#include <sys/stat.h>
#include <ctype.h>
#include <unistd.h>

#ifdef __linux__
#include <fpu_control.h>
#endif

#ifdef _WIN32
#include <fcntl.h>
#include <stdio.h>
#endif

#include "module.h" // Copied from YipLoader
#include "android/android.h"
#include "asset_manager.h"
#include "config.h"

#ifdef _WIN32
#define mkdir(PATH, MODE) mkdir(PATH)
#endif

struct android_app *gApp;

void *cm_library_open(struct Leaf *self, const char *name) {
	fprintf(stderr, "CSM Library: %s\n", name);
	return (void *)(-1);
}

void ahhhhh(void) {
	fprintf(stderr, "Unknown function called!!\n");
	abort();
}

void *cm_library_lookup(struct Leaf *self, void *handle, const char *symbol) {
#ifndef _WIN32
	char cm_name[strlen("cm_shim_") + strlen(symbol) + 1];
	strcpy(cm_name, "cm_shim_");
	strcat(cm_name, symbol);
	
	void *sym = YipLoader_Module_FindSymbol(NULL, cm_name);
#else
	void *cm_find_shim(const char *name);
	void *sym = cm_find_shim(symbol);
#endif
	
	if (sym) {
		return sym;
	}
	
	if (!strcmp(symbol, "__stack_chk_guard")) {
		static int __stack_chk_guard_dummy = 0;
		return &__stack_chk_guard_dummy;
	}
	else if (!strcmp(symbol, "_ctype_")) {
		extern const char _ctype_[];
		return (void *) &_ctype_;
	}
	else if (!strcmp(symbol, "_tolower_tab_")) {
		extern const short _tolower_tab_[];
		return (void *) &_tolower_tab_;
	}
	else if (!strcmp(symbol, "_toupper_tab_")) {
		extern const short _toupper_tab_[];
		return (void *) &_toupper_tab_;
	}
#ifndef USE_SYSTEM_SETJMP
	else if (!strcmp(symbol, "setjmp")) {
		int CM_setjmp(long env[]);
		return &CM_setjmp;
	}
	else if (!strcmp(symbol, "longjmp")) {
		void CM_longjmp(long env[], int value);
		return &CM_longjmp;
	}
#endif
	
	return NULL;
}

void cm_library_close(struct Leaf *self, void *handle) {
	return;
}

char *concatdup(const char *a, const char *b) {
	char *str = malloc(strlen(a) + strlen(b) + 1);
	if (!str) { return NULL; }
	strcpy(str, a);
	strcat(str, b);
	return str;
}

const char *gBasePath;

int cm_init(YipCsmInit *info) {
#ifdef __i386__
	uint16_t cw = 0x37f;
	__asm__ ("fldcw %0" : : "m" (*&cw));
#endif
	
#ifdef _WIN32
	_set_fmode(_O_BINARY);
#endif
	
	gConfig = CMConfig_create(info->csm_argc, info->csm_argv);
	
	if (!gConfig) {
		return 50;
	}
	
	info->app = malloc(sizeof(struct android_app));
	
	if (!info->app) {
		return 100;
	}
	
	memset(info->app, 0, sizeof(struct android_app));
	
	gBasePath = info->base_path;
	
	if (!glfwInit()) {
		fprintf(stderr, "[CM] glfw init failed!\n");
		return 200;
	}
	
	fprintf(stderr, "[CM] struct android_app=<%p>\n", info->app);
	gApp = info->app;
	
	ANativeActivity *activity = malloc(sizeof *activity);
	
	if (!activity) {
		fprintf(stderr, "[CM] Allocation error for ANativeActivity\n");
		return 300;
	}
	
	memset(activity, 0, sizeof *activity);
	
	info->app->activity = activity;
	info->app->activity->internalDataPath = concatdup(gBasePath, "/internal");
	info->app->activity->externalDataPath = concatdup(gBasePath, "/external");
	
	if (!info->app->activity->internalDataPath || !info->app->activity->externalDataPath) {
		fprintf(stderr, "[CM] Allocation error for internal or external data path\n");
		return 350;
	}
	
	mkdir(info->app->activity->internalDataPath, 0777);
	mkdir(info->app->activity->externalDataPath, 0777);
	
	gAssetManager = CMAssetManager_create(gBasePath);
	
	if (!gAssetManager) {
		fprintf(stderr, "[CM] Init error for asset manager\n");
		return 400;
	}
	
	activity->assetManager = (AAssetManager *) gAssetManager;
	
	return 0;
}

