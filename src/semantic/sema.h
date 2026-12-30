#ifndef SEMA_H
#define SEMA_H

#include "../parser/parse.h"
#include "Symbol.h"
#include <stddef.h>
#include <stdio.h>

void DeclNameResolve(ExternalDeclNode *decl, SymTab *tab);
void ExprNameResolve(ExprNode *expr, SymTab *tab);
void StmtNameResolve(StmtNode *stmt, SymTab *tab, ExternalDeclNode *func);

#endif
