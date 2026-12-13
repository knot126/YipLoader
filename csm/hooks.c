#include <stdio.h>
#include <yiploader.h>
#include <stdbool.h>

#include "android.h"
#include "asset_manager.h"

#include "QiString.h"

const char *cm_detours[] = {
	"_Z8javaInitP11android_app",
	"_Z11javaCommandRK8QiString",
	"_Z15computeChecksumRK8QiStringPc",
	"_Znwj7MemType",
	"_ZN19QiAudioDeviceOpenSl10setEnabledEb",
	NULL,
};

int _Z8javaInitP11android_app(struct android_app *self) {
	return 1;
}

QiString _Z11javaCommandRK8QiString(QiString *command) {
	// fprintf(stderr, "[CM] javaCommand(%s)\n", command->data ? command->data : command->cache);
	QiString string;
	string.data = NULL;
	string.capacity = 0x20;
	string.length = 0;
	string.cache[0] = '\0';
	return string;
}

void _Z15computeChecksumRK8QiStringPc(QiString *apk_path, char *buffer) {
	CMAsset *asset = CMAssetManager_open(gAssetManager, "sig.mp3", AASSET_MODE_UNKNOWN);
	
	if (!asset) {
		return;
	}
	
	int fd = CMAsset_openFileDescriptor(asset, NULL, NULL);
	
	if (fd < 0) {
		return;
	}
	
	read(fd, buffer, 256);
	close(fd);
	CMAsset_close(asset);
}

void *_Znwj7MemType(size_t size, int memtype) {
	// fprintf(stderr, "[CM] operator.new(0x%zx)\n", size);
	return malloc(size);
}

void _ZN19QiAudioDeviceOpenSl10setEnabledEb(void *self, bool enable) {
	return;
}
