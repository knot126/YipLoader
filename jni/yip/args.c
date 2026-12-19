#include "args.h"

#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>

#include "args.h"
#include "util.h"

#ifdef __linux__
#include <linux/limits.h>
#endif

#ifdef _WIN32
#include <conio.h>
#include <direct.h>
#endif

static char *get_real_path(const char *path) {
	#ifndef _WIN32
	char out[PATH_MAX];
	return strdup(realpath(path, out));
	#else
	return _fullpath(NULL, path, 0x1000);
	#endif
}

YipLoaderArguments *gArgs;

static YipLoaderArguments *YipLoader_ParseArgumentsInternal(int argc, const char **argv) {
	/**
	 * A really shitty ad-hoc argument parser, but at least it works.
	 */
	
	YipLoaderArguments *self = malloc(sizeof *self);
	
	if (!self) {
		YipLoader_FatalError("Failed to allocate memory for argument parsing!");
	}
	
	memset(self, 0, sizeof *self);
	
	for (size_t i = 1; i < argc; i++) {
		if (!strcmp(argv[i], "--")) {
			self->csm_argc = argc - i - 1;
			self->csm_argv = self->csm_argc ? (argv + i + 1) : NULL;
			break;
		}
		
		if (!strcmp(argv[i], "--help") || !strcmp(argv[i], "-h") || !strcmp(argv[i], "/?")) {
			printf(
				"Usage:\n"
				"%s <game path> [<csm path>] [-- [csm arguments ...]]\n\n"
				"<game path> is the path to the files for your game.\n"
				"<csm path> is the path to a compatibility module; this defaults to compat.dll\n"
				"           or ./libcompat.so if not passed in.\n\n"
				"If you want to pass arguments to the CSM itself, put a literal -- in its own\n"
				"argument, then the args to pass to the CSM. Refer to your CSM's documentation\n"
				"for a list of arguments it supports and their formats.\n",
				argv[0]
			);
			exit(0);
		}
		
		if (i == 1) {
			self->base_path = get_real_path(argv[i]);
		}
		else if (i == 2) {
			self->csm_path = get_real_path(argv[i]);
		}
		else if (i > 2) {
			YipLoader_FatalError("Too many arguments!");
		}
	}
	
	if (!self->base_path) {
		YipLoader_FatalError("The game directory argument was not specified."
		#ifdef _WIN32
		" You can drag and drop the folder containing your extracted APK onto the YipLoader exectuable to use it as the game directory."
		#else
		" Run with --help to see what arguments you need to pass."
		#endif
		);
	}
	
	return self;
}

void YipLoader_ParseArguments(int argc, const char **argv) {
	gArgs = YipLoader_ParseArgumentsInternal(argc, argv);
}
