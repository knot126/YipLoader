#include "addrset.h"

#include <stdlib.h>
#include <stddef.h>
#include <string.h>

addrset_t *addrset_new(size_t initial_capacity) {
	addrset_t *self = malloc(sizeof *self);
	
	if (!self) {
		return NULL;
	}
	
	void **list = malloc(sizeof *self->list * initial_capacity);
	
	if (!list) {
		free(self);
		return NULL;
	}
	
	memset(list, 0, sizeof *self->list * initial_capacity);
	
	self->count = 0;
	self->capacity = initial_capacity;
	self->list = list;
	
	return self;
}

void addrset_free(addrset_t *self) {
	free(self->list);
	free(self);
}

#define addrset_hash(x, cap) (((x) >> 3) % (cap))

int addrset_insert_raw(void **list, size_t cap, void *addr) {
	const size_t hash = addrset_hash((size_t) addr, cap);
	
	for (size_t i = 0; i < cap; i++) {
		const size_t j = (hash + i) % cap;
		
		if (!list[j]) {
			list[j] = addr;
			return 0;
		}
	}
	
	return 1;
}

int addrset_expand(addrset_t *self) {
	size_t newCap = self->capacity << 1;
	
	void **newList = malloc(sizeof *self->list * newCap);
	
	if (!newList) {
		return 1;
	}
	
	memset(newList, 0, sizeof *self->list * newCap);
	
	for (size_t i = 0; i < self->capacity; i++) {
		if (self->list[i]) {
			addrset_insert_raw(newList, newCap, self->list[i]);
		}
	}
	
	free(self->list);
	self->capacity = newCap;
	self->list = newList;
	
	return 0;
}

int addrset_raw_getindex(addrset_t *self, void *address) {
	const size_t hash = addrset_hash((size_t) address, self->capacity);
	
	for (size_t i = 0; i < self->capacity; i++) {
		const size_t j = (hash + i) % self->capacity;
		
		if (self->list[j] == address) {
			return j;
		}
	}
	
	return -1;
}

int addrset_contains(addrset_t *self, void *address) {
	return addrset_raw_getindex(self, address) != -1;
}

int addrset_add(addrset_t *self, void *address) {
	if (self->count >= ((self->capacity >> 1) + (self->capacity >> 2))) {
		if (addrset_expand(self)) {
			return 1;
		}
	}
	
	int ret = addrset_insert_raw(self->list, self->capacity, address);
	
	if (ret) {
		return 1;
	}
	else {
		self->count++;
		return 0;
	}
}

void addrset_remove(addrset_t *self, void *address) {
	int i = addrset_raw_getindex(self, address);
	
	if (i > 0) {
		self->list[i] = NULL;
	}
}
