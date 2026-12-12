#include <stdio.h>
#include <dlfcn.h>
#include <yiploader.h>

#include "QiString.h"

void *cm_library_open(struct Leaf *self, const char *name) {
	fprintf(stderr, "CSM Library: %s\n", name);
	return (void *)(-1);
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
	return;
}

void cm_init(struct android_app *self) {
	
}

const char *cm_detours[] = {
	"_Z8javaInitP11android_app",
	"_Z11javaCommandRK8QiString",
	"_Z15computeChecksumRK8QiStringPc",
	NULL,
};

int _Z8javaInitP11android_app(struct android_app *self) {
	return 1;
}

QiString _Z11javaCommandRK8QiString(QiString *command) {
	QiString string = {};
	return string;
}

void _Z15computeChecksumRK8QiStringPc(QiString *apk_path, char *buffer) {
	return;
}
