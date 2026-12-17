#include "util.h"

#include <stdio.h>
#include <stdlib.h>

void Log(const char *tag, const char *format, ...) {
	char internal_format[1024];
	snprintf(internal_format, 1024, "[CM %s] %s\n", tag, format);
	
	va_list args;
	va_start(args, format);
	vprintf(internal_format, args);
	va_end(args);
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
