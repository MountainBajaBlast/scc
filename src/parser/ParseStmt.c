#include "parse.h"
#include <stdlib.h>
#include <stdio.h>
#include "Arr.h"

INITARR(StmtInit, StmtArr)
ARRFREE(StmtFree, StmtArr)
PUSH(StmtPush, StmtArr, StmtNode)
POP(StmtPop, StmtArr, StmtNode)
GET(StmtGet, StmtArr, StmtNode)



INITARR(BlockInit, BlockArr)
ARRFREE(BlockFree, BlockArr)
PUSH(BlockPush, BlockArr, BlockNode)
POP(BlockPop, BlockArr, BlockNode)
GET(BlockGet, BlockArr, BlockNode)





struct StmtNode *ParseStmt(void)
{
        switch (current_token.type) {
        case TK_WHILE:
                advance_tok();
                return ParseWhile();
        case TK_FOR:
                advance_tok();
                return ParseFor();
        case TK_RET:
                advance_tok();
                return ParseRet();
        case TK_LBRACKET:
                advance_tok();
                return ParseBlock();
        case TK_IF:
                advance_tok();
                return ParseBranching();
        default:
                return ParseStmtExpr();
        }
}

struct StmtNode *ParseRet(void)
{
        ExprNode *Value = NULL;

        if (!match(TK_SEMICOLON)) {
                Value = ParseExpr();
                consume(TK_SEMICOLON, "Expected ';' after return value");
        }

        return CreateRetNode(Value);
}

struct StmtNode *ParseBranching(void)
{
        consume(TK_LPAREN, "Expected left paren");

        ExprNode *cond = ParseExpr();

        consume(TK_RPAREN, "Expected right paren");

        StmtNode *ifbody = ParseStmt();
        StmtNode *elsebody = NULL;

        if (match(TK_ELSE)) {
                elsebody = ParseStmt();
        }

        return CreateBranchNode(cond, ifbody, elsebody);
}


struct StmtNode *ParseFor(void)
{
        consume(TK_LPAREN, "Expected left paren");

        ExternalDeclNode *decl = NULL;
        StmtNode *init = NULL;

        if (match(TK_SEMICOLON)) {
                decl = NULL;
        } else if (IsItType(current_token.type)) {
		 Type type = ParseType();
                 Token name = consume(TK_IDENTIFIER, "Expected variable name");
                 decl = ParseVarDecl(name, type);
		 consume(TK_SEMICOLON, "Expected ';' after for initializer");
        } else {
                ExprNode *expr = ParseExpr();
                consume(TK_SEMICOLON, "Expected ';' after for initializer");
                init = CreateStmtExprNode(expr);
        }

        ExprNode *cond = NULL;

        if (current_token.type != TK_SEMICOLON) {
                cond = ParseExpr();
        }

        consume(TK_SEMICOLON, "Expected ';' after for condition");

        ExprNode *action = NULL;

        if (current_token.type != TK_RPAREN) {
                action = ParseExpr();
        }

        consume(TK_RPAREN, "Expected right paren");

        StmtNode *body = ParseStmt();

        return CreateForNode(decl, init, cond, action, body);
}

struct StmtNode *ParseWhile(void)
{
        consume(TK_LPAREN, "Expected left paren");

        ExprNode *cond = ParseExpr();

        consume(TK_RPAREN, "Expected right paren");

        StmtNode *body = ParseStmt();

        return CreateWhileNode(cond, body);
}

struct StmtNode *ParseStmtExpr(void)
{
        ExprNode *expr = ParseExpr();

        consume(TK_SEMICOLON, "SEMICOLON!!!!");

        return CreateStmtExprNode(expr);
}

BlockNode *CreateBlockDecl(ExternalDeclNode *decl)
{
        BlockNode *node = calloc(1, sizeof(BlockNode));

        if (!node) {
                return NULL;
        }

        node->decl = decl;
        return node;
}

BlockNode *CreateBlockStmt(StmtNode *stmt)
{
        BlockNode *node = calloc(1, sizeof(BlockNode));

        if (!node) {
                return NULL;
        }

        node->stmt = stmt;
        return node;
}
StmtNode *ParseBlock(void)
{
        BlockArr statements;
        BlockInit(&statements);

        while (current_token.type != TK_RBRACKET && !IsEnd()) {
                if (IsItType(current_token.type)) {
			Type type = ParseType();
                        Token name = consume(TK_IDENTIFIER, "Expected variable name");
                        BlockPush(&statements, CreateBlockDecl(ParseVarDecl(name, type)));

			 while (match(TK_COMMA)) {
                                name = consume(TK_IDENTIFIER, "Expected variable name after ','");
                                BlockPush(&statements, CreateBlockDecl(ParseVarDecl(name, type)));
                         }

                         consume(TK_SEMICOLON, "Expected ';'");


                } else {
                        BlockPush(&statements, CreateBlockStmt(ParseStmt()));
                }
        }

        consume(TK_RBRACKET, "Expect '}' after block.");
        return CreateBlockNode(statements);
}

