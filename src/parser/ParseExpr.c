#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "parse.h"
#include "../lex.h"
#include "Arr.h"

INITARR(ExprInit, ExprArr)
ARRFREE(ExprFree, ExprArr)
PUSH(ExprPush, ExprArr, ExprNode)
POP(ExprPop, ExprArr, ExprNode)
GET(ExprGet, ExprArr, ExprNode)

ExprNode *ParseUnary(void)
{
        if (match(TK_MIN) || match(TK_NOT)) {
                UnaryOpKind Op = (previous_token.type == TK_NOT) ? ND_UN_NOT : ND_UN_MIN;
                ExprNode *right = ParseUnary();
                return CreateUnaryOpNode(Op, right);
        }

        return ParseCall();
}

ExprNode *ParseFactor(void)
{
        ExprNode *Left = ParseUnary();

        while (match(TK_DIV) || match(TK_MULT)) {
                BinOpKind Op = (previous_token.type == TK_DIV) ? ND_DIV : ND_MUL;
                ExprNode *right = ParseUnary();
                Left = CreateBinOpNode(Op, Left, right);
        }

        return Left;
}

ExprNode *ParseTerm(void)
{
        ExprNode *Left = ParseFactor();

        while (match(TK_ADD) || match(TK_MIN)) {
                BinOpKind op = (previous_token.type == TK_MIN) ? ND_SUB : ND_ADD;
                ExprNode *right = ParseFactor();
                Left = CreateBinOpNode(op, Left, right);
        }

        return Left;
}

static BinOpKind GetComp(TokenType type)
{
        switch (type) {
        case TK_GREATER:
                return ND_GREATER;
        case TK_LESS:
                return ND_LESS;
        case TK_GREATEREQ:
                return ND_GREATEREQ;
        default:
                return ND_LESSEQ;
        }
}

ExprNode *ParseComp(void)
{
        ExprNode *Left = ParseTerm();

        while (match(TK_LESS) || match(TK_GREATER) || match(TK_LESSEQ) || match(TK_GREATEREQ)) {
                BinOpKind Op = GetComp(previous_token.type);
                ExprNode *right = ParseTerm();
                Left = CreateBinOpNode(Op, Left, right);
        }

        return Left;
}

ExprNode *ParseEquality(void)
{
        ExprNode *Left = ParseComp();

        while (match(TK_CMP) || match(TK_NOTEQ)) {
                BinOpKind Op = (previous_token.type == TK_CMP) ? ND_CMP : ND_NOTEQ;
                ExprNode *right = ParseComp();
                Left = CreateBinOpNode(Op, Left, right);
        }

        return Left;
}

ExprNode *ParseExpr(void)
{
        return ParseAssign();
}

ExprNode *ParseAssign(void)
{
        ExprNode *l = ParseEquality();

        if (match(TK_EQ)) {
                ExprNode *r = ParseAssign();
                l = CreateAssigment(l, r);
        }

        return l;
}

ExprNode *ParseCall(void)
{
        ExprNode *func = ParsePrimary();

        while (match(TK_LPAREN)) {
                ExprArr args;
                ExprInit(&args);

                if (current_token.type != TK_RPAREN) {
                        do {
                                ExprNode *arg = ParseExpr();

                                if (ExprPush(&args, arg) < 0) {
                                        fprintf(stderr, "Out of memory\n");
                                        exit(EXIT_FAILURE);
                                }
                        } while (match(TK_COMMA));
                }

                if (current_token.type != TK_RPAREN) {
                        fprintf(stderr, "Where's ')'. Are you retared?\n");
                        exit(EXIT_FAILURE);
                }

                advance_tok();
                func = CreateCall(func, args);
        }

        return func;
}

ExprNode *ParsePrimary(void)
{
        if (match(TK_NUMBER)) {
                return CreateNumber(strtoll(previous_token.start, NULL, 10));
        }

        if (match(TK_LPAREN)) {
                ExprNode *expr = ParseExpr();

                if (!match(TK_RPAREN)) {
                        perror("Are you retarded?");
                        exit(EXIT_FAILURE);
                }

                return expr;
        }

        if (match(TK_IDENTIFIER)) {
                return CreateVariable(previous_token.start, previous_token.lenght);
        }

        fprintf(stderr, "Error at line %d: Expected expression\n", current_token.line);
        exit(EXIT_FAILURE);
}


