/**
 * Map virtual file descriptors to arbitrary pointers in a threadsafe way.
 */

#ifndef CM_FD_MAP_H
#define CM_FD_MAP_H

#include <stdio.h>
#include <stdint.h>
#include <synchapi.h>
#include <winsock2.h>

typedef enum {
	CM_FAKE_FD_FILE,
	CM_FAKE_FD_SOCKET,
} CMFDType;

typedef struct {
	CMFDType type;
	union {
		
	};
} CMFDInfo;

typedef struct {
	HANDLE mutex;
	CMFDInfo **pointers;
	uint32_t max_fds;
} CMFakeFD;

#endif
