/*
 * Copyright (C) 2008 The Android Open Source Project
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *  * Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *  * Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in
 *    the documentation and/or other materials provided with the
 *    distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
 * FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
 * COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
 * BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS
 * OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED
 * AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT
 * OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 */
#ifndef _SYS_TYPES_H_
#define _SYS_TYPES_H_

#include <stddef.h>
#include <stdint.h>

/* gids, uids, and pids are all 32-bit. */
typedef uint32_t android_gid_t;
typedef uint32_t android_uid_t;
typedef uint32_t android_pid_t;
typedef uint32_t android_id_t;

typedef unsigned long android_blkcnt_t;
typedef unsigned long android_blksize_t;
// typedef __kernel_caddr_t caddr_t;
// typedef __kernel_clock_t clock_t;

// typedef __kernel_clockid_t __clockid_t;
// typedef __clockid_t clockid_t;

// typedef __kernel_daddr_t daddr_t;
// typedef unsigned long fsblkcnt_t;
// typedef unsigned long fsfilcnt_t;

// typedef __kernel_mode_t __mode_t;
// typedef __mode_t mode_t;

// typedef __kernel_key_t __key_t;
// typedef __key_t key_t;
// 
// typedef __kernel_ino_t __ino_t;
// typedef __ino_t ino_t;
// 
// typedef uint32_t __nlink_t;
// typedef __nlink_t nlink_t;
// 
// typedef void* __timer_t;
// typedef __timer_t timer_t;

// typedef __kernel_suseconds_t __suseconds_t;
// typedef __suseconds_t suseconds_t;

/* useconds_t is 32-bit on both LP32 and LP64. */
typedef uint32_t android_useconds_t;

#if !defined(__LP64__)
/* This historical accident means that we had a 32-bit dev_t on 32-bit architectures. */
typedef uint32_t android_dev_t;
#else
typedef uint64_t android_dev_t;
#endif

/* This historical accident means that we had a 32-bit time_t on 32-bit architectures. */
typedef uint32_t android_time_t;

// /* This historical accident means that we had a 32-bit off_t on 32-bit architectures. */
// #if !defined(__LP64__)
// typedef uint32_t android_off_t;
// typedef uint32_t android_loff_t;
// typedef loff_t android_off64_t;
// #else
// /* We could re-use the LP32 definitions, but that would mean that although off_t and loff_t/off64_t
//  * would be the same size, they wouldn't actually be the same type, which can lead to warnings. */
// typedef ssize_t android_off_t;
// typedef off_t android_loff_t;
// typedef loff_t android_off64_t;
// #endif

/* while POSIX wants these in <sys/types.h>, we
 * declare then in <pthread.h> instead */
#if 0
typedef  .... pthread_attr_t;
typedef  .... pthread_cond_t;
typedef  .... pthread_condattr_t;
typedef  .... pthread_key_t;
typedef  .... pthread_mutex_t;
typedef  .... pthread_once_t;
typedef  .... pthread_rwlock_t;
typedef  .... pthread_rwlock_attr_t;
typedef  .... pthread_t;
#endif

#if !defined(__LP64__)
/* This historical accident means that we had a signed socklen_t on 32-bit architectures. */
typedef int32_t android___socklen_t;
#else
/* LP64 still has a 32-bit socklen_t. */
typedef uint32_t android___socklen_t;
#endif
typedef android___socklen_t android_socklen_t;

typedef unsigned int        uint_t;
typedef unsigned int        uint;

// #undef st_atime
// #undef st_mtime
// #undef st_ctime

//* TODO: These seem inaccurate.
#if defined(__aarch64__) || (defined(__mips__) && defined(__LP64__))

#define __STAT64_BODY \
unsigned long st_dev; \
unsigned long st_ino; \
unsigned int st_mode; \
unsigned int st_nlink; \
android_uid_t st_uid; \
android_gid_t st_gid; \
unsigned long st_rdev; \
unsigned long __pad1; \
long st_size; \
int st_blksize; \
int __pad2; \
long st_blocks; \
long st_atime_; \
unsigned long st_atime_nsec; \
long st_mtime_; \
unsigned long st_mtime_nsec; \
long st_ctime_; \
unsigned long st_ctime_nsec; \
unsigned int __unused4; \
unsigned int __unused5; \

#elif defined(__mips__) && !defined(__LP64__)

#define __STAT64_BODY \
unsigned int st_dev; \
unsigned int __pad0[3]; \
unsigned long long st_ino; \
unsigned int st_mode; \
unsigned int st_nlink; \
android_uid_t st_uid; \
android_gid_t st_gid; \
unsigned int st_rdev; \
unsigned int __pad1[3]; \
long long st_size; \
unsigned int st_atime_; \
unsigned int st_atime_nsec; \
unsigned int st_mtime_; \
unsigned int st_mtime_nsec; \
unsigned int st_ctime_; \
unsigned int st_ctime_nsec; \
unsigned int st_blksize; \
unsigned int __pad2; \
unsigned long long st_blocks; \

#elif defined(__x86_64__)

#define __STAT64_BODY \
unsigned long st_dev; \
unsigned long st_ino; \
unsigned long st_nlink; \
unsigned int st_mode; \
android_uid_t st_uid; \
android_gid_t st_gid; \
unsigned int __pad0; \
unsigned long st_rdev; \
long st_size; \
long st_blksize; \
long st_blocks; \
unsigned long st_atime_; \
unsigned long st_atime_nsec; \
unsigned long st_mtime_; \
unsigned long st_mtime_nsec; \
unsigned long st_ctime_; \
unsigned long st_ctime_nsec; \
long __pad3[3]; \

#else
#define __STAT64_BODY \
unsigned long long st_dev; \
unsigned char __pad0[4]; \
unsigned long __st_ino; \
unsigned int st_mode; \
unsigned int st_nlink; \
android_uid_t st_uid; \
android_gid_t st_gid; \
unsigned long long st_rdev; \
unsigned char __pad3[4]; \
long long st_size; \
unsigned long st_blksize; \
unsigned long long st_blocks; \
unsigned long st_atime_; \
unsigned long st_atime_nsec; \
unsigned long st_mtime_; \
unsigned long st_mtime_nsec; \
unsigned long st_ctime_; \
unsigned long st_ctime_nsec; \
unsigned long long st_ino; \

#endif

struct __attribute__((packed)) android_stat { __STAT64_BODY };
struct __attribute__((packed)) android_stat64 { __STAT64_BODY };

#undef __STAT64_BODY



typedef struct android_fd_set android_fd_set;
struct android_dl_phdr_info;
struct android_sockaddr;

#endif
