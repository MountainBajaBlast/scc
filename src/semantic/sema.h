#include <stdio.h>
#ifndef SEMA_H
#define SEMA_H

typedef struct bucket {
	char *name;
	void *value;
	struct bucket *next;
} bucket;

typedef struct HashMap {
	struct bucket **buckets;
	int capacity;
	int used;
} HashMap;

#endif
