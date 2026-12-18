#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "parse.h"
#include "../lex.h"
#include "Arr.h"

Token current_token;
Token previous_token;

DeclArr ParseFile(void)
{
        DeclArr decls;
        ExternalDeclInit(&decls);

        advance_tok(); 

        while (!IsEnd()) {
               ParseDecl(&decls);
        }

        return decls;
}


void FreeExpr(ExprNode *expr)
{
        if (!expr) return;

        switch (expr->Op) {
        case ND_BINOP:
                FreeExpr(expr->BinOp.left);
                FreeExpr(expr->BinOp.right);
                break;
        case ND_UNARY_OP:
                FreeExpr(expr->UnaryOp.operand);
                break;
        case ND_ASSIGMENT:
                FreeExpr(expr->Assigment.l);
                FreeExpr(expr->Assigment.r);
                break;
        case ND_CALL:
                FreeExpr(expr->Call.func);
                for (size_t i = 0; i < expr->Call.arguments.len; i++) {
                        FreeExpr(expr->Call.arguments.nodes[i]);
                }
                ExprFree(&expr->Call.arguments);
                break;
        case ND_NUMBER:
        case ND_VAR:
        case ND_NULL:
                break;
        }

        free(expr);
}

void FreeStmt(StmtNode *stmt)
{
        if (!stmt) return;

        switch (stmt->Op) {
        case ND_RETURN:
                FreeExpr(stmt->Return.value);
                break;
        case ND_BRANCH:
                FreeExpr(stmt->Brancing.cond);
                FreeStmt(stmt->Brancing.ifbody);
                FreeStmt(stmt->Brancing.elsebody);
                break;
        case ND_FOR:
                FreeDecl(stmt->For.decl);
                FreeStmt(stmt->For.init);
                FreeExpr(stmt->For.cond);
                FreeExpr(stmt->For.action);
                FreeStmt(stmt->For.body);
                break;
        case ND_WHILE:
                FreeExpr(stmt->While.cond);
                FreeStmt(stmt->While.body);
                break;
        case ND_EXPR:
                FreeExpr(stmt->StmtExpr.expression);
                break;
        case ND_BLOCK:
                for (size_t i = 0; i < stmt->Block.insturctions.len; i++) {
                        BlockNode *item = stmt->Block.insturctions.nodes[i];
                        if (!item) continue;

                        FreeDecl(item->decl);
                        FreeStmt(item->stmt);
                        free(item);
                }
                BlockFree(&stmt->Block.insturctions);
                break;
        }

        free(stmt);
}

void FreeDecl(ExternalDeclNode *decl)
{
        if (!decl) return;

        switch (decl->Op) {
        case ND_VAR_DECL:
                FreeExpr(decl->VarDecl.value);
                break;
        case ND_FUNC:
                for (size_t i = 0; i < decl->FuncDef.params.len; i++) {
                        FreeDecl(decl->FuncDef.params.nodes[i]);
                }
                ExternalDeclFree(&decl->FuncDef.params);
                FreeStmt(decl->FuncDef.body);
                break;
        }

        free(decl);
}

void FreeFile(DeclArr *program)
{
        if (!program) return;

        for (size_t i = 0; i < program->len; i++) {
                FreeDecl(program->nodes[i]);
        }
        ExternalDeclFree(program);
}

