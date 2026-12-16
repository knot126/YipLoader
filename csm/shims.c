/**
 * This module contains all of the functions that are called in place of the
 * system functions.
 */

#define _GNU_SOURCE

#include <inttypes.h>
#include <time.h>
#include <locale.h>
#include <semaphore.h>
#include <pthread.h>
#include <stdio.h>
#include <dirent.h>
#include <setjmp.h>
#include <sys/types.h>
#include <unistd.h>
#include <math.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>
#include <sys/time.h>
#include <sys/stat.h>
#include <fcntl.h>

#ifndef _WIN32
	#include <dlfcn.h>
	#include <netdb.h>
	#include <link.h>
	#include <sys/mman.h>
	#include <execinfo.h>
#else
	#define WIN32_LEAN_AND_MEAN
	#include <windows.h>
	#define PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP PTHREAD_RECURSIVE_MUTEX_INITIALIZER
	#define PTHREAD_ERRORCHECK_MUTEX_INITIALIZER_NP PTHREAD_ERRORCHECK_MUTEX_INITIALIZER
	#define backtrace(Frames, NumFrames) CaptureStackBackTrace(0, NumFrames, Frames, NULL)
#endif

#include "window.h" // <- must go BEFORE egl stuff because of khrplatform nonsense
#include "android/egl.h"

#include "android/android.h"
#include "asset_manager.h"

#define PREFIX(NAME) cm_shim_ ## NAME

// Use this when it is unknown if a function is fully working
#define UNKNOWN_FUNC(NAME) fprintf(stderr, "[CM] Stub called: " #NAME "()\n")

// Use this when a function is suspected to be broken in some way
#define SUS(NAME) fprintf(stderr, "[CM] Possibly broken function called: " #NAME "()\n")

