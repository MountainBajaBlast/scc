#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../parser/parse.h"

#include "Symbol.h"

#include <stddef.h>
#include <stdint.h>

uint64_t fnv1a(char *key) 
{
	uint64_t hash = 14695981039346656037ULL;
	uint8_t *s = (const uint8_t *)key;


	while (*s) {
		hash ^= (uint64_t)(*s++);
		hash *= 1099511628211ULL;
	}
	return hash;

}

struct Symbol *CreateSym(char *key, ExternalDeclNode *value, struct Symbol *next, struct Symbol *PrevTop)
{
	Symbol *sym = calloc(1, sizeof(Symbol));
	sym->key = key;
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


void TabInsert(SymTab *tab, ExternalDeclNode *value, char *key)
{
	int index = fnv1a(key) % tab->cap;
	
	Symbol *sym = CreateSym(key, value, tab->Symbols[index], tab->top);
	sym->deep = tab->deep;

	tab->Symbols[index] = sym;
        tab->top = sym;
        tab->size++;
}





struct Symbol *LookEl(Symtab *tab, char *key)
{
	Symbol *sym;
	int index  = fnv1a(key)  % tab->cap;
	for(sym = tab->Symbols[index]; s != NULL; sym = sym->next) {
		if (strcmp(s->key, key) == 0) 
			return sym->value;
	}

	return NULL;
}


struct Symbol *TabPop(Symtab *tab)
{
	if (tab->top == NULL) {
                return NULL;
        }


	Symbol *curr = tab->top;
	int index = fnv1a(key) % tab->cap;

	tab->Symbols[index] = curr->next;
	tab->top = curr->PrevTop;
	tab->size--;
	return curr;
}








