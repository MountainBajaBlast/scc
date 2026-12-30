#include "../parser/parse.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Symbol.h"

#include <stddef.h>
#include <stdint.h>

uint64_t fnv1a(const char *key, int length)
{
	size_t hash = 14695981039346656037ULL;

	for (int i = 0; i < length; i++) {
		hash ^= (unsigned char)key[i];
		hash *= 1099511628211ULL;
	}
	return hash;
}

struct Symbol *CreateSym(const char *key, int length, ExternalDeclNode *value, struct Symbol *next,
			 struct Symbol *PrevTop)
{
	Symbol *sym = calloc(1, sizeof(Symbol));
	sym->key = key;
	sym->length = length;
	sym->deep = 0;
	sym->value = value;
	sym->next = next;
	sym->PrevTop = PrevTop;
	return sym;
}

struct SymTab *CreateTab(size_t cap)
{
	SymTab *tab = calloc(1, sizeof(SymTab));
	tab->Symbols = calloc(cap, sizeof(Symbol *));
	tab->cap = cap;
	tab->size = 0;
	tab->deep = 0;
	tab->top = NULL;
	return tab;
}

void TabInsert(SymTab *tab, ExternalDeclNode *value, const char *key, int length)
{
	size_t index = fnv1a(key, length) % tab->cap;

	for (Symbol *sym = tab->Symbols[index]; sym != NULL && sym->deep == tab->deep;
	     sym = sym->next) {
		if (sym->length == length && memcmp(sym->key, key, length) == 0) {
			exit(EXIT_FAILURE);
		}
	}

	Symbol *sym = CreateSym(key, length, value, tab->Symbols[index], tab->top);
	sym->deep = tab->deep;

	tab->Symbols[index] = sym;
	tab->top = sym;
	tab->size++;
}

ExternalDeclNode *LookEl(SymTab *tab, const char *key, int length)
{
	Symbol *sym;
	int index = fnv1a(key, length) % tab->cap;
	for (sym = tab->Symbols[index]; sym != NULL; sym = sym->next) {
		if (sym->length == length && memcmp(sym->key, key, length) == 0)
			return sym->value;
	}

	return NULL;
}

struct Symbol *TabPop(SymTab *tab)
{
	if (tab->top == NULL) {
		return NULL;
	}

	Symbol *curr = tab->top;
	int index = fnv1a(curr->key, curr->length) % tab->cap;

	tab->Symbols[index] = curr->next;
	tab->top = curr->PrevTop;
	tab->size--;
	return curr;
}

void BeginScope(SymTab *tab) { tab->deep++; }

void EndScope(SymTab *tab)
{
	if (tab->deep == 0) {
		return;
	}

	while (tab->top != NULL && tab->top->deep == tab->deep) {
		Symbol *removed = TabPop(tab);
		free(removed);
	}

	tab->deep--;
}