// Helper macro for creating structures that replace opaque android strctures
// with a custom structure. This is useful when a structure is passed in that
// has opaque members but not opaque size, such as with pthreads. It
// automatically makes sure that the structure will fit.
#define COMPAT_STRUCTURE(NATIVE_NAME, MEMBERS) typedef struct cm_ ## NATIVE_NAME MEMBERS cm_ ## NATIVE_NAME;\
_Static_assert(sizeof(cm_ ## NATIVE_NAME) <= sizeof(android_ ## NATIVE_NAME), "Compatiblity layer structure for " #NATIVE_NAME " is too big!");

// DEPRECATED
#define MUTEXFIX(p) get_real_mutex(p)
#define EXTRA_UNREF(T, NAME) ( *(T **)(NAME) )

// For basically any function like printf() or scanf(), you can use this to do
// the shim implementation.
#define PRINTF_LIKE_VARARG_WRAPPER(VFUNC, LASTPRM, ...) { \
	va_list args; \
	va_start(args, LASTPRM); \
	int retval = VFUNC(__VA_ARGS__, args); \
	va_end(args); \
	return retval; \
}

// pthread is a bitch
#define ASSERT_PTHREAD_TYPE_SIZE(STRUCT) _Static_assert(sizeof(STRUCT) <= sizeof(android_ ## STRUCT), "pthread type " #STRUCT " is larger on native!!")

//#if !defined(__LP64__) && !defined(_WIN32)
// #define NEED_PTHREAD_COMPAT 1

COMPAT_STRUCTURE(pthread_mutex_t, {
	union {
		pthread_mutex_t *mutex;
		int value;
	};
})

COMPAT_STRUCTURE(pthread_cond_t, {
	pthread_cond_t *cond;
})

COMPAT_STRUCTURE(pthread_attr_t, {
	pthread_attr_t *attr;
})

COMPAT_STRUCTURE(sem_t, {
	sem_t *sem;
})

// COMPAT_STRUCTURE(pthread_rwlock_t, {
// 	pthread_rwlock_t *rwlock;
// })

// COMPAT_STRUCTURE(pthread_rwlockattr_t, {
// 	pthread_rwlockattr_t *rwlockattr;
// })
/*#else
ASSERT_PTHREAD_TYPE_SIZE(pthread_mutex_t);
ASSERT_PTHREAD_TYPE_SIZE(pthread_cond_t);
ASSERT_PTHREAD_TYPE_SIZE(pthread_attr_t);
ASSERT_PTHREAD_TYPE_SIZE(pthread_rwlock_t);
ASSERT_PTHREAD_TYPE_SIZE(pthread_rwlockattr_t);*/
//#endif

ASSERT_PTHREAD_TYPE_SIZE(pthread_mutexattr_t);
ASSERT_PTHREAD_TYPE_SIZE(pthread_condattr_t);
ASSERT_PTHREAD_TYPE_SIZE(pthread_key_t);
ASSERT_PTHREAD_TYPE_SIZE(pthread_t);
ASSERT_PTHREAD_TYPE_SIZE(pthread_once_t);

pthread_mutex_t *cm_get_mutex(cm_pthread_mutex_t *param) {
	/**
	 * Get the real value of a mutex. Because mutexes can and are "initialised"
	 * statically, we need special logic to handle them.
	 */
	
	pthread_mutex_t *mutex = param->mutex;
	
	switch (param->value) {
		case ANDROID_PTHREAD_MUTEX_INIT_VALUE: {
			fprintf(stderr, "[CM] Init static mutex\n");
			mutex = malloc(sizeof *mutex);
			*mutex = (pthread_mutex_t) PTHREAD_MUTEX_INITIALIZER;
			param->mutex = mutex;
			break;
		}
		case ANDROID_PTHREAD_RECURSIVE_MUTEX_INIT_VALUE: {
			fprintf(stderr, "[CM] Init static recursive mutex\n");
			mutex = malloc(sizeof *mutex);
			*mutex = (pthread_mutex_t) PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP;
			param->mutex = mutex;
			break;
		}
		case ANDROID_PTHREAD_ERRORCHECK_MUTEX_INIT_VALUE: {
			fprintf(stderr, "[CM] Init static errorcheck mutex\n");
			mutex = malloc(sizeof *mutex);
			*mutex = (pthread_mutex_t) PTHREAD_ERRORCHECK_MUTEX_INITIALIZER_NP;
			param->mutex = mutex;
			break;
		}
	}
	
	return mutex;
}

static struct android_tm cm_from_system_tm(const struct tm *in) {
	struct android_tm out;
	out.tm_sec = in->tm_sec;
	out.tm_min = in->tm_min;
	out.tm_hour = in->tm_hour;
	out.tm_mday = in->tm_mday;
	out.tm_mon = in->tm_mon;
	out.tm_year = in->tm_year;
	out.tm_wday = in->tm_wday;
	out.tm_yday = in->tm_yday;
	out.tm_isdst = in->tm_isdst;
	#ifndef _WIN32
	out.tm_gmtoff = in->tm_gmtoff;
	out.tm_zone = in->tm_zone;
	#else
	out.tm_gmtoff = 0;
	out.tm_zone = "";
	#endif
	return out;
}

static struct tm cm_from_android_tm(const struct android_tm *in) {
	struct tm out;
	out.tm_sec = in->tm_sec;
	out.tm_min = in->tm_min;
	out.tm_hour = in->tm_hour;
	out.tm_mday = in->tm_mday;
	out.tm_mon = in->tm_mon;
	out.tm_year = in->tm_year;
	out.tm_wday = in->tm_wday;
	out.tm_yday = in->tm_yday;
	out.tm_isdst = in->tm_isdst;
	#ifndef _WIN32
	out.tm_gmtoff = in->tm_gmtoff;
	out.tm_zone = in->tm_zone;
	#endif
	return out;
}

static struct android_stat cm_from_system_stat(const struct stat *in) {
	struct android_stat out;
	out.st_dev = in->st_dev;
	out.st_ino = in->st_ino;
	out.st_mode = in->st_mode;
	out.st_nlink = in->st_nlink;
	out.st_uid = in->st_uid;
	out.st_gid = in->st_gid;
	out.st_rdev = in->st_rdev;
	out.st_size = in->st_size;
#ifndef _WIN32
	out.st_blksize = in->st_blksize;
	out.st_blocks = in->st_blocks;
#else
	out.st_blksize = 0;
	out.st_blocks = 0;
#endif
	out.st_atime_ = in->st_atime;
	out.st_mtime_ = in->st_mtime;
	out.st_ctime_ = in->st_ctime;
	out.st_atime_nsec = 1000000000L * in->st_atime;
	out.st_mtime_nsec = 1000000000L * in->st_mtime;
	out.st_ctime_nsec = 1000000000L * in->st_ctime;
	return out;
}

static struct stat cm_from_android_stat(const struct android_stat *in) {
	struct stat out;
	out.st_dev = in->st_dev;
	out.st_ino = in->st_ino;
	out.st_mode = in->st_mode;
	out.st_nlink = in->st_nlink;
	out.st_uid = in->st_uid;
	out.st_gid = in->st_gid;
	out.st_rdev = in->st_rdev;
	out.st_size = in->st_size;
#ifndef _WIN32
	out.st_blksize = in->st_blksize;
	out.st_blocks = in->st_blocks;
#endif
	out.st_atime = in->st_atime_;
	out.st_mtime = in->st_mtime_;
	out.st_ctime = in->st_ctime_;
#ifndef _WIN32
	out.st_atim.tv_nsec = 0;
	out.st_mtim.tv_nsec = 0;
	out.st_ctim.tv_nsec = 0;
#endif
	return out;
}

#define CM_BACKTRACE_FRAMES 64

ANDROID_ABI void PREFIX(__stack_chk_fail)(void) {
	void *stack_frames[CM_BACKTRACE_FRAMES];
	fprintf(stderr, "*** STACK SMASHING HAS BEEN DETECTED ***\n");
	
#ifndef _WIN32
	const int num_frames = backtrace(stack_frames, CM_BACKTRACE_FRAMES);
#else
	const int num_frames = CaptureStackBackTrace(0, CM_BACKTRACE_FRAMES, stack_frames, NULL);
#endif
	
	for (int i = 0; i < num_frames; i++) {
		fprintf(stderr, "[% 2d] <%p>\n", i, stack_frames[i]);
	}
	
	abort();
}

ANDROID_ABI int PREFIX(closedir)(DIR* param0) {
#ifndef _WIN32
	return closedir(param0);
#else
	return 0;
#endif
}
// --------

ANDROID_ABI DIR* PREFIX(opendir)(const char* param0) {
#ifndef _WIN32
	return opendir(param0);
#else
	return NULL;
#endif
}
// --------

ANDROID_ABI struct dirent* PREFIX(readdir)(DIR* param0) {
#ifndef _WIN32
	return readdir(param0);
#else
	return NULL;
#endif
}
// --------

ANDROID_ABI int PREFIX(sem_wait)(cm_sem_t * param0) {
	SUS(sem_wait);
	return sem_wait(param0->sem);
}
// --------

ANDROID_ABI int PREFIX(sem_post)(cm_sem_t * param0) {
	SUS(sem_post);
	return sem_post(param0->sem);
}
// --------

ANDROID_ABI int PREFIX(sem_destroy)(cm_sem_t * param0) {
	SUS(sem_destroy);
	int ret = sem_destroy(param0->sem);
	free(param0->sem);
	return ret;
}
// --------

ANDROID_ABI int PREFIX(sem_init)(cm_sem_t *sem, int pshared, unsigned int value) {
	SUS(sem_init);
	sem->sem = malloc(sizeof *sem->sem);
	int ret = sem_init(sem->sem, pshared, value);
	return ret;
}
// --------

ANDROID_ABI size_t PREFIX(strftime)(char* param0,  size_t param1,  const char* param2,  const struct android_tm* param3)  {
	struct tm t = cm_from_android_tm(param3);
	return strftime(param0, param1, param2, &t);
}
// --------

ANDROID_ABI double PREFIX(difftime)(time_t param0,  time_t param1)  {
	return difftime(param0, param1);
}
// --------

struct android_tm gTimeInternal;

ANDROID_ABI struct android_tm* PREFIX(gmtime)(const time_t* param0)  {
	struct tm *t = gmtime(param0);
	if (!t) {
		fprintf(stderr, "[CM] system gmtime() returned NULL\n");
		return &gTimeInternal; 
	}
	gTimeInternal = cm_from_system_tm(t);
	return &gTimeInternal;
}
// --------

ANDROID_ABI time_t PREFIX(mktime)(struct android_tm* param0)  {
	struct tm t = cm_from_android_tm(param0);
	return mktime(&t);
}
// --------

ANDROID_ABI clock_t PREFIX(clock)(void)  {
	return clock();
}
// --------

ANDROID_ABI struct android_tm* PREFIX(localtime)(const time_t* param0)  {
	struct tm *t = localtime(param0);
	if (!t) {
		fprintf(stderr, "[CM] system localtime() returned NULL\n");
		return &gTimeInternal;
	}
	gTimeInternal = cm_from_system_tm(t);
	return &gTimeInternal;
}
// --------

ANDROID_ABI time_t PREFIX(time)(time_t* param0)  {
	return time(param0);
}
// --------

ANDROID_ABI char* PREFIX(setlocale)(int param0,  const char* param1) {
	return setlocale(param0, param1);
}
// --------

ANDROID_ABI int PREFIX(pthread_mutex_unlock)(cm_pthread_mutex_t* param0)  {
	return pthread_mutex_unlock(cm_get_mutex(param0));
}
// --------

ANDROID_ABI int PREFIX(pthread_cond_init)(cm_pthread_cond_t* param0,  const pthread_condattr_t* param1)  {
	if (param1) SUS(pthread_cond_init);
	
	param0->cond = malloc(sizeof *param0->cond);
	int ret = pthread_cond_init(param0->cond, param1); // TODO: Make sure pthread_condattr_t is okay
	
	return ret;
}
// --------

ANDROID_ABI int PREFIX(pthread_key_create)(pthread_key_t* param0,  void (*param1)(void*))  {
	SUS(pthread_key_create);
	return pthread_key_create(param0, param1);
}
// --------

ANDROID_ABI int PREFIX(pthread_setspecific)(pthread_key_t param0,  const void* param1) {
	SUS(pthread_setspecific);
	return pthread_setspecific(param0, param1);
}
// --------

ANDROID_ABI int PREFIX(pthread_mutexattr_init)(pthread_mutexattr_t* param0)  {
	SUS(pthread_mutexattr_init);
	int ret = pthread_mutexattr_init(param0);
	return ret;
}
// --------

ANDROID_ABI void PREFIX(__pthread_cleanup_pop)(void* param0,  int param1) {
	// TODO See note on __pthread_cleanup_push
	// __pthread_cleanup_pop(param0, param1);
	SUS(__pthread_cleanup_pop);
}

// --------

ANDROID_ABI int PREFIX(pthread_attr_init)(cm_pthread_attr_t* param0)  {
	SUS(pthread_attr_init);
	
	param0->attr = malloc(sizeof *param0->attr); // TODO gets leaked
	int ret = pthread_attr_init(param0->attr);
	return ret;
}
// --------

ANDROID_ABI int PREFIX(pthread_key_delete)(pthread_key_t param0) {
	SUS(pthread_key_delete);
	return pthread_key_delete(param0);
}
// --------

ANDROID_ABI int PREFIX(pthread_attr_setstacksize)(cm_pthread_attr_t* param0,  size_t stack_size)  {
	fprintf(stderr, "[CM] pthread_attr_setstacksize stack_size=0x%x (%d KiB)\n", stack_size, stack_size >> 10);
	if (stack_size < 0x1000000) {
		stack_size = 0x1000000;
	}
	SUS(pthread_attr_setstacksize);
	return pthread_attr_setstacksize(param0->attr, stack_size);
}
// --------

ANDROID_ABI int PREFIX(pthread_attr_setdetachstate)(cm_pthread_attr_t* param0,  int param1)  {
	SUS(pthread_attr_setdetachstate);
	return pthread_attr_setdetachstate(param0->attr, param1);
}
// --------

ANDROID_ABI int PREFIX(pthread_create)(pthread_t* param0, cm_pthread_attr_t const* param1,  void *(*param2)(void*),  void* param3)  {
	SUS(pthread_create);
	
	int ret = pthread_create(param0, param1->attr, param2, param3);
	return ret;
}
// --------

ANDROID_ABI void* PREFIX(pthread_getspecific)(pthread_key_t param0) {
	SUS(pthread_getspecific);
	return pthread_getspecific(param0);
}
// --------

ANDROID_ABI void PREFIX(__pthread_cleanup_push)(void* pthread_cleanup_struct,  android_pthread_cleanup_func_t param1,  void* param2) {
	// TODO smash hit doesn't really need it for anything important and
	// implementing is very complex because the function can (and often is)
	// a macro that declares a local variable.
	// __pthread_cleanup_push(c, param1, param2);
	SUS(__pthread_cleanup_push);
}

// --------

ANDROID_ABI int PREFIX(pthread_cond_destroy)(cm_pthread_cond_t* param0)  {
	SUS(pthread_cond_destroy);
	int ret = pthread_cond_destroy(param0->cond);
	free(param0->cond);
	return ret;
}
// --------

ANDROID_ABI int PREFIX(pthread_cond_wait)(cm_pthread_cond_t* param0, cm_pthread_mutex_t* param1)  {
	// SUS(pthread_cond_wait);
	return pthread_cond_wait(param0->cond, cm_get_mutex(param1));
}
// --------

typedef long android_pthread_t;

ANDROID_ABI android_pthread_t PREFIX(pthread_self)(void)  {
	return (android_pthread_t) pthread_self();
}
// --------

ANDROID_ABI int PREFIX(pthread_mutex_destroy)(cm_pthread_mutex_t* param0)  {
	SUS(pthread_mutex_destroy);
	int ret = pthread_mutex_destroy(cm_get_mutex(param0));
	free(param0->mutex);
	return ret;
}
// --------

ANDROID_ABI int PREFIX(pthread_once)(pthread_once_t* param0,  void (*param1)(void) ANDROID_ABI)  {
	SUS(pthread_once);
	return pthread_once(param0, param1);
}
// --------

ANDROID_ABI int PREFIX(pthread_mutex_init)(cm_pthread_mutex_t* param0,  const pthread_mutexattr_t* param1)  {
	SUS(pthread_mutex_init);
	param0->mutex = malloc(sizeof *param0->mutex);
	int ret = pthread_mutex_init(param0->mutex, param1);
	return ret;
}
// --------

ANDROID_ABI int PREFIX(pthread_mutexattr_settype)(pthread_mutexattr_t* param0,  int param1)  {
	SUS(pthread_mutexattr_settype);
	return pthread_mutexattr_settype(param0, param1);
}
// --------

ANDROID_ABI int PREFIX(pthread_mutex_lock)(cm_pthread_mutex_t* param0)  {
	// SUS(pthread_mutex_lock);
	return pthread_mutex_lock(cm_get_mutex(param0));
}
// --------

ANDROID_ABI int PREFIX(pthread_cond_broadcast)(cm_pthread_cond_t* param0)  {
	// SUS(pthread_cond_broadcast);
	return pthread_cond_broadcast(param0->cond);
}
// --------

ANDROID_ABI int PREFIX(pthread_mutex_trylock)(cm_pthread_mutex_t* param0)  {
	SUS(pthread_mutex_trylock);
	return pthread_mutex_trylock(param0->mutex);
}
// --------

ANDROID_ABI void PREFIX(__assert2)(const char * param0,  int param1,  const char * param2,  const char * param3)  {
	// TODO what the hell is this
	// __assert2(param0, param1, param2, param3);
}
// --------

ANDROID_ABI int PREFIX(dl_iterate_phdr)(int (*param0)(struct android_dl_phdr_info*, size_t, void*), void* param1) {
	// TODO: We don't really need it since its only use for exceptions
	return -1;
}
// --------

ANDROID_ABI double PREFIX(modf)(double param0,  double * param1)  {
	return modf(param0, param1);
}
// --------

ANDROID_ABI float PREFIX(logf)(float param0)  {
	return logf(param0);
}
// --------

ANDROID_ABI double PREFIX(acos)(double param0)  {
	return acos(param0);
}
// --------

ANDROID_ABI float PREFIX(asinf)(float param0)  {
	return asinf(param0);
}
// --------

ANDROID_ABI float PREFIX(powf)(float param0,  float param1)  {
	return powf(param0, param1);
}
// --------

ANDROID_ABI double PREFIX(cosh)(double param0)  {
	return cosh(param0);
}
// --------

ANDROID_ABI double PREFIX(pow)(double param0,  double param1)  {
	return pow(param0, param1);
}
// --------

ANDROID_ABI double PREFIX(exp)(double param0)  {
	return exp(param0);
}
// --------

ANDROID_ABI double PREFIX(atan2)(double param0,  double param1)  {
	return atan2(param0, param1);
}
// --------

ANDROID_ABI double PREFIX(ldexp)(double param0,  int param1)  {
	return ldexp(param0, param1);
}
// --------

ANDROID_ABI float PREFIX(sinf)(float param0)  {
	return sinf(param0);
}
// --------

ANDROID_ABI double PREFIX(sin)(double param0)  {
	return sin(param0);
}
// --------

ANDROID_ABI float PREFIX(cosf)(float param0)  {
	return cosf(param0);
}
// --------

ANDROID_ABI double PREFIX(atan)(double param0)  {
	return atan(param0);
}
// --------

ANDROID_ABI float PREFIX(atan2f)(float param0,  float param1)  {
	return atan2f(param0, param1);
}
// --------

ANDROID_ABI float PREFIX(expf)(float param0)  {
	return expf(param0);
}
// --------

ANDROID_ABI double PREFIX(cos)(double param0)  {
	return cos(param0);
}
// --------

ANDROID_ABI double PREFIX(sinh)(double param0)  {
	return sinh(param0);
}
// --------

ANDROID_ABI double PREFIX(fmod)(double param0,  double param1)  {
	return fmod(param0, param1);
}
// --------

ANDROID_ABI double PREFIX(asin)(double param0)  {
	return asin(param0);
}
// --------

ANDROID_ABI float PREFIX(ceilf)(float param0)  {
	return ceilf(param0);
}
// --------

ANDROID_ABI double PREFIX(rint)(double param0)  {
	return rint(param0);
}
// --------

ANDROID_ABI float PREFIX(tanf)(float param0)  {
	return tanf(param0);
}
// --------

ANDROID_ABI double PREFIX(sqrt)(double param0)  {
	return sqrt(param0);
}
// --------

ANDROID_ABI double PREFIX(log10)(double param0)  {
	return log10(param0);
}
// --------

ANDROID_ABI double PREFIX(tanh)(double param0)  {
	return tanh(param0);
}
// --------

ANDROID_ABI double PREFIX(floor)(double param0)  {
	return floor(param0);
}
// --------

ANDROID_ABI double PREFIX(log)(double param0)  {
	return log(param0);
}
// --------

ANDROID_ABI float PREFIX(log10f)(float param0)  {
	return log10f(param0);
}
// --------

ANDROID_ABI double PREFIX(ceil)(double param0)  {
	return ceil(param0);
}
// --------

ANDROID_ABI float PREFIX(acosf)(float param0)  {
	return acosf(param0);
}
// --------

ANDROID_ABI float PREFIX(sqrtf)(float param0)  {
	return sqrtf(param0);
}
// --------

ANDROID_ABI double PREFIX(tan)(double param0)  {
	return tan(param0);
}
// --------

ANDROID_ABI double PREFIX(frexp)(double param0,  int * param1)  {
	return frexp(param0, param1);
}
// --------

ANDROID_ABI float PREFIX(floorf)(float param0)  {
	return floorf(param0);
}
// --------

ANDROID_ABI volatile int* PREFIX(__errno)(void)  {
	return &errno;
}
// --------

ANDROID_ABI void PREFIX(exit)(int param0) {
	exit(param0);
}
// --------

ANDROID_ABI int PREFIX(atoi)(const char* param0)  {
	return atoi(param0);
}
// --------

ANDROID_ABI double PREFIX(strtod)(const char* param0,  char** param1)  {
	return strtod(param0, param1);
}
// --------

#ifdef _WIN32
typedef struct Rand48Impl {
	uint64_t n; // seed value
	uint64_t a;
	uint64_t c;
} Rand48Impl;

Rand48Impl gRand48;
#endif

ANDROID_ABI void PREFIX(srand48)(long param0) {
#ifndef _WIN32
	srand48(param0);
#else
	gRand48.n = (((uint64_t) param0) << 16) | 0x330E;
	gRand48.a = 0x5DEECE66DLL;
	gRand48.c = 0xBLL;
#endif
}
// --------

ANDROID_ABI unsigned long PREFIX(strtoul)(const char * param0,  char ** param1,  int param2) {
	return strtoul(param0, param1, param2);
}
// --------

ANDROID_ABI long PREFIX(strtol)(const char * param0,  char ** param1,  int param2) {
	return strtol(param0, param1, param2);
}
// --------

ANDROID_ABI char* PREFIX(getenv)(const char* param0) {
	return getenv(param0);
}
// --------

ANDROID_ABI void PREFIX(qsort)(void * param0,  size_t param1,  size_t param2,  int (*param3)(const void *,  const void *)) {
	qsort(param0, param1, param2, param3);
}
// --------

ANDROID_ABI long PREFIX(lrand48)(void) {
#ifndef _WIN32
	return lrand48();
#else
	gRand48.n = (gRand48.a * gRand48.n + gRand48.c) & 0xffffffffffffL;
	return (long) gRand48.n;
#endif
}
// --------

ANDROID_ABI long long PREFIX(atoll)(const char* param0)  {
	return atoll(param0);
}
// --------

ANDROID_ABI void PREFIX(abort)(void) {
	abort();
}
// --------

ANDROID_ABI size_t PREFIX(strlen)(const char * param0)  {
	return strlen(param0);
}
// --------

ANDROID_ABI size_t PREFIX(strnlen)(const char * param0,  size_t param1)  {
	return strnlen(param0, param1);
}
// --------

ANDROID_ABI void* PREFIX(memmove)(void * param0,  const void * param1,  size_t param2) {
	return memmove(param0, param1, param2);
}
// --------

ANDROID_ABI const char* PREFIX(strrchr)(const char * param0,  int param1)  {
	return strrchr(param0, param1);
}
// --------

ANDROID_ABI int PREFIX(strcoll)(const char * param0,  const char * param1)  {
	return strcoll(param0, param1);
}
// --------

ANDROID_ABI const void* PREFIX(memchr)(const void * param0,  int param1,  size_t param2)  {
	return memchr(param0, param1, param2);
}
// --------

ANDROID_ABI char* PREFIX(strcat)(char*  param0,  const char*  param1) {
	return strcat(param0, param1);
}
// --------

ANDROID_ABI const char* PREFIX(strpbrk)(const char * param0,  const char * param1)  {
	return strpbrk(param0, param1);
}
// --------

ANDROID_ABI const char* PREFIX(strstr)(const char * param0,  const char * param1)  {
	return strstr(param0, param1);
}
// --------

ANDROID_ABI int PREFIX(strncmp)(const char * param0,  const char * param1,  size_t param2)  {
	return strncmp(param0, param1, param2);
}
// --------

ANDROID_ABI size_t PREFIX(strcspn)(const char * param0,  const char * param1)  {
	return strcspn(param0, param1);
}
// --------

ANDROID_ABI char* PREFIX(strerror)(int param0) {
	return strerror(param0);
}
// --------

ANDROID_ABI int PREFIX(strcmp)(const char * param0,  const char * param1)  {
	return strcmp(param0, param1);
}
// --------

ANDROID_ABI char* PREFIX(strcpy)(char*  param0,  const char*  param1) {
	return strcpy(param0, param1);
}
// --------

ANDROID_ABI void* PREFIX(memcpy)(void*  param0,  const void*  param1,  size_t param2) {
	return memcpy(param0, param1, param2);
}
// --------

ANDROID_ABI int PREFIX(memcmp)(const void * param0,  const void * param1,  size_t param2)  {
	return memcmp(param0, param1, param2);
}
// --------

ANDROID_ABI const char* PREFIX(strchr)(const char * param0,  int param1)  {
	return strchr(param0, param1);
}
// --------

ANDROID_ABI char* PREFIX(strncat)(char*  param0,  const char*  param1,  size_t param2) {
	return strncat(param0, param1, param2);
}
// --------

ANDROID_ABI char* PREFIX(strncpy)(char*  param0,  const char*  param1,  size_t param2) {
	return strncpy(param0, param1, param2);
}
// --------

ANDROID_ABI void* PREFIX(memset)(void * param0,  int param1,  size_t param2) {
	return memset(param0, param1, param2);
}
// --------

ANDROID_ABI struct hostent *PREFIX(gethostbyname)(const char * param0) {
	SUS(gethostbyname);
#ifndef _WIN32
	return gethostbyname(param0);
#else
	return NULL;
#endif
}
// --------

ANDROID_ABI int PREFIX(getnameinfo)(const struct android_sockaddr * param0,  android_socklen_t param1,  char * param2,  size_t param3,  char * param4,  size_t param5,  int param6) {
	SUS(getnameinfo);
#ifndef _WIN32
	return getnameinfo((const void *) param0, (socklen_t) param1, param2, param3, param4, param5, param6);
#else
	return -1;
#endif
}
// --------

ANDROID_ABI void* PREFIX(dlsym)(void* handle, const char* symbol) {
	return NULL;//return dlsym(handle, symbol);
}
// --------

ANDROID_ABI int PREFIX(dlclose)(void* handle) {
	//return dlclose(handle);
	return 0;
}
// --------

ANDROID_ABI void* PREFIX(dlopen)(const char* filename, int flag) {
	//return dlopen(filename, flag);
	return NULL;
}
// --------

ANDROID_ABI int PREFIX(open)(const char* param0, int param1, mode_t mode) /* this was varadic but it should be fine like this */ {
	// TODO
	// return open(param0, param1, param2);
	SUS(open);
	return open(param0, param1, mode);
}
// --------

union fcntl_last_arg {
	int asInt;
	void *asPtr;
};

ANDROID_ABI int PREFIX(fcntl)(int param0, int param1, union fcntl_last_arg arg) /* same here */ {
	// TODO make sure this is actually okay i think amybe no
	SUS(fcntl);
#ifndef _WIN32
	return fcntl(param0, param1, arg.asPtr);
#else
	return -1;
#endif
}
// --------

ANDROID_ABI int PREFIX(unlink)(const char* param0) {
	return unlink(param0);
}
// --------

ANDROID_ABI int PREFIX(dup)(int param0) {
	return dup(param0);
}
// --------

ANDROID_ABI int PREFIX(rmdir)(const char * param0) {
	return rmdir(param0);
}
// --------

ANDROID_ABI int PREFIX(pipe)(int * param0) {
#ifndef _WIN32
	return pipe(param0);
#else
	return -1;
#endif
}
// --------

ANDROID_ABI pid_t PREFIX(getpid)(void) {
	SUS(getpid);
	return getpid();
}
// --------

ANDROID_ABI ssize_t PREFIX(pwrite)(int fd,  const void * buf,  size_t size,  off_t offset) {
#ifndef _WIN32
	return pwrite(fd, buf, size, offset);
#else
	off_t current = lseek(fd, SEEK_CUR, 0);
	
	if (lseek(fd, SEEK_SET, offset) == -1) {
		return -1;
	}
	
	ssize_t ret = write(fd, buf, size);
	
	if (lseek(fd, SEEK_SET, current) == -1) {
		return -1;
	}
	
	return ret;
#endif
}
// --------

ANDROID_ABI ssize_t PREFIX(read)(int param0,  void * param1,  size_t param2) {
	return read(param0, param1, param2);
}
// --------

ANDROID_ABI ssize_t PREFIX(pread)(int fd,  void * buf,  size_t size,  off_t offset) {
#ifndef _WIN32
	return pread(fd, buf, size, offset);
#else
	off_t current = lseek(fd, SEEK_CUR, 0);
	
	if (lseek(fd, SEEK_SET, offset) == -1) {
		return -1;
	}
	
	ssize_t ret = read(fd, buf, size);
	
	if (lseek(fd, SEEK_SET, current) == -1) {
		return -1;
	}
	
	return ret;
#endif
}
// --------

ANDROID_ABI char *PREFIX(getcwd)(char * param0,  size_t param1) {
	return getcwd(param0, param1);
}
// --------

ANDROID_ABI ssize_t PREFIX(write)(int param0,  const void * param1,  size_t param2) {
	return write(param0, param1, param2);
}
// --------

ANDROID_ABI int PREFIX(usleep)(useconds_t param0) {
	// fprintf(stderr, "[CM] usleep(%u)\n", param0);
	return usleep(param0);
}
// --------

ANDROID_ABI int PREFIX(close)(int param0) {
	return close(param0);
}
// --------

ANDROID_ABI int PREFIX(ftruncate)(int param0,  off_t param1) {
	return ftruncate(param0, param1);
}
// --------

#define HEAP_CORRUPTION_CHECK

// #include "addrset.h"

// addrset_t *checked_blocks;

#ifdef HEAP_CORRUPTION_CHECK
#define GUARD_BYTES 0x200
#define STACK_TRACE_SIZE 8
#define STACK_TRACE_SIZE_BYTES ((sizeof (void *) * STACK_TRACE_SIZE))
#define BYTE_COUNT_ALIGN 0x10
#define NATIVE_MAGIC 0xdeadbeefbadf00dLL

void *heap_alloc_checked(size_t byte_count) {
	// if (!checked_blocks) {
	// 	checked_blocks = addrset_new(64);
	// }
	
	// Alloc memory
	if (byte_count == 0) {
		return NULL;
	}
	
	void *memory = malloc(BYTE_COUNT_ALIGN + byte_count + GUARD_BYTES + STACK_TRACE_SIZE_BYTES);
	
	if (!memory) {
		return NULL;
	}
	
	*(size_t *)(memory) = byte_count;
	*(uint64_t *)(memory + 8) = NATIVE_MAGIC;
	void *p = memory + BYTE_COUNT_ALIGN;
	
	memset(p + byte_count + GUARD_BYTES, 0, STACK_TRACE_SIZE_BYTES);
	backtrace(p + byte_count + GUARD_BYTES, STACK_TRACE_SIZE);
	
	memset(p + byte_count, 0x5a, GUARD_BYTES);
	
	return p;
}

static int backwards_compare(uint8_t *t, size_t size, uint8_t byte) {
	for (int i = size; i > 0; i--) {
		if (t[i - 1] != byte) {
			return i;
		}
	}
	
	return 0;
}

void heap_free_checked(void *p) {
	if (!p) {
		return;
	}
	
	void *memory = (p - BYTE_COUNT_ALIGN);
	size_t byte_count = *((size_t *) memory);
	
	if (*((uint64_t *) (memory + 8)) != NATIVE_MAGIC) {
		free(p);
		return;
	}
	
	int corrupt = backwards_compare(p + byte_count, GUARD_BYTES, 0x5a);
	
	if (corrupt) {
		void **frames = (void **)(p + byte_count + GUARD_BYTES);
		
		fprintf(stderr, "[MemCheck] Detected at least 0x%x corrupt bytes for memory block <%p>\n", corrupt, p);
		
		if (corrupt >= GUARD_BYTES) {
			fprintf(stderr, "[MemCheck] WARNING: Stack trace may also be corrupt\n");
		}
		
		fprintf(stderr, "[MemCheck] Printing up to last %d stack frames at time of allocation:\n", STACK_TRACE_SIZE);
		
		for (int i = 0; i < STACK_TRACE_SIZE; i++) {
			if (frames[i]) {
				fprintf(stderr, "[MemCheck]      <%p>\n", frames[i]);
			}
			else {
				fprintf(stderr, "[MemCheck]      <early end of stack trace>\n");
				break;
			}
		}
	}
	
	free(memory);
}
#endif

ANDROID_ABI void* PREFIX(malloc)(size_t byte_count)  {
#ifdef HEAP_CORRUPTION_CHECK
	return heap_alloc_checked(byte_count);
#else
	return malloc(byte_count);
#endif
}
// --------

ANDROID_ABI void* PREFIX(realloc)(void* p, size_t byte_count)  {
#ifdef HEAP_CORRUPTION_CHECK
	size_t block_size = p ? (*(size_t *)(p - BYTE_COUNT_ALIGN)) : 0;
	void *newP = heap_alloc_checked(byte_count);
	
	if (!newP) {
		return NULL;
	}
	
	memcpy(newP, p, (byte_count < block_size) ? byte_count : block_size);
	
	heap_free_checked(p);
	
	return newP;
#else
	return realloc(p, byte_count);
#endif
}
// --------

ANDROID_ABI void PREFIX(free)(void* p) {
#ifdef HEAP_CORRUPTION_CHECK
	heap_free_checked(p);
#else
	free(p);
#endif
}
// --------

ANDROID_ABI int PREFIX(sched_yield)(void) {
	return sched_yield();
}
// --------

ANDROID_ABI int PREFIX(setjmp)(jmp_buf param0) {
	// return setjmp(param0);
	// SUS(setjmp);
	return setjmp(param0);
}
// --------

ANDROID_ABI void PREFIX(longjmp)(jmp_buf param0,  int param1) {
	/* why does this seem to work? */
	// longjmp(param0, param1);
	// SUS(longjmp);
	// abort();
	longjmp(param0, param1);
}
// --------

ANDROID_ABI int PREFIX(fseek)(FILE * param0,  long param1,  int param2) {
	return fseek(param0, param1, param2);
}
// --------

ANDROID_ABI int PREFIX(sprintf)(char*  param0,  const char*  param1,  ...)  {
	// SUS(sprintf);
	PRINTF_LIKE_VARARG_WRAPPER(vsprintf, param1, param0, param1);
}
// --------

ANDROID_ABI int PREFIX(setvbuf)(FILE *  param0,  char *  param1,  int param2,  size_t param3) {
	return setvbuf(param0, param1, param2, param3);
}
// --------

ANDROID_ABI char* PREFIX(tmpnam)(char* param0)  {
	return tmpnam(param0);
}
// --------

ANDROID_ABI int PREFIX(fprintf)(FILE *  param0,  const char *  param1,  ...)  {
	// SUS(fprintf);
	PRINTF_LIKE_VARARG_WRAPPER(vfprintf, param1, param0, param1);
}
// --------

ANDROID_ABI int PREFIX(fclose)(FILE * param0) {
	return fclose(param0);
}
// --------

ANDROID_ABI int PREFIX(ungetc)(int param0,  FILE * param1) {
	return ungetc(param0, param1);
}
// --------

ANDROID_ABI long PREFIX(ftell)(FILE * param0) {
	return ftell(param0);
}
// --------

ANDROID_ABI int PREFIX(putc)(int param0,  FILE * param1) {
	return putc(param0, param1);
}
// --------

ANDROID_ABI int PREFIX(fputs)(const char *  param0,  FILE *  param1) {
	return fputs(param0, param1);
}
// --------

ANDROID_ABI size_t PREFIX(fread)(void *  param0,  size_t param1,  size_t param2,  FILE *  param3) {
	return fread(param0, param1, param2, param3);
}
// --------

ANDROID_ABI int PREFIX(putchar)(int param0) {
	return putchar(param0);
}
// --------

ANDROID_ABI void PREFIX(clearerr)(FILE * param0) {
	clearerr(param0);
}
// --------

ANDROID_ABI FILE *PREFIX(fdopen)(int param0,  const char * param1) {
	return fdopen(param0, param1);
}
// --------

ANDROID_ABI FILE *PREFIX(tmpfile)(void) {
	return tmpfile();
}
// --------

ANDROID_ABI int PREFIX(getc)(FILE * param0) {
	return getc(param0);
}
// --------

ANDROID_ABI FILE *PREFIX(fopen)(const char *  param0,  const char *  param1) {
	FILE *file = fopen(param0, param1);
	fprintf(stderr, "[CM] fopen(%s, %s) = %p (errno=%d)\n", param0, param1, file, errno);
	return file;
}
// --------

ANDROID_ABI int PREFIX(fscanf)(FILE *  param0,  const char *  param1,  ...)  {
	// return fscanf(param0, param1, param2);
	// return 0;
	SUS(fscanf);
	PRINTF_LIKE_VARARG_WRAPPER(vfscanf, param1, param0, param1);
}
// --------

ANDROID_ABI size_t PREFIX(fwrite)(const void *  param0,  size_t param1,  size_t param2,  FILE *  param3) {
	return fwrite(param0, param1, param2, param3);
}
// --------

ANDROID_ABI int PREFIX(fflush)(FILE * param0) {
	return fflush(param0);
}
// --------

ANDROID_ABI FILE *PREFIX(freopen)(const char *  param0,  const char *  param1,  FILE *  param2) {
	return freopen(param0, param1, param2);
}
// --------

ANDROID_ABI int PREFIX(rename)(const char* param0,  const char* param1) {
	return rename(param0, param1);
}
// --------

ANDROID_ABI int PREFIX(fputc)(int param0,  FILE * param1) {
	return fputc(param0, param1);
}
// --------

ANDROID_ABI char *PREFIX(fgets)(char *  param0,  int param1,  FILE *  param2) {
	return fgets(param0, param1, param2);
}
// --------

ANDROID_ABI int PREFIX(printf)(const char *  param0,  ...)  {
	// return printf(param0, param1);
	// return 0;
	SUS(printf);
	PRINTF_LIKE_VARARG_WRAPPER(vprintf, param0, param0);
}
// --------

ANDROID_ABI int PREFIX(snprintf)(char *  param0,  size_t param1,  const char *  param2,  ...)  {
	// return snprintf(param0, param1, param2, param3);
	// return 0;
	SUS(snprintf);
	PRINTF_LIKE_VARARG_WRAPPER(vsnprintf, param2, param0, param1, param2);
}
// --------

ANDROID_ABI int PREFIX(sscanf)(const char *  param0,  const char *  param1,  ...)  {
	// return sscanf(param0, param1, param2);
	// return 0;
	SUS(sscanf);
	PRINTF_LIKE_VARARG_WRAPPER(vsscanf, param1, param0, param1);
}
// --------

ANDROID_ABI int PREFIX(remove)(const char * param0) {
	return remove(param0);
}
// --------

ANDROID_ABI void PREFIX(glTexParameterf)(GLenum target, GLenum pname, GLfloat param) {
	glTexParameterf(target, pname, param);
}
// --------

ANDROID_ABI void PREFIX(glColorMask)(GLboolean red, GLboolean green, GLboolean blue, GLboolean alpha) {
	glColorMask(red, green, blue, alpha);
}
// --------

ANDROID_ABI void PREFIX(glClear)(GLbitfield mask) {
	glClear(mask);
}
// --------

ANDROID_ABI void PREFIX(glCullFace)(GLenum mode) {
	glCullFace(mode);
}
// --------

ANDROID_ABI void PREFIX(glBindFramebuffer)(GLenum target, GLuint framebuffer) {
	glBindFramebuffer(target, framebuffer);
}
// --------

ANDROID_ABI GLint PREFIX(glGetAttribLocation)(GLuint program, const GLchar *name) {
	return glGetAttribLocation(program, name);
}
// --------

ANDROID_ABI void PREFIX(glTexImage2D)(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const void *pixels) {
	glTexImage2D(target, level, internalformat, width, height, border, format, type, pixels);
}
// --------

ANDROID_ABI void PREFIX(glDeleteBuffers)(GLsizei n, const GLuint *buffers) {
	glDeleteBuffers(n, buffers);
}
// --------

ANDROID_ABI void PREFIX(glGetIntegerv)(GLenum pname, GLint *data) {
	glGetIntegerv(pname, data);
}
// --------

ANDROID_ABI void PREFIX(glBindTexture)(GLenum target, GLuint texture) {
	glBindTexture(target, texture);
}
// --------

ANDROID_ABI void PREFIX(glDeleteShader)(GLuint shader) {
	glDeleteShader(shader);
}
// --------

ANDROID_ABI void PREFIX(glClearColor)(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha) {
	glClearColor(red, green, blue, alpha);
}
// --------

ANDROID_ABI void PREFIX(glEnableVertexAttribArray)(GLuint index) {
	glEnableVertexAttribArray(index);
}
// --------

ANDROID_ABI GLboolean PREFIX(glIsEnabled)(GLenum cap) {
	return glIsEnabled(cap);
}
// --------

ANDROID_ABI void PREFIX(glDrawArrays)(GLenum mode, GLint first, GLsizei count) {
	glDrawArrays(mode, first, count);
}
// --------

ANDROID_ABI void PREFIX(glGenFramebuffers)(GLsizei n, GLuint *framebuffers) {
	glGenFramebuffers(n, framebuffers);
}
// --------

ANDROID_ABI void PREFIX(glDeleteTextures)(GLsizei n, const GLuint *textures) {
	glDeleteTextures(n, textures);
}
// --------

ANDROID_ABI void PREFIX(glUseProgram)(GLuint program) {
	glUseProgram(program);
}
// --------

ANDROID_ABI void PREFIX(glGenRenderbuffers)(GLsizei n, GLuint *renderbuffers) {
	glGenRenderbuffers(n, renderbuffers);
}
// --------

ANDROID_ABI void PREFIX(glFramebufferRenderbuffer)(GLenum target, GLenum attachment, GLenum renderbuffertarget, GLuint renderbuffer) {
	glFramebufferRenderbuffer(target, attachment, renderbuffertarget, renderbuffer);
}
// --------

ANDROID_ABI void PREFIX(glRenderbufferStorage)(GLenum target, GLenum internalformat, GLsizei width, GLsizei height) {
	glRenderbufferStorage(target, internalformat, width, height);
}
// --------

ANDROID_ABI GLuint PREFIX(glCreateShader)(GLenum type) {
	return glCreateShader(type);
}
// --------

ANDROID_ABI void PREFIX(glBindBuffer)(GLenum target, GLuint buffer) {
	glBindBuffer(target, buffer);
}
// --------

ANDROID_ABI void PREFIX(glDeleteProgram)(GLuint program) {
	glDeleteProgram(program);
}
// --------

ANDROID_ABI void PREFIX(glShaderSource)(GLuint shader, GLsizei count, const GLchar *const*string, const GLint *length) {
	glShaderSource(shader, count, string, length);
}
// --------

ANDROID_ABI void PREFIX(glGetShaderInfoLog)(GLuint shader, GLsizei bufSize, GLsizei *length, GLchar *infoLog) {
	glGetShaderInfoLog(shader, bufSize, length, infoLog);
}
// --------

ANDROID_ABI void PREFIX(glGenBuffers)(GLsizei n, GLuint *buffers) {
	glGenBuffers(n, buffers);
}
// --------

ANDROID_ABI void PREFIX(glBindRenderbuffer)(GLenum target, GLuint renderbuffer) {
	glBindRenderbuffer(target, renderbuffer);
}
// --------

ANDROID_ABI void PREFIX(glPixelStorei)(GLenum pname, GLint param) {
	glPixelStorei(pname, param);
}
// --------

ANDROID_ABI void PREFIX(glDisable)(GLenum cap) {
	glDisable(cap);
}
// --------

ANDROID_ABI GLint PREFIX(glGetUniformLocation)(GLuint program, const GLchar *name) {
	return glGetUniformLocation(program, name);
}
// --------

ANDROID_ABI void PREFIX(glFramebufferTexture2D)(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level) {
	glFramebufferTexture2D(target, attachment, textarget, texture, level);
}
// --------

ANDROID_ABI void PREFIX(glUniform2fv)(GLint location, GLsizei count, const GLfloat *value) {
	glUniform2fv(location, count, value);
}
// --------

ANDROID_ABI void PREFIX(glActiveTexture)(GLenum texture) {
	glActiveTexture(texture);
}
// --------

ANDROID_ABI void PREFIX(glLinkProgram)(GLuint program) {
	glLinkProgram(program);
}
// --------

ANDROID_ABI void PREFIX(glUniformMatrix4fv)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
	glUniformMatrix4fv(location, count, transpose, value);
}
// --------

