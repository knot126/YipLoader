#ifndef CM_UTILS_H
#define CM_UTILS_H

#include <stdarg.h>
#include <stddef.h>

void Log(const char *tag, const char *format, ...);
#define LogHere(...) Log(__FILE__, __VA_ARGS__)

void FatalError(const char *format, ...);

void *leakalloc(size_t size);

#endif
