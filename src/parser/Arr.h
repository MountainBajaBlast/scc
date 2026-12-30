#ifndef ARR_H
#define ARR_H

#include <stdlib.h>

#define INITARR(NAME, TYPE)                                                                        \
	void NAME(TYPE *Pointer)                                                                   \
	{                                                                                          \
		Pointer->len = 0;                                                                  \
		Pointer->cap = 0;                                                                  \
		Pointer->nodes = NULL;                                                             \
	}

#define ARRFREE(NAME, TYPE)                                                                        \
	void NAME(TYPE *Pointer)                                                                   \
	{                                                                                          \
		free(Pointer->nodes);                                                              \
		Pointer->nodes = NULL;                                                             \
		Pointer->cap = 0;                                                                  \
		Pointer->len = 0;                                                                  \
	}

#define PUSH(NAME, TYPEARR, TYPENODE)                                                              \
	int NAME(TYPEARR *PointerArr, TYPENODE *node)                                              \
	{                                                                                          \
		if (PointerArr->len >= PointerArr->cap) {                                          \
			size_t NewCapacity = PointerArr->cap ? PointerArr->cap * 2 : 16;           \
			TYPENODE **NewNodes =                                                      \
				realloc(PointerArr->nodes, NewCapacity * sizeof(TYPENODE *));      \
			if (!NewNodes) {                                                           \
				return -1;                                                         \
			}                                                                          \
			PointerArr->nodes = NewNodes;                                              \
			PointerArr->cap = NewCapacity;                                             \
		}                                                                                  \
		PointerArr->nodes[PointerArr->len++] = node;                                       \
		return 0;                                                                          \
	}

#define POP(NAME, TYPEARR, FUNCTYPE)                                                               \
	FUNCTYPE *NAME(TYPEARR *PointerArr)                                                        \
	{                                                                                          \
		if (PointerArr->len > 0) {                                                         \
			return PointerArr->nodes[--PointerArr->len];                               \
		}                                                                                  \
		return NULL;                                                                       \
	}

#define GET(NAME, TYPEARR, FUNCTYPE)                                                               \
	FUNCTYPE *NAME(const TYPEARR *PointerArr, size_t index)                                    \
	{                                                                                          \
		if (index < PointerArr->len) {                                                     \
			return PointerArr->nodes[index];                                           \
		}                                                                                  \
		return NULL;                                                                       \
	}

#endif