ANDROID_ABI void PREFIX(glCompileShader)(GLuint shader) {
	glCompileShader(shader);
}
// --------

ANDROID_ABI void PREFIX(glGetShaderiv)(GLuint shader, GLenum pname, GLint *params) {
	glGetShaderiv(shader, pname, params);
}
// --------

ANDROID_ABI void PREFIX(glStencilFunc)(GLenum func, GLint ref, GLuint mask) {
	glStencilFunc(func, ref, mask);
}
// --------

ANDROID_ABI void PREFIX(glUniform1f)(GLint location, GLfloat v0) {
	glUniform1f(location, v0);
}
// --------

ANDROID_ABI void PREFIX(glBlendFunc)(GLenum sfactor, GLenum dfactor) {
	glBlendFunc(sfactor, dfactor);
}
// --------

ANDROID_ABI void PREFIX(glDetachShader)(GLuint program, GLuint shader) {
	glDetachShader(program, shader);
}
// --------

ANDROID_ABI GLenum PREFIX(glCheckFramebufferStatus)(GLenum target) {
	return glCheckFramebufferStatus(target);
}
// --------

ANDROID_ABI void PREFIX(glUniform4f)(GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3) {
	glUniform4f(location, v0, v1, v2, v3);
}
// --------

ANDROID_ABI void PREFIX(glCompressedTexImage2D)(GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLint border, GLsizei imageSize, const void *data) {
	glCompressedTexImage2D(target, level, internalformat, width, height, border, imageSize, data);
}
// --------

