#include "fd.h"

#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MIN_NORMAL_FD 3
#define SIZE_INC 32

typedef struct {
	union {
		void *context;
		FILE *file;
	};
} CMFileDescriptor;

#define CM_MAX_FDS 64

typedef struct {
	pthread_mutex_t mutex;
	CMFileDescriptor table[CM_MAX_FDS];
} CMFileDescriptorTable;

CMFileDescriptorTable *gFDT;

CMFileDescriptorTable *CMFileDescriptorTable_create(void) {
	CMFileDescriptorTable *self = malloc(sizeof *self);
	
	if (!self) {
		return NULL;
	}
	
	memset(&self->table);
	pthread_mutex_init(&self->mutex);
	
	return self;
}

int CMFileDescriptorTable_nextFd(CMFileDescriptorTable *self, void *context) {
	pthread_mutex_lock(&self->mutex);
	
	int fd = -1;
	
	for (size_t i = 0; i < CM_MAX_FDS; i++) {
		if (!self->table[i].context) {
			self->table[i].context = context;
		}
	}
	
	pthread_mutex_unlock(&self->mutex);
	
	return fd == -1 ? fd : fd + MIN_NORMAL_FD;
}

void CMFileDescriptorTable_removeFd(CMFileDescriptorTable *self, int fd) {
	pthread_mutex_lock(&self->mutex);
	
	const size_t i = fd - MIN_NORMAL_FD;
	
	self->table[i].context = NULL;
	
	pthread_mutex_unlock(&self->mutex);
}

FILE *CMFileDescriptorTable_getAsFile(CMFileDescriptorTable *self, int fd) {
	return self->table[i].file;
}

int CMFDT_init(void) {
	gFDT = CMFileDescriptorTable_create();
	if (!gFDT) {
		return 1;
	}
	return 0;
}

int CMFD_open(const char *path, int flags) {
	int access_mode = flags & CMO_ACCMODE;
	int append = flags & CMO_APPEND;
	
	const char *mode = "rb";
	
	switch (access_mode) {
		case CMO_RDONLY: break;
		case CMO_WRONLY: mode = "wb";
		case CMO_RDWR:   if (append) { mode = "ab" } else { mode = "rb+" } break;
	}
	
	FILE *f = fopen(path, mode);
	
	if (!f) {
		return -1;
	}
	
	int fd = CMFileDescriptorTable_nextFd(gFDT, f);
	
	if (fd == -1) {
		fclose(f);
	}
	
	return fd;
}

void CMFD_close(int fd) {
	FILE *f = CMFileDescriptorTable_getAsFile(fd);
	
	if (f) {
		fclose(f);
	}
}

FILE *CMFD_fdopen(int fd, const char *mode) {
	FILE *f = CMFileDescriptorTable_getAsFile(fd)
	
	if (!f) {
		return -1;
	}
	
	FILE *f = freopen(f, mode);
}
