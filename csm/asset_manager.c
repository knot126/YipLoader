#include "asset_manager.h"
#include "util.h"

#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <errno.h>

CMAssetManager *gAssetManager;

CMAssetManager *CMAssetManager_create(const char *base_path) {
	CMAssetManager *self = malloc(sizeof *self);
	
	if (!self) {
		return NULL;
	}
	
	self->base_path = strdup(base_path);
	
	if (!self->base_path) {
		free(self);
		return NULL;
	}
	
	return self;
}

const char *CMAssetManager_getBasePath(CMAssetManager *self) {
	return self->base_path;
}

CMAsset *CMAssetManager_open(CMAssetManager *self, const char *filename, int mode) {
	CMAsset *asset = malloc(sizeof *self);
	
	if (!asset) {
		return NULL;
	}
	
	char asset_path[strlen(self->base_path) + strlen("/assets/") + strlen(filename) + 1];
	strcpy(asset_path, self->base_path);
	strcat(asset_path, "/assets/");
	strcat(asset_path, filename);
	
#ifdef LOG_ASSET_MANAGER
	Log("Asset Manager", "Open file at: %s", asset_path);
#endif
	
	do {
		errno = 0;
		asset->fd = open(asset_path, O_RDONLY);
	} while (errno == EINTR);
	
	if (asset->fd < 0) {
		free(asset);
		return NULL;
	}
	
	return asset;
}

int CMAsset_openFileDescriptor(CMAsset *self, off_t *start, off_t *length) {
	struct stat info;
	
	if (fstat(self->fd, &info) < 0) {
		return -1;
	}
	
	if (start) *start = 0;
	if (length) *length = info.st_size;
	
	return dup(self->fd);
}

void CMAsset_close(CMAsset *self) {
	close(self->fd);
	free(self);
}