ANDROID_ABI const GLubyte * PREFIX(glGetString)(GLenum name) {
	return glGetString(name);
}
// --------

ANDROID_ABI void PREFIX(glAttachShader)(GLuint program, GLuint shader) {
	glAttachShader(program, shader);
}
// --------

ANDROID_ABI void PREFIX(glUniform4fv)(GLint location, GLsizei count, const GLfloat *value) {
	glUniform4fv(location, count, value);
}
// --------

ANDROID_ABI void PREFIX(glUniform3fv)(GLint location, GLsizei count, const GLfloat *value) {
	glUniform3fv(location, count, value);
}
// --------

ANDROID_ABI void PREFIX(glVertexAttribPointer)(GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const void *pointer) {
	glVertexAttribPointer(index, size, type, normalized, stride, pointer);
}
// --------

ANDROID_ABI void PREFIX(glViewport)(GLint x, GLint y, GLsizei width, GLsizei height) {
	glViewport(x, y, width, height);
}
// --------

ANDROID_ABI void PREFIX(glBufferData)(GLenum target, GLsizeiptr size, const void *data, GLenum usage) {
	glBufferData(target, size, data, usage);
}
// --------

ANDROID_ABI void PREFIX(glBufferSubData)(GLenum target, GLintptr offset, GLsizeiptr size, const void *data) {
	glBufferSubData(target, offset, size, data);
}
// --------

