#include "Arr.h"
#include "parse.h"
#include <stdio.h>
#include <stdlib.h>
#include "../lex.h"

ExternalDeclNode *CreateVarDeclNode(Token name, ExprNode *value, Type type)
{
        ExternalDeclNode *VarDeclNode = calloc(1, sizeof(ExternalDeclNode));

        if (!VarDeclNode) {
                return NULL;
        }

        VarDeclNode->Op = ND_VAR_DECL;
        VarDeclNode->VarDecl.name = name;
        VarDeclNode->VarDecl.value = value;
	VarDeclNode->VarDecl.type = type;
        return VarDeclNode;
}

ExternalDeclNode *CreateFuncNode(Token name, DeclArr params, StmtNode *body, Type ret)
{
        ExternalDeclNode *FuncNode = calloc(1, sizeof(ExternalDeclNode));

        if (!FuncNode) {
                return NULL;
        }

        FuncNode->Op = ND_FUNC;
        FuncNode->FuncDef.name = name;
        FuncNode->FuncDef.params = params;
        FuncNode->FuncDef.body = body;
	FuncNode->FuncDef.ret = ret;
        return FuncNode;
}
