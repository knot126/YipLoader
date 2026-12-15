#ifndef CM_PTHREAD_H
#define CM_PTHREAD_H

#include <stdint.h>
#include <stddef.h>

typedef void (*android_pthread_cleanup_func_t)(void*);

#if defined(__LP64__)
#define __RESERVED_INITIALIZER , {0}
#else
#define __RESERVED_INITIALIZER
#endif

typedef struct {
	int volatile value;
	#ifdef __LP64__
	char __reserved[36];
	#endif
} android_pthread_mutex_t;

#define  ANDROID_PTHREAD_MUTEX_INIT_VALUE            0
#define  ANDROID_PTHREAD_RECURSIVE_MUTEX_INIT_VALUE  0x4000
#define  ANDROID_PTHREAD_ERRORCHECK_MUTEX_INIT_VALUE 0x8000

#define  ANDROID_PTHREAD_MUTEX_INITIALIZER             {ANDROID_PTHREAD_MUTEX_INIT_VALUE __RESERVED_INITIALIZER}
#define  ANDROID_PTHREAD_RECURSIVE_MUTEX_INITIALIZER   {ANDROID_PTHREAD_RECURSIVE_MUTEX_INIT_VALUE __RESERVED_INITIALIZER}
#define  ANDROID_PTHREAD_ERRORCHECK_MUTEX_INITIALIZER  {ANDROID_PTHREAD_ERRORCHECK_MUTEX_INIT_VALUE __RESERVED_INITIALIZER}

enum {
	ANDROID_PTHREAD_MUTEX_NORMAL = 0,
	ANDROID_PTHREAD_MUTEX_RECURSIVE = 1,
	ANDROID_PTHREAD_MUTEX_ERRORCHECK = 2,
	
	ANDROID_PTHREAD_MUTEX_ERRORCHECK_NP = ANDROID_PTHREAD_MUTEX_ERRORCHECK,
	ANDROID_PTHREAD_MUTEX_RECURSIVE_NP  = ANDROID_PTHREAD_MUTEX_RECURSIVE,
	
	ANDROID_PTHREAD_MUTEX_DEFAULT = ANDROID_PTHREAD_MUTEX_NORMAL
};

typedef struct {
	int volatile value;
	#ifdef __LP64__
	char __reserved[44];
	#endif
} android_pthread_cond_t;

#define ANDROID_PTHREAD_COND_INITIALIZER  {0 __RESERVED_INITIALIZER}

typedef struct {
	uint32_t flags;
	void* stack_base;
	size_t stack_size;
	size_t guard_size;
	int32_t sched_policy;
	int32_t sched_priority;
	#ifdef __LP64__
	char __reserved[16];
	#endif
} android_pthread_attr_t;

typedef long android_pthread_mutexattr_t;
typedef long android_pthread_condattr_t;

typedef long android_pthread_rwlockattr_t;


typedef struct {
	#if !defined(__LP64__)
	android_pthread_mutex_t __unused_lock;
	android_pthread_cond_t __unused_cond;
	#endif
	volatile int32_t state; // 0=unlock, -1=writer lock, +n=reader lock
	volatile int32_t writer_thread_id;
	volatile int32_t pending_readers;
	volatile int32_t pending_writers;
	int32_t attr;
	#ifdef __LP64__
	char __reserved[36];
	#else
	char __reserved[12];
	#endif
} android_pthread_rwlock_t;

#ifdef __LP64__
#define ANDROID_PTHREAD_RWLOCK_INITIALIZER  { 0, 0, 0, 0, 0, { 0 } }
#else
#define ANDROID_PTHREAD_RWLOCK_INITIALIZER  { ANDROID_PTHREAD_MUTEX_INITIALIZER, ANDROID_PTHREAD_COND_INITIALIZER, 0, 0, 0, 0, 0, { 0 } }
#endif

typedef int android_pthread_key_t;
typedef long android_pthread_t;

typedef volatile int android_pthread_once_t;

#define ANDROID_PTHREAD_ONCE_INIT 0

/**
 * TODO
 * Not really sure what to do here - we'll need to do work to support 16K pages
 * at some point. I'd like to run the ARM64 version on my M1 macbook air :)
 */
#define ANDROID_PTHREAD_PAGE_SIZE 4096

#if defined(__LP64__)
#define ANDROID_PTHREAD_STACK_MIN (4 * ANDROID_PTHREAD_PAGE_SIZE)
#else
#define ANDROID_PTHREAD_STACK_MIN (2 * ANDROID_PTHREAD_PAGE_SIZE)
#endif

#define ANDROID_PTHREAD_CREATE_DETACHED  0x00000001
#define ANDROID_PTHREAD_CREATE_JOINABLE  0x00000000

#define ANDROID_PTHREAD_PROCESS_PRIVATE  0
#define ANDROID_PTHREAD_PROCESS_SHARED   1

#define ANDROID_PTHREAD_SCOPE_SYSTEM     0
#define ANDROID_PTHREAD_SCOPE_PROCESS    1

typedef struct {
	volatile unsigned int count;
	#ifdef __LP64__
	int __reserved[3];
	#endif
} android_sem_t;

#endif