ANDROID_ABI void PREFIX(glUniform1i)(GLint location, GLint v0) {
	glUniform1i(location, v0);
}
// --------

ANDROID_ABI void PREFIX(glDisableVertexAttribArray)(GLuint index) {
	glDisableVertexAttribArray(index);
}
// --------

ANDROID_ABI void PREFIX(glLineWidth)(GLfloat width) {
	glLineWidth(width);
}
// --------

ANDROID_ABI void PREFIX(glDrawElements)(GLenum mode, GLsizei count, GLenum type, const void *indices) {
	glDrawElements(mode, count, type, indices);
}
// --------

ANDROID_ABI void PREFIX(glTexParameteri)(GLenum target, GLenum pname, GLint param) {
	glTexParameteri(target, pname, param);
}
// --------

ANDROID_ABI GLenum PREFIX(glGetError)(void) {
	return glGetError();
}
// --------

ANDROID_ABI void PREFIX(glGenTextures)(GLsizei n, GLuint *textures) {
	glGenTextures(n, textures);
}
// --------

ANDROID_ABI GLuint PREFIX(glCreateProgram)(void) {
	return glCreateProgram();
}
// --------

ANDROID_ABI void PREFIX(glDepthMask)(GLboolean flag) {
	glDepthMask(flag);
}
// --------

