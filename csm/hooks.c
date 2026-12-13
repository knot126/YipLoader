#include <stdio.h>
#include <yiploader.h>

#include "android.h"
#include "asset_manager.h"

#include "QiString.h"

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
