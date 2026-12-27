#ifndef SYM_H
#define SYM_H

#include <stdio.h>
#include <stddef.h>
#include "../parser/parse.h"



typedef struct Symbol {
        char *key;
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



#endif