ANDROID_ABI void PREFIX(glScissor)(GLint x, GLint y, GLsizei width, GLsizei height) {
	glScissor(x, y, width, height);
}
// --------

ANDROID_ABI void PREFIX(glTexSubImage2D)(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLenum type, const void *pixels) {
	glTexSubImage2D(target, level, xoffset, yoffset, width, height, format, type, pixels);
}
// --------

ANDROID_ABI void PREFIX(glStencilOp)(GLenum fail, GLenum zfail, GLenum zpass) {
	glStencilOp(fail, zfail, zpass);
}
// --------

ANDROID_ABI void PREFIX(glEnable)(GLenum cap) {
	glEnable(cap);
}
// --------

ANDROID_ABI void PREFIX(glPolygonOffset)(GLfloat factor, GLfloat units) {
	glPolygonOffset(factor, units);
}
// --------

ANDROID_ABI void PREFIX(AConfiguration_fromAssetManager)(AConfiguration* out, AAssetManager* am) {
	// AConfiguration_fromAssetManager(out, am);
	UNKNOWN_FUNC(AConfiguration_fromAssetManager);
}
// --------

ANDROID_ABI void PREFIX(AConfiguration_delete)(AConfiguration* config) {
	// AConfiguration_delete(config);
	UNKNOWN_FUNC(AConfiguration_delete);
}
// --------

ANDROID_ABI void PREFIX(AConfiguration_getCountry)(AConfiguration* config, char* outCountry) {
	// AConfiguration_getCountry(config, outCountry);
	UNKNOWN_FUNC(AConfiguration_getCountry);
}
// --------

ANDROID_ABI void PREFIX(AConfiguration_getLanguage)(AConfiguration* config, char* outLanguage) {
	// AConfiguration_getLanguage(config, outLanguage);
	UNKNOWN_FUNC(AConfiguration_getLanguage);
}
// --------

ANDROID_ABI AConfiguration* PREFIX(AConfiguration_new)() {
	// return AConfiguration_new();
	UNKNOWN_FUNC(AConfiguration_new);
	return NULL;
}
// --------

ANDROID_ABI void PREFIX(AInputQueue_detachLooper)(AInputQueue* queue) {
	// AInputQueue_detachLooper(queue);
	UNKNOWN_FUNC(AInputQueue_detachLooper);
}
// --------

ANDROID_ABI int32_t PREFIX(AInputQueue_preDispatchEvent)(AInputQueue* queue, AInputEvent* event) {
	// return AInputQueue_preDispatchEvent(queue, event);
	UNKNOWN_FUNC(AInputQueue_preDispatchEvent);
	return 0;
}
// --------

ANDROID_ABI void PREFIX(AInputQueue_finishEvent)(AInputQueue* queue, AInputEvent* event, int handled) {
	// AInputQueue_finishEvent(queue, event, handled);
	UNKNOWN_FUNC(AInputQueue_finishEvent);
}
// --------

