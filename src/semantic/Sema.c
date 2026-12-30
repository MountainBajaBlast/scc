#include "sema.h"
#include "../parser/parse.h"
#include "Symbol.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void DeclNameResolve(ExternalDeclNode *decl, SymTab *tab)
{
	switch (decl->Op) {
	case ND_FUNC:
		TabInsert(tab, decl, decl->FuncDef.name.start, decl->FuncDef.name.length);
		BeginScope(tab);
		for (size_t i = 0; i < decl->FuncDef.params.len; i++) {
			DeclNameResolve(decl->FuncDef.params.nodes[i], tab);
		}
		for (size_t i = 0; i < decl->FuncDef.body->Block.instructions.len; i++) {
			BlockNode *item = decl->FuncDef.body->Block.instructions.nodes[i];
			if (!item)
				continue;
			if (item->decl) {
				DeclNameResolve(item->decl, tab);
			} else if (item->stmt) {
				StmtNameResolve(item->stmt, tab, decl);
			}
		}
		EndScope(tab);
		break;
	case ND_VAR_DECL:
		if (decl->VarDecl.type.type == TY_VOID) {
			fprintf(stderr, "Error at line %d: variable '%.*s' declared void\n",
				decl->VarDecl.name.line, decl->VarDecl.name.length,
				decl->VarDecl.name.start);
			exit(EXIT_FAILURE);
		}

		if (decl->VarDecl.value != NULL) {
			ExprNameResolve(decl->VarDecl.value, tab);
		}
		TabInsert(tab, decl, decl->VarDecl.name.start, decl->VarDecl.name.length);
		break;
	}
}

void ExprNameResolve(ExprNode *expr, SymTab *tab)
{
	if (!expr)
		return;

	switch (expr->Op) {
	case ND_VAR:
		expr->PointerToDecl = LookEl(tab, expr->Variable.name, expr->Variable.length);
		if (!expr->PointerToDecl) {
			fprintf(stderr, "Error: undeclared variable '%.*s'\n",
				expr->Variable.length, expr->Variable.name);
			exit(EXIT_FAILURE);
		}
		break;
	case ND_BINOP:
		ExprNameResolve(expr->BinOp.left, tab);
		ExprNameResolve(expr->BinOp.right, tab);
		break;
	case ND_CALL:
		ExprNameResolve(expr->Call.func, tab);
		for (size_t i = 0; i < expr->Call.arguments.len; i++) {
			ExprNameResolve(expr->Call.arguments.nodes[i], tab);
		}
		break;
	case ND_UNARY_OP:
		ExprNameResolve(expr->UnaryOp.operand, tab);
		break;
	case ND_ASSIGNMENT:
		ExprNameResolve(expr->Assignment.l, tab);
		ExprNameResolve(expr->Assignment.r, tab);
		break;
	case ND_CAST:
		ExprNameResolve(expr->Cast.ExprInCast, tab);
		break;
	case ND_NUMBER:
	case ND_NULL:
		break;
	}
}

void StmtNameResolve(StmtNode *stmt, SymTab *tab, ExternalDeclNode *func)
{
	if (!stmt)
		return;

	switch (stmt->Op) {
	case ND_RETURN:
		stmt->Return.PointerToDecl = func;

		if (stmt->Return.value != NULL) {
			ExprNameResolve(stmt->Return.value, tab);
		}
		break;
	case ND_BRANCH:
		ExprNameResolve(stmt->Branching.cond, tab);
		StmtNameResolve(stmt->Branching.ifbody, tab, func);
		StmtNameResolve(stmt->Branching.elsebody, tab, func);
		break;
	case ND_FOR:
		BeginScope(tab);
		if (stmt->For.decl) {
			DeclNameResolve(stmt->For.decl, tab);
		}
		if (stmt->For.init) {
			StmtNameResolve(stmt->For.init, tab, func);
		}
		if (stmt->For.cond) {
			ExprNameResolve(stmt->For.cond, tab);
		}
		if (stmt->For.action) {
			ExprNameResolve(stmt->For.action, tab);
		}

		StmtNameResolve(stmt->For.body, tab, func);

		EndScope(tab);
		break;
	case ND_WHILE:
		ExprNameResolve(stmt->While.cond, tab);
		StmtNameResolve(stmt->While.body, tab, func);
		break;
	case ND_EXPR:
		ExprNameResolve(stmt->StmtExpr.expression, tab);
		break;
	case ND_BLOCK:
		BeginScope(tab);
		for (size_t i = 0; i < stmt->Block.instructions.len; i++) {
			BlockNode *item = stmt->Block.instructions.nodes[i];
			if (!item)
				continue;

			if (item->decl) {
				DeclNameResolve(item->decl, tab);
			} else if (item->stmt) {
				StmtNameResolve(item->stmt, tab, func);
			}
		}
		EndScope(tab);
		break;
	}
}
