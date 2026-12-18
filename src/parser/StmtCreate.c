#include "parse.h"
#include <stdlib.h>
#include <stdio.h>
#include "Arr.h"

struct StmtNode *CreateRetNode(ExprNode *value)
{
        StmtNode *RetNode = calloc(1, sizeof(StmtNode));

        if (!RetNode) {
                return NULL;
        }

        RetNode->Op = ND_RETURN;
        RetNode->Return.value = value;
        return RetNode;
}


struct StmtNode *CreateBranchNode(ExprNode *cond, StmtNode *ifbody, StmtNode *elsebody)
{
        StmtNode *BranchNode = calloc(1, sizeof(StmtNode));

        if (!BranchNode) {
                return NULL;
        }

        BranchNode->Op = ND_BRANCH;
        BranchNode->Brancing.cond = cond;
        BranchNode->Brancing.ifbody = ifbody;
        BranchNode->Brancing.elsebody = elsebody;
        return BranchNode;
}


struct StmtNode *CreateForNode(ExternalDeclNode *decl, StmtNode *init, ExprNode *cond, ExprNode *action, StmtNode *body)
{
        StmtNode *ForNode = calloc(1, sizeof(StmtNode));

        if (!ForNode) {
                return NULL;
        }

        ForNode->Op = ND_FOR;
        ForNode->For.decl = decl;
        ForNode->For.init = init;
        ForNode->For.cond = cond;
        ForNode->For.action = action;
        ForNode->For.body = body;
        return ForNode;
}

struct StmtNode *CreateWhileNode(ExprNode *cond, StmtNode *body)
{
        StmtNode *WhileNode = calloc(1, sizeof(StmtNode));

        if (!WhileNode) {
                return NULL;
        }

        WhileNode->Op = ND_WHILE;
        WhileNode->While.cond = cond;
        WhileNode->While.body = body;
        return WhileNode;
}

struct StmtNode *CreateStmtExprNode(ExprNode *expression)
{
        StmtNode *StmtExprNode = calloc(1, sizeof(StmtNode));

        if (!StmtExprNode) {
                return NULL;
        }

        StmtExprNode->Op = ND_EXPR;
        StmtExprNode->StmtExpr.expression = expression;
        return StmtExprNode;
}

struct StmtNode *CreateBlockNode(BlockArr statements)
{
        StmtNode *StmtBlockNode = calloc(1, sizeof(StmtNode));

        if (!StmtBlockNode) {
                return NULL;
        }

        StmtBlockNode->Op = ND_BLOCK;
        StmtBlockNode->Block.insturctions = statements;
        return StmtBlockNode;
}
