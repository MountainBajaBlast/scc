#ifndef SYM_H
#define SYM_H

#include "../parser/parse.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

typedef struct Symbol {
	const char *key;
	int length;
	int deep;
	ExternalDeclNode *value;
	struct Symbol *next;
	struct Symbol *PrevTop;
} Symbol;

typedef struct SymTab {
	struct Symbol **Symbols;
	size_t cap;
	size_t size;
	int deep;
	struct Symbol *top;
} SymTab;

uint64_t fnv1a(const char *key, int length);
struct Symbol *CreateSym(const char *key, int length, ExternalDeclNode *value, struct Symbol *next,
			 struct Symbol *PrevTop);
struct SymTab *CreateTab(size_t cap);
void TabInsert(SymTab *tab, ExternalDeclNode *value, const char *key, int length);
ExternalDeclNode *LookEl(SymTab *tab, const char *key, int length);
struct Symbol *TabPop(SymTab *tab);
void BeginScope(SymTab *tab);
void EndScope(SymTab *tab);

#endif
