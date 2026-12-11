#include <stdio.h>
#include <dlfcn.h>
#include <yiploader.h>

void *cm_library_open(struct Leaf *self, const char *name) {
	fprintf(stderr, "CSM Library: %s\n", name);
	return NULL;
}

void ahhhhh(void) {
	fprintf(stderr, "Unknown function called!!\n");
	abort();
}

void *cm_library_lookup(struct Leaf *self, void *handle, const char *symbol) {
	fprintf(stderr, "CSM Lookup: %s\n", symbol);
	return ahhhhh;
}

void cm_library_close(struct Leaf *self, void *handle) {
	
}