ANDROID_ABI float PREFIX(AMotionEvent_getX)(const AInputEvent* motion_event, size_t pointer_index)  {
	// return AMotionEvent_getX(motion_event, pointer_index);
	// UNKNOWN_FUNC(AMotionEvent_getX);
	return motion_event->x;
}
// --------

ANDROID_ABI int32_t PREFIX(AMotionEvent_getAction)(const AInputEvent* motion_event) {
	// return AMotionEvent_getAction(motion_event);
	// UNKNOWN_FUNC(AMotionEvent_getAction);
	return motion_event->action;
}
// --------

ANDROID_ABI void PREFIX(AInputQueue_attachLooper)(AInputQueue* queue, ALooper* looper, int ident, ALooper_callbackFunc callback, void* data) {
	// AInputQueue_attachLooper(queue, looper, ident, callback, data);
	UNKNOWN_FUNC(AInputQueue_attachLooper);
}
// --------

ANDROID_ABI int32_t PREFIX(AInputQueue_getEvent)(AInputQueue* queue, AInputEvent** outEvent) {
	// return AInputQueue_getEvent(queue, outEvent);
	UNKNOWN_FUNC(AInputQueue_getEvent);
	return 0;
}
// --------

ANDROID_ABI int32_t PREFIX(AInputEvent_getType)(const AInputEvent* event) {
	// return AInputEvent_getType(event);
	// UNKNOWN_FUNC(AInputEvent_getType);
	return event->type;
}
// --------

ANDROID_ABI int32_t PREFIX(AMotionEvent_getPointerId)(const AInputEvent* motion_event, size_t pointer_index) {
	// return AMotionEvent_getPointerId(motion_event, pointer_index);
	// UNKNOWN_FUNC(AMotionEvent_getPointerId);
	return 0;
}
// --------

ANDROID_ABI float PREFIX(AMotionEvent_getY)(const AInputEvent* motion_event, size_t pointer_index)  {
	// return AMotionEvent_getY(motion_event, pointer_index);
	// UNKNOWN_FUNC(AMotionEvent_getY);
	return motion_event->y;
}
// --------

ANDROID_ABI int32_t PREFIX(AKeyEvent_getAction)(const AInputEvent* key_event) {
	// return AKeyEvent_getAction(key_event);
	UNKNOWN_FUNC(AKeyEvent_getAction);
	return 0;
}
// --------

ANDROID_ABI int32_t PREFIX(AInputEvent_getSource)(const AInputEvent* event) {
	// return AInputEvent_getSource(event);
	// UNKNOWN_FUNC(AInputEvent_getSource);
	return event->source;
}
// --------

ANDROID_ABI int32_t PREFIX(AKeyEvent_getKeyCode)(const AInputEvent* key_event) {
	// return AKeyEvent_getKeyCode(key_event);
	UNKNOWN_FUNC(AKeyEvent_getKeyCode);
	return 0;
}
// --------

ANDROID_ABI size_t PREFIX(AMotionEvent_getPointerCount)(const AInputEvent* motion_event) {
	// return AMotionEvent_getPointerCount(motion_event);
	// UNKNOWN_FUNC(AMotionEvent_getPointerCount);
	return 1;
}
// --------

ANDROID_ABI int32_t PREFIX(ANativeWindow_setBuffersGeometry)(ANativeWindow* window, int32_t width, int32_t height, int32_t format) {
	// return ANativeWindow_setBuffersGeometry(window, width, height, format);
	UNKNOWN_FUNC(ANativeWindow_setBuffersGeometry);
	return 0;
}
// --------

ANDROID_ABI AAsset* PREFIX(AAssetManager_open)(AAssetManager* mgr, const char* filename, int mode) {
	// return AAssetManager_open(mgr, filename, mode);
	UNKNOWN_FUNC(AAssetManager_open);
	return (AAsset *) CMAssetManager_open((CMAssetManager *) mgr, filename, mode);
}
// --------

ANDROID_ABI void PREFIX(AAsset_close)(AAsset* asset) {
	// AAsset_close(asset);
	UNKNOWN_FUNC(AAsset_close);
	CMAsset_close((CMAsset *) asset);
}
// --------

ANDROID_ABI int PREFIX(AAsset_openFileDescriptor)(AAsset* asset, off_t* outStart, off_t* outLength) {
	// return AAsset_openFileDescriptor(asset, outStart, outLength);
	UNKNOWN_FUNC(AAsset_openFileDescriptor);
	return CMAsset_openFileDescriptor((CMAsset *) asset, outStart, outLength);
}
// --------

ANDROID_ABI ALooper* PREFIX(ALooper_prepare)(int opts) {
	// return ALooper_prepare(opts);
	UNKNOWN_FUNC(ALooper_prepare);
	return NULL;
}
// --------
int firstTime = 1;
extern struct android_app *gApp;

ANDROID_ABI int PREFIX(ALooper_pollAll)(int timeoutMillis, int* outFd, int* outEvents, void** outData) {
	/* DO EVENT PROCESSING HERE */
	if (firstTime) {
		fprintf(stderr, "[CM] First time!!\n");
		
		gWindow = CMWindow_create(1280, 720, "Smash Hit", gApp);
		
		if (!gWindow) {
			fprintf(stderr, "[CM] Window init failed!!\n");
		}
		
		gApp->window = (ANativeWindow *) gWindow;
		gApp->onAppCmd(gApp, APP_CMD_INIT_WINDOW);
		
		firstTime = 0;
	}
	else if (gWindow && CMWindow_shouldClose(gWindow)) {
		// TODO: This works for now, but we really need to implement this properly.
		gApp->destroyRequested = 1;
		gApp->onAppCmd(gApp, APP_CMD_TERM_WINDOW);
		CMWindow_destroy(gWindow);
		gApp->onAppCmd(gApp, APP_CMD_DESTROY);
	}
	
	CMWindow_pollEvents();
	
	return ALOOPER_POLL_TIMEOUT;
}
// --------

ANDROID_ABI int PREFIX(ALooper_addFd)(ALooper* looper, int fd, int ident, int events, ALooper_callbackFunc callback, void* data) {
	// return ALooper_addFd(looper, fd, ident, events, callback, data);
	UNKNOWN_FUNC(ALooper_addFd);
	return 0;
}
// --------

ANDROID_ABI int PREFIX(__android_log_print)(int prio,  const char *tag,  const char *fmt, ...)  {
	// return __android_log_print(param0, param1, param2, param3);
	va_list args;
	va_start(args, fmt);
	fprintf(stderr, "[%s] ", tag);
	int a = vfprintf(stderr, fmt, args);
	fprintf(stderr, "\n");
	va_end(args);
	return a;
}
// --------

ANDROID_ABI int PREFIX(select)(int param0, android_fd_set* param1, android_fd_set* param2, android_fd_set* param3, struct timeval* param4) {
#ifndef _WIN32
	return select(param0, (fd_set *) param1, (fd_set *) param2, (fd_set *) param3, param4);
#else
	return -1;
#endif
}
// --------

ANDROID_ABI int PREFIX(gettimeofday)(struct timeval * param0,  struct timezone * param1) {
	// SUS(gettimeofday);
	return gettimeofday(param0, param1);
}
// --------

ANDROID_ABI int PREFIX(stat)(const char* param0,  struct android_stat* param1) {
#if 0
	SUS(stat);
	struct stat s;
	int ret = stat(param0, &s);
	*param1 = cm_from_system_stat(&s);
	return ret;
#else
	return stat(param0, (void *)param1);
#endif
}
// --------

ANDROID_ABI int PREFIX(fstat)(int param0,  struct android_stat* param1) {
#if 0
	SUS(fstat);
	struct stat s;
	int ret = fstat(param0, &s);
	*param1 = cm_from_system_stat(&s);
	return ret;
#else
	return fstat(param0, (void *)param1);
#endif
}
// --------

ANDROID_ABI int PREFIX(mkdir)(const char* param0,  mode_t param1) {
#ifndef _WIN32
	return mkdir(param0, param1);
#else
	return mkdir(param0);
#endif
}
// --------

ANDROID_ABI int PREFIX(lstat)(const char* param0,  struct android_stat* param1) {
	SUS(lstat);
	struct stat s;
#ifndef _WIN32
	int ret = lstat(param0, &s);
#else
	// Just using regular stat is *probably* fine
	int ret = stat(param0, &s);
#endif
	*param1 = cm_from_system_stat(&s);
	return ret;
}
// --------

ANDROID_ABI int PREFIX(socket)(int param0,  int param1,  int param2) {
#ifndef _WIN32
	return socket(param0, param1, param2);
#else
	return -1;
#endif
}
// --------

ANDROID_ABI int PREFIX(bind)(int param0,  const struct android_sockaddr* param1,  int param2) {
#ifndef _WIN32
	return bind(param0, (const void *) param1, param2);
#else
	return -1;
#endif
}
// --------

ANDROID_ABI int PREFIX(connect)(int param0,  const struct android_sockaddr* param1,  android_socklen_t param2) {
#ifndef _WIN32
	return connect(param0, (const void *) param1, (socklen_t) param2);
#else
	return -1;
#endif
}
// --------

ANDROID_ABI int PREFIX(setsockopt)(int param0,  int param1,  int param2,  const void* param3,  android_socklen_t param4) {
#ifndef _WIN32
	return setsockopt(param0, param1, param2, param3, (socklen_t) param4);
#else
	return -1;
#endif
}
// --------

