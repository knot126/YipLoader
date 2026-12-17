/*-
 * This file is based on the bionic libc's setjmp, though it is heavily
 * simplified.
 * 
 * Copyright (c) 1990 The Regents of the University of California.
 * All rights reserved.
 *
 * This code is derived from software contributed to Berkeley by
 * William Jolitz.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. Neither the name of the University nor the names of its contributors
 *    may be used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE REGENTS AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE REGENTS OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 */

// The internal structure of a jmp_buf is totally private.
// Current layout (changes from release to release):
//
// word   name            description
// 0      edx             registers
// 1      ebx
// 2      esp
// 3      ebp
// 4      esi
// 5      edi
// (the following fields are different from the Android ones...)
// 6      ret             return address
// 
// This has been modified to not save the signal mask, no cookie, no
// checksum etc.

#define _JB_EDX 0
#define _JB_EBX 1
#define _JB_ESP 2
#define _JB_EBP 3
#define _JB_ESI 4
#define _JB_EDI 5
#define _JB_RET 6

#ifdef _WIN32
#define GLOB(x) _ ## x
#else
#define GLOB(x) x
#endif

.text

.global GLOB(CM_setjmp)
.global GLOB(CM_longjmp)

/* stupid gnu problems means we have to put _ before the actual symbol names...
 * https://github.com/boostorg/context/issues/136 */
GLOB(CM_setjmp):
  /* Load address of jmp_buf from stack */
  movl 4(%esp),%ecx
  
  /* Save registers (only those that need to be saved according to calling
   * convention) */
  movl %edx,(_JB_EDX * 4)(%ecx)
  movl %ebx,(_JB_EBX * 4)(%ecx)
  movl %esp,(_JB_ESP * 4)(%ecx)
  movl %ebp,(_JB_EBP * 4)(%ecx)
  movl %esi,(_JB_ESI * 4)(%ecx)
  movl %edi,(_JB_EDI * 4)(%ecx)
  
  /* Save return address */
  movl 0(%esp),%eax
  movl %eax,(_JB_RET * 4)(%ecx)
  
  /* Return zero */
  xorl %eax,%eax
  ret
  
GLOB(CM_longjmp):
  /* Load address of jmp_buf from stack */
  movl 4(%esp),%ecx
  
  /* Load result value from stack */
  movl 8(%esp),%eax
  
  /* Ensure that the return value is nonzero */
  testl %eax,%eax
  jnz CM_1
  incl %eax
  
CM_1:
  /* Restore registers */
  movl (_JB_EBX * 4)(%ecx),%ebx
  movl (_JB_ESP * 4)(%ecx),%esp
  movl (_JB_EBP * 4)(%ecx),%ebp
  movl (_JB_ESI * 4)(%ecx),%esi
  movl (_JB_EDI * 4)(%ecx),%edi
  movl (_JB_EDX * 4)(%ecx),%edx
  
  /* Restore return address */
  movl (_JB_RET * 4)(%ecx),%ecx
  movl %ecx,0(%esp)
  
  ret
