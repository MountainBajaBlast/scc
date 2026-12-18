#ifndef LEX_H
#define LEX_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>

typedef enum {
        TK_INT, TK_IDENTIFIER, TK_IF, TK_ELSE,
        TK_FOR, TK_RBRACKET, TK_LBRACKET, TK_LPAREN, TK_RPAREN, TK_EOF, TK_SEMICOLON, TK_ADD,
        TK_MIN, TK_DIV, TK_MULT, TK_COMMA, TK_WHILE, TK_NUMBER, TK_CMP, TK_EQ, TK_RET,
        TK_NOTEQ, TK_NOT, TK_LESS, TK_GREATER, TK_LESSEQ, TK_GREATEREQ,  TK_VOID, TK_UNSIGNED, TK_LONG, TK_ERROR
} TokenType;

typedef struct Token {
        TokenType type;
        const char *start;
        int lenght;
        int line;
} Token;

typedef struct Scanner {
        const char *start;
        const char *current;
        int line;
} Scanner;

struct keyword {
        char *word;
        TokenType type;
};

extern struct keyword keywords[];

void CreateScanner(const char *source);
Token ScanTok(void);

#endif

