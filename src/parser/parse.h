#ifndef PARSE_H
#define PARSE_H

#include <stdio.h>
#include <stddef.h>
#include <stdbool.h>
#include "../lex.h"

typedef struct ExprNode ExprNode;
typedef struct StmtNode StmtNode;
typedef struct ExternalDeclNode ExternalDeclNode;

typedef struct  BlockNode {
        ExternalDeclNode *decl;
        StmtNode *stmt;
} BlockNode;

typedef struct BlockArr {
        size_t len;
        size_t cap;
        BlockNode **nodes;
} BlockArr;


typedef enum TypeKind {
        TY_INT,
        TY_VOID,
        TY_UINT,
        TY_LONG,
        TY_ULONG
} TypeKind;



typedef struct Type {
	TypeKind type;
	bool is_unsigned;	
	int long_count;
} Type;


typedef enum ExprNdKind {
        ND_NULL,
        ND_BINOP,
        ND_CALL,
        ND_UNARY_OP,
        ND_ASSIGMENT,
        ND_NUMBER,
        ND_VAR
} ExprNdKind;

typedef enum UnaryOpKind {
        ND_UN_NULL,
        ND_UN_NOT,
        ND_UN_MIN
} UnaryOpKind;

typedef enum BinOpKind {
        ND_BIN_NULL,
        ND_ADD,
        ND_CMP,
        ND_SUB,
        ND_MUL,
        ND_DIV,
        ND_NOTEQ,
        ND_LESS,
        ND_GREATER,
        ND_LESSEQ,
        ND_GREATEREQ
} BinOpKind;

typedef struct ExprArr {
        size_t len;
        size_t cap;
        ExprNode **nodes;
} ExprArr;

struct ExprNode {
        ExprNdKind Op;
	Type *type;
	ExternalDeclNode *PointerToDecl;

        union {
                struct {
                        BinOpKind op;
                        ExprNode *left;
                        ExprNode *right;
                } BinOp;

                struct {
                        UnaryOpKind op;
                        ExprNode *operand;
                } UnaryOp;

                struct {
                        long long value;
                } Number;

                struct {
                        const char *name;
                        int length;
                } Variable;

                struct {
                        ExprNode *func;
                        ExprArr arguments;
                } Call;

                struct {
                        ExprNode *l;
                        ExprNode *r;
                } Assigment;
        };
};

typedef enum StmtNdKind {
        ND_RETURN,
        ND_BRANCH,
        ND_FOR,
        ND_WHILE,
        ND_EXPR,
        ND_BLOCK
} StmtNdKind;

typedef struct StmtArr {
        size_t len;
        size_t cap;
        StmtNode **nodes;
} StmtArr;

struct StmtNode {
        StmtNdKind Op;
	ExternalDeclNode *PointerToDecl;

        union {
                struct {
                        ExprNode *value;
                } Return;


                struct {
                        ExprNode *cond;
                        StmtNode *ifbody;
                        StmtNode *elsebody;
                } Brancing;

            
                struct {
                        ExprNode *cond;
                        ExprNode *action;
                        ExternalDeclNode *decl;
                        StmtNode *init;
                        StmtNode *body;
                } For;

                struct {
                        ExprNode *cond;
                        StmtNode *body;
                } While;

                struct {
                        ExprNode *expression;
                } StmtExpr;

                struct {
                        BlockArr insturctions;
                } Block;
        };
};

typedef struct DeclArr {
        size_t len;
        size_t cap;
        ExternalDeclNode **nodes;
} DeclArr;

typedef enum ExternalDeclNdKind {
        ND_VAR_DECL,
        ND_FUNC
} ExternalDeclNdKind;

struct ExternalDeclNode {
        ExternalDeclNdKind Op;

        union {
                struct {
                        Token name;
			Type type;
                        ExprNode *value;
                } VarDecl;

                struct FuncDef {
                        Token name;
			Type ret;
                        DeclArr params;
                        StmtNode *body;
                } FuncDef;
        };
};

extern Token current_token;
extern Token previous_token;

