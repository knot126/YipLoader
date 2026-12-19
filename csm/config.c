#include "config.h"

#include <string.h>
#include <stdlib.h>

CMConfig *gConfig;

CMConfig *CMConfig_create(int csm_argc, const char **csm_argv) {
	CMConfig *self = malloc(sizeof *self);
	
	if (!self) {
		return NULL;
	}
	
	self->count = csm_argc >> 1;
	self->strings = csm_argv;
	
	return self;
}

const char *CMConfig_getStringWithDefault(CMConfig *self, const char *key, const char *def) {
	for (size_t i = 0; i < self->count; i++) {
		if (!strcmp(self->strings[2 * i], key)) {
			return self->strings[2 * i + 1];
		}
	}
	
	return def;
}

const char *CMConfig_getString(CMConfig *self, const char *key) {
	return CMConfig_getStringWithDefault(self, key, NULL);
}

long long CMConfig_getIntegerWithDefault(CMConfig *self, const char *key, long long def) {
	const char *s = CMConfig_getString(self, key);
	
	if (!s) {
		return def;
	}
	
	return strtoll(s, NULL, 0);
}

long long CMConfig_getIntegerInRangeWithDefault(CMConfig *self, const char *key, long long min, long long max, long long def) {
	long long the = CMConfig_getIntegerWithDefault(self, key, def);
	
	if (the < min) {
		return min;
	}
	else if (the > max) {
		return max;
	}
	else {
		return the;
	}
}
