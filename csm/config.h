#ifndef CM_CONFIG_H
#define CM_CONFIG_H

typedef struct {
	const char **strings;
	unsigned count;
} CMConfig;

extern CMConfig *gConfig;

CMConfig *CMConfig_create(int csm_argc, const char **csm_argv);
const char *CMConfig_getStringWithDefault(CMConfig *self, const char *key, const char *def);
const char *CMConfig_getString(CMConfig *self, const char *key);
long long CMConfig_getIntegerWithDefault(CMConfig *self, const char *key, long long def);
long long CMConfig_getIntegerInRangeWithDefault(CMConfig *self, const char *key, long long min, long long max, long long def);

#endif