ANDROID_ABI ssize_t PREFIX(recvfrom)(int param0,  void* param1,  size_t param2,  int param3,  const struct android_sockaddr* param4,  android_socklen_t* param5) {
	// return recvfrom(param0, param1, param2, param3, param4, param5); TODO
	fprintf(stderr, "[CM] recvfrom\n");
	return -1;
}
// --------

ANDROID_ABI ssize_t PREFIX(sendto)(int param0,  const void* param1,  size_t param2,  int param3,  const struct android_sockaddr* param4,  android_socklen_t param5) {
#ifndef _WIN32
	return sendto(param0, param1, param2, param3, (const void *) param4, (socklen_t) param5);
#else
	return -1;
#endif
}
// --------

ANDROID_ABI int PREFIX(getsockname)(int param0,  struct android_sockaddr* param1,  android_socklen_t* param2) {
#ifndef _WIN32
	return getsockname(param0, (const void *) param1, (socklen_t *) param2);
#else
	return -1;
#endif
}
// --------

ANDROID_ABI int PREFIX(shutdown)(int param0,  int param1) {
#ifndef _WIN32
	return shutdown(param0, param1);
#else
	return -1;
#endif
}
// --------

ANDROID_ABI int PREFIX(accept)(int param0,  struct android_sockaddr* param1,  android_socklen_t* param2) {
#ifndef _WIN32
	return accept(param0, (const void *) param1, (socklen_t *) param2);
#else
	return -1;
#endif
}
// --------

ANDROID_ABI int PREFIX(listen)(int param0,  int param1) {
#ifndef _WIN32
	return listen(param0, param1);
#else
	return -1;
#endif
}
// --------

ANDROID_ABI ssize_t PREFIX(send)(int param0,  const void* param1,  size_t param2,  int param3) {
#ifndef _WIN32
	return send(param0, param1, param2, param3);
#else
	return -1;
#endif
}
// --------

ANDROID_ABI int PREFIX(munmap)(void* param0,  size_t param1) {
#ifndef _WIN32
	return munmap(param0, param1);
#else
	UNKNOWN_FUNC(munmap);
	return -1;
#endif
}
// --------

ANDROID_ABI void* PREFIX(mmap)(void* param0,  size_t param1,  int param2,  int param3,  int param4,  off_t param5) {
#ifndef _WIN32
	return mmap(param0, param1, param2, param3, param4, param5);
#else
	UNKNOWN_FUNC(mmap);
	return ((void *)-1);
#endif
}
// --------

ANDROID_ABI EGLBoolean PREFIX(eglMakeCurrent)(EGLDisplay dpy, EGLSurface draw, EGLSurface read, EGLContext ctx) {
	// return eglMakeCurrent(dpy, draw, read, ctx);
	fprintf(stderr, "[CM] eglMakeCurrent\n");
	CMWindow_makeContextCurrent(gWindow);
	return EGL_TRUE;
}
// --------

ANDROID_ABI EGLDisplay PREFIX(eglGetDisplay)(EGLNativeDisplayType display_id) {
	// return eglGetDisplay(display_id);
	fprintf(stderr, "[CM] eglGetDisplay\n");
	return (EGLDisplay) (-1);
}
// --------

ANDROID_ABI EGLBoolean PREFIX(eglInitialize)(EGLDisplay dpy, EGLint *major, EGLint *minor) {
	// return eglInitialize(dpy, major, minor);
	fprintf(stderr, "[CM] eglInitialize\n");
	return EGL_TRUE;
}
// --------

ANDROID_ABI EGLContext PREFIX(eglCreateContext)(EGLDisplay dpy, EGLConfig config, EGLContext share_context, const EGLint *attrib_list) {
	// return eglCreateContext(dpy, config, share_context, attrib_list);
	fprintf(stderr, "[CM] eglCreateContext\n");
	return (EGLContext) (-1);
}
// --------

ANDROID_ABI EGLBoolean PREFIX(eglGetConfigAttrib)(EGLDisplay dpy, EGLConfig config, EGLint attribute, EGLint *value) {
	// return eglGetConfigAttrib(dpy, config, attribute, value);
	fprintf(stderr, "[CM] eglGetConfigAttrib\n");
	switch (attribute) {
		case EGL_BUFFER_SIZE: {
			int r, g, b, a;
			glGetIntegerv(GL_RED_BITS, &r);  
			glGetIntegerv(GL_GREEN_BITS, &g);
			glGetIntegerv(GL_BLUE_BITS, &b); 
			glGetIntegerv(GL_ALPHA_BITS, &a);
			*value = r + g + b + a;
			break;
		}
		case EGL_RED_SIZE:   glGetIntegerv(GL_RED_BITS, value);   break;
		case EGL_GREEN_SIZE: glGetIntegerv(GL_GREEN_BITS, value); break;
		case EGL_BLUE_SIZE:  glGetIntegerv(GL_BLUE_BITS, value);  break;
		case EGL_ALPHA_SIZE: glGetIntegerv(GL_ALPHA_BITS, value); break;
		case EGL_DEPTH_SIZE: glGetIntegerv(GL_DEPTH_BITS, value); break;
		case EGL_NATIVE_VISUAL_ID: *value = 0; break;
		default: {
			fprintf(stderr, "[CM] eglGetConfigAttrib(): unknown attribute 0x%x\n", attribute);
			*value = 0;
		}
	}
	return EGL_TRUE;
}
// --------

ANDROID_ABI EGLBoolean PREFIX(eglQuerySurface)(EGLDisplay dpy, EGLSurface surface, EGLint attribute, EGLint *value) {
	// return eglQuerySurface(dpy, surface, attribute, value);
	fprintf(stderr, "[CM] eglQuerySurface\n");
	switch (attribute) {
		case EGL_WIDTH: {
			*value = CMWindow_getX(gWindow);
			break;
		}
		case EGL_HEIGHT: {
			*value = CMWindow_getY(gWindow);
			break;
		}
		default:
			*value = 0;
			break;
	}
	return EGL_TRUE;
}
// --------

ANDROID_ABI EGLBoolean PREFIX(eglDestroySurface)(EGLDisplay dpy, EGLSurface surface) {
	// return eglDestroySurface(dpy, surface);
	fprintf(stderr, "[CM] eglDestroySurface\n");
	return EGL_TRUE;
}
// --------

ANDROID_ABI EGLContext PREFIX(eglGetCurrentContext)(void) {
	// return eglGetCurrentContext();
	fprintf(stderr, "[CM] eglGetCurrentContext\n");
	return (EGLContext) (-1);
}
// --------

ANDROID_ABI EGLBoolean PREFIX(eglSwapInterval)(EGLDisplay dpy, EGLint interval) {
	// return eglSwapInterval(dpy, interval);
	fprintf(stderr, "[CM] eglSwapInterval\n");
	return EGL_TRUE;
}
// --------

ANDROID_ABI const char * PREFIX(eglQueryString)(EGLDisplay dpy, EGLint name) {
	// return eglQueryString(dpy, name);
	fprintf(stderr, "[CM] eglQueryString\n");
	return "";
}
// --------

ANDROID_ABI EGLBoolean PREFIX(eglGetConfigs)(EGLDisplay dpy, EGLConfig *configs, EGLint config_size, EGLint *num_config) {
	// return eglGetConfigs(dpy, configs, config_size, num_config);
	fprintf(stderr, "[CM] eglGetConfigs\n");
	// bro i didnt imlement this
	if (config_size) {
		configs[0] = (EGLConfig)(-1);
	}
	
	*num_config = 1;
	
	return EGL_TRUE;
}
// --------

ANDROID_ABI EGLSurface PREFIX(eglCreateWindowSurface)(EGLDisplay dpy, EGLConfig config, EGLNativeWindowType win, const EGLint *attrib_list) {
	// return eglCreateWindowSurface(dpy, config, win, attrib_list);
	fprintf(stderr, "[CM] eglCreateWindowSurface\n");
	return (EGLSurface) (-1);
}
// --------

ANDROID_ABI EGLBoolean PREFIX(eglChooseConfig)(EGLDisplay dpy, const EGLint *attrib_list, EGLConfig *configs, EGLint config_size, EGLint *num_config) {
	// return eglChooseConfig(dpy, attrib_list, configs, config_size, num_config);
	fprintf(stderr, "[CM] eglChooseConfig\n");
	if (config_size) {
		configs[0] = (EGLConfig)(-1);
	}
	*num_config = 1;
	return EGL_TRUE;
}
// --------

ANDROID_ABI void *PREFIX(eglGetProcAddress)(const char *procname) {
	fprintf(stderr, "[CM] eglGetProcAddress\n");
	return NULL;
}
// --------

ANDROID_ABI EGLBoolean PREFIX(eglSwapBuffers)(EGLDisplay dpy, EGLSurface surface) {
	CMWindow_swapBuffers(gWindow);
	return EGL_TRUE;
}
// --------

// Auto generated header
#include "find_shim.h"

// Still needed: {'__sF', '_ctype_', 'SL_IID_PLAY', 'SL_IID_ENGINE', '_toupper_tab_', '__cxa_atexit', '_tolower_tab_', '__stack_chk_guard', '__cxa_finalize', '__stack_chk_fail', 'SL_IID_BUFFERQUEUE'} (11 of 301)
