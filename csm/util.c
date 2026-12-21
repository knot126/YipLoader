#include "util.h"

#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

#define MAX_DLG_STRING_LEN 4096

void Log(const char *tag, const char *format, ...) {
	char internal_format[1024];
	snprintf(internal_format, 1024, "[CM %s] %s\n", tag, format);
	
	va_list args;
	va_start(args, format);
	vprintf(internal_format, args);
	va_end(args);
}

void FatalError(const char *format, ...) {
	char buf[MAX_DLG_STRING_LEN];
	
	va_list args;
	va_start(args, format);
	vsnprintf(buf, MAX_DLG_STRING_LEN, format, args);
	va_end(args);
	
#ifndef _WIN32
	Log("CSM Fatal Error", "%s", buf);
#else
	MessageBoxExA(NULL, buf, "Smash Hit Compatibility Module", MB_OK | MB_ICONERROR, 0);
#endif
	
	exit(EXIT_FAILURE);
}

void *leakalloc(size_t size) {
	/**
	 * Unfortunately, there are a few cases in the compatibility layer where we
	 * really have no choice but to leak memory. For those times, you should
	 * call this function so we at least know we need to work around it at some
	 * point.
	 */
	
	return malloc(size);
}
