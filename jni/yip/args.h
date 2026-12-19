#ifndef YIPLOADER_ARGS_H
#define YIPLOADER_ARGS_H

typedef struct {
	char *base_path;
	char *csm_path;
	
	int csm_argc;
	const char **csm_argv;
} YipLoaderArguments;

extern YipLoaderArguments *gArgs;

void YipLoader_ParseArguments(int argc, const char **argv);

#endif
