#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "parse.h"
#include "../lex.h"
#include "Arr.h"

ExprNode *CreateBinOpNode(BinOpKind op, ExprNode *left, ExprNode *right)
{
        ExprNode *BinOpNode = calloc(1, sizeof(ExprNode));

        if (!BinOpNode) {
                return NULL;
        }

        BinOpNode->Op = ND_BINOP;
        BinOpNode->BinOp.op = op;
        BinOpNode->BinOp.left = left;
        BinOpNode->BinOp.right = right;
        return BinOpNode;
}

ExprNode *CreateUnaryOpNode(UnaryOpKind op, ExprNode *operand)
{
        ExprNode *UnaryNode = calloc(1, sizeof(ExprNode));

        if (!UnaryNode) {
                return NULL;
        }

        UnaryNode->Op = ND_UNARY_OP;
        UnaryNode->UnaryOp.op = op;
        UnaryNode->UnaryOp.operand = operand;
        return UnaryNode;
}

ExprNode *CreateNumber(long long value)
{
        ExprNode *NumberNode = calloc(1, sizeof(ExprNode));

        if (!NumberNode) {
                return NULL;
        }

        NumberNode->Op = ND_NUMBER;
        NumberNode->Number.value = value;
        return NumberNode;
}

ExprNode *CreateVariable(const char *name, int length)
{
        ExprNode *VarNode = calloc(1, sizeof(ExprNode));

        if (!VarNode) {
                return NULL;
        }

        VarNode->Op = ND_VAR;
        VarNode->Variable.name = name;
        VarNode->Variable.length = length;
        return VarNode;
}

ExprNode *CreateCall(ExprNode *func, ExprArr arguments)
{
        ExprNode *CallNode = calloc(1, sizeof(ExprNode));

        if (!CallNode) {
                return NULL;
        }

        CallNode->Op = ND_CALL;
        CallNode->Call.func = func;
        CallNode->Call.arguments = arguments;
        return CallNode;
}

ExprNode *CreateAssigment(ExprNode *left, ExprNode *right)
{
        ExprNode *NodeAssigment = calloc(1, sizeof(ExprNode));

        if (!NodeAssigment) {
                return NULL;
        }

        NodeAssigment->Op = ND_ASSIGMENT;
        NodeAssigment->Assigment.l = left;
        NodeAssigment->Assigment.r = right;
        return NodeAssigment;
}
