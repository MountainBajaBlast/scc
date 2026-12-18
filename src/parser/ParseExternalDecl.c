#include "parse.h"
#include <stdlib.h>
#include <stdio.h>
#include "Arr.h"

INITARR(ExternalDeclInit, DeclArr)
ARRFREE(ExternalDeclFree, DeclArr)
PUSH(ExternalDeclPush, DeclArr, ExternalDeclNode)
POP(ExternalDeclPop, DeclArr, ExternalDeclNode)
GET(ExternalDeclGet, DeclArr, ExternalDeclNode)

ExternalDeclNode *ParseVarDecl(Token name, Type type)
{
        ExprNode *value = NULL;

        if (match(TK_EQ)) {
                value = ParseExpr();
        }

      
        return CreateVarDeclNode(name, value, type);
}

ExternalDeclNode *ParseFunc(Token name, Type ret)
{

        DeclArr params;
        ExternalDeclInit(&params);

        if (current_token.type != TK_RPAREN) {
	if (current_token.type == TK_VOID) {
            advance_tok();
        } else {
                do {
			Type param_ty = ParseType();
                        Token param_name = consume(TK_IDENTIFIER, "Expected param name!");
                        ExternalDeclNode *param = CreateVarDeclNode(param_name, NULL, param_ty);
                        ExternalDeclPush(&params, param);
                } while (match(TK_COMMA));
          }
        }

        consume(TK_RPAREN, "Expect ')' after parameters.");
        consume(TK_LBRACKET, "Expect '{' before function body.");
        StmtNode *body = ParseBlock();
        return CreateFuncNode(name, params, body, ret);
}

void ParseDecl(DeclArr *decls)
{
    Type BaseType = ParseType();
    Token name = consume(TK_IDENTIFIER, "Expected name");;

    if (match(TK_LPAREN)) {
        ExternalDeclPush(decls, ParseFunc(name, BaseType));
	return;
    }

    ExternalDeclPush(decls, ParseVarDecl(name, BaseType));

    while (match(TK_COMMA)) {
	name = consume(TK_IDENTIFIER, "Expected variable name after ','");
        ExternalDeclPush(decls, ParseVarDecl(name, BaseType));
    }

     consume(TK_SEMICOLON, "Expected ';'"); 
}