void advance_tok(void);
bool match(TokenType type);
Token peek(void);
Token consume(TokenType type, const char *message);
bool IsEnd(void);
bool IsItType(TokenType type);

void ExprInit(ExprArr *Pointer);
void ExprFree(ExprArr *Pointer);
int ExprPush(ExprArr *PointerArr, ExprNode *node);
ExprNode *ExprPop(ExprArr *PointerArr);
ExprNode *ExprGet(const ExprArr *PointerArr, size_t index);

void StmtInit(StmtArr *Pointer);
void StmtFree(StmtArr *Pointer);
int StmtPush(StmtArr *PointerArr, StmtNode *node);
StmtNode *StmtPop(StmtArr *PointerArr);
StmtNode *StmtGet(const StmtArr *PointerArr, size_t index);

void BlockInit(BlockArr *Pointer);
void BlockFree(BlockArr *Pointer);
int BlockPush(BlockArr *PointerArr, BlockNode *node);
BlockNode *BlockPop(BlockArr *PointerArr);
BlockNode *BlockGet(const BlockArr *PointerArr, size_t index);

void ExternalDeclInit(DeclArr *Pointer);
void ExternalDeclFree(DeclArr *Pointer);
int ExternalDeclPush(DeclArr *PointerArr, ExternalDeclNode *node);
ExternalDeclNode *ExternalDeclPop(DeclArr *PointerArr);
ExternalDeclNode *ExternalDeclGet(const DeclArr *PointerArr, size_t index);

ExprNode *CreateBinOpNode(BinOpKind op, ExprNode *left, ExprNode *right);
ExprNode *CreateUnaryOpNode(UnaryOpKind op, ExprNode *operand);
ExprNode *CreateNumber(long long value);
ExprNode *CreateVariable(const char *name, int length);
ExprNode *CreateCall(ExprNode *func, ExprArr arguments);
ExprNode *CreateAssigment(ExprNode *left, ExprNode *right);

StmtNode *CreateRetNode(ExprNode *value);
StmtNode *CreateBranchNode(ExprNode *cond, StmtNode *ifbody, StmtNode *elsebody);
StmtNode *CreateForNode(ExternalDeclNode *decl, StmtNode *init, ExprNode *cond, ExprNode *action, StmtNode *body);
StmtNode *CreateWhileNode(ExprNode *cond, StmtNode *body);
StmtNode *CreateStmtExprNode(ExprNode *expression);
StmtNode *CreateBlockNode(BlockArr statements);

BlockNode *CreateBlockDecl(ExternalDeclNode *decl);
BlockNode *CreateBlockStmt(StmtNode *stmt);

ExternalDeclNode *CreateVarDeclNode(Token name, ExprNode *value, Type type);
ExternalDeclNode *CreateFuncNode(Token name, DeclArr params, StmtNode *body, Type ret);

void FreeExpr(ExprNode *expr);
void FreeStmt(StmtNode *stmt);
void FreeDecl(ExternalDeclNode *decl);
void FreeFile(DeclArr *program);

DeclArr ParseFile(void);

ExprNode *ParseExpr(void);
ExprNode *ParseAssign(void);
ExprNode *ParseEquality(void);
ExprNode *ParseComp(void);
ExprNode *ParseTerm(void);
ExprNode *ParseFactor(void);
ExprNode *ParseUnary(void);
ExprNode *ParseCall(void);
ExprNode *ParsePrimary(void);

StmtNode *ParseStmt(void);
StmtNode *ParseRet(void);
StmtNode *ParseBranching(void);
StmtNode *ParseFor(void);
StmtNode *ParseWhile(void);
StmtNode *ParseStmtExpr(void);
StmtNode *ParseBlock(void);

ExternalDeclNode *ParseVarDecl(Token name, Type type);
ExternalDeclNode *ParseFunc(Token name, Type ret);
void ParseDecl(DeclArr *decls);

Type ParseType(void);
Type CreateType(TypeKind type, bool is_unsigned, int long_count);

#endif
