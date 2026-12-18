#ifndef _CM_ASSET_MANAGER_H
#define _CM_ASSET_MANAGER_H

#include <sys/types.h>

typedef struct CMAssetManager {
	const char *base_path;
} CMAssetManager;

typedef struct CMAsset {
	int fd;
} CMAsset;

CMAssetManager *CMAssetManager_create(const char *base_path);
const char *CMAssetManager_getBasePath(CMAssetManager *self);
CMAsset *CMAssetManager_open(CMAssetManager *self, const char *filename, int mode);
int CMAsset_openFileDescriptor(CMAsset *self, off_t *start, off_t *length);
void CMAsset_close(CMAsset *self);

extern CMAssetManager *gAssetManager;

#endif // _CM_ASSET_MANAGER_H
