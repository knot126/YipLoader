#if defined(__linux__) && defined(__i386__)

#define _GNU_SOURCE

#include <execinfo.h>
#include <signal.h>
#include <ucontext.h>
#include <stdlib.h>

#include "yiploader.h"

#define GHIDRA_LOAD_ADDRESS 0x10000

extern Leaf *gLeaf;
extern void *gBasePointer;

static void YipLoader_SegfaultHandler(int sig, siginfo_t *info, void *uctx) {
	ucontext_t *ctx = uctx;
	mcontext_t *mach = &ctx->uc_mcontext;
	int edi = mach->gregs[REG_EDI];
	int esi = mach->gregs[REG_ESI];
	int ebp = mach->gregs[REG_EBP];
	int esp = mach->gregs[REG_ESP];
	
	int ebx = mach->gregs[REG_EBX];
	int edx = mach->gregs[REG_EDX];
	int ecx = mach->gregs[REG_ECX];
	int eax = mach->gregs[REG_EAX];
	
	int eip = mach->gregs[REG_EIP];
	
	printf(
		"*** Segmentation fault ***\n"
		"\tedi=<%08x> esi=<%08x> ebp=<%08x> esp=<%08x>\n"
		"\tebx=<%08x> edx=<%08x> ecx=<%08x> eax=<%08x>\n"
		"\teip=<%08x>\n"
		"\tEIP offset: <0x%x>\n"
		"\tFault address: <%08x>\n",
		edi, esi, ebp, esp,
		ebx, edx, ecx, eax,
		eip, eip - ((size_t) gBasePointer) + GHIDRA_LOAD_ADDRESS, (size_t) info->si_addr
	);
	
	_exit(EXIT_FAILURE);
}

void YipLoader_SetupDebug(void) {
	struct sigaction action = { 0 };
	action.sa_sigaction = YipLoader_SegfaultHandler;
	action.sa_flags = SA_RESETHAND | SA_NODEFER | SA_SIGINFO;
	
	sigaction(SIGSEGV, &action, NULL);
}

#else

void YipLoader_SetupDebug(void) {
}

#endif
