#ifndef QISTRING_H
#define QISTRING_H

typedef struct QiString {
	char *data;
	int capacity;
	int length;
	char cache[32];
} QiString;

#endif
