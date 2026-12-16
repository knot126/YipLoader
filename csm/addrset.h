/**
 * Data structure providing a dynamic set of addresses which can be queried
 * quickly.
 */

#ifndef CM_ADDRSET_H
#define CM_ADDRSET_H

#include <stddef.h>

typedef struct {
	size_t count;
	size_t capacity;
	void **list;
} addrset_t;

addrset_t *addrset_new(size_t initial_capacity);
void addrset_free(addrset_t *self);
int addrset_contains(addrset_t *self, void *address);
int addrset_add(addrset_t *self, void *address);
void addrset_remove(addrset_t *self, void *address);

#endif
