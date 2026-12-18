#include <stdio.h>

#include <string.h>
#include <ctype.h>
#include "lex.h"

static bool IsEnd(void);
static Token MakeToken(TokenType type);
static Token Identifier(void);
static Token number(void);
static TokenType IsKeyword(const char *start, int length);

Scanner scanner;

struct keyword keywords[] =
{
        {"int", TK_INT},
        {"return", TK_RET},
        {"if", TK_IF},
        {"else", TK_ELSE},
        {"while", TK_WHILE},
        {"for", TK_FOR},
        {"void", TK_VOID},
        {"unsigned", TK_UNSIGNED},
        {"long", TK_LONG}
};

void CreateScanner(const char *source)
{
        scanner.start = source;
        scanner.current = source;
        scanner.line = 1;
}

static Token MakeToken(TokenType type)
{
        Token token;
        token.type = type;
        token.start = scanner.start;
        token.line = scanner.line;
        token.lenght = (int)(scanner.current - scanner.start);
        return token;
}

static bool match(char expected)
{
        if (IsEnd()) return false;
        if (*scanner.current != expected) return false;
        scanner.current++;
        return true;
}

static char advance(void)
{
        scanner.current++;
        return scanner.current[-1];
}

static char peek(void)
{
	return *scanner.current;
}

static bool IsEnd(void)
{
        return *scanner.current == '\0';
}

static Token Identifier(void)
{
        while (isalpha(peek()) || isdigit(peek())) advance();

        int length = (int)(scanner.current - scanner.start);
        return MakeToken(IsKeyword(scanner.start, length));
}

static Token number(void)
{
        while (isdigit(peek())) advance();

        return MakeToken(TK_NUMBER);
}

static void skipWhitespace(void)
{
        for (;;) {
                char c = peek();
                switch (c) {
                case ' ':
                case '\r':
                case '\t':
                        advance();
                        break;
                case '\n':
                        scanner.line++;
                        advance();
                        break;
                default:
                        return;
                }
        }
}

static TokenType IsKeyword(const char *start, int length)
{
        for (size_t i = 0; i < sizeof(keywords) / sizeof(keywords[0]); i++) {
                if ((int)strlen(keywords[i].word) == length &&
                    memcmp(start, keywords[i].word, (size_t)length) == 0) {
                        return keywords[i].type;
                }
        }
        return TK_IDENTIFIER;
}

Token ScanTok(void)
{
        skipWhitespace();

        scanner.start = scanner.current;
         if (IsEnd()) return MakeToken(TK_EOF);

        char c = advance();

        if (isalpha(c)) return Identifier();
        if (isdigit(c)) return number();

        switch (c) {
        case '(': return MakeToken(TK_LPAREN);
        case ')': return MakeToken(TK_RPAREN);
        case '{': return MakeToken(TK_LBRACKET);
        case '}': return MakeToken(TK_RBRACKET);
        case ';': return MakeToken(TK_SEMICOLON);
        case ',': return MakeToken(TK_COMMA);
        case '-': return MakeToken(TK_MIN);
        case '+': return MakeToken(TK_ADD);
        case '/': return MakeToken(TK_DIV);
        case '*': return MakeToken(TK_MULT);

        case '>': return MakeToken(match('=') ? TK_GREATEREQ : TK_GREATER);
        case '<': return MakeToken(match('=') ? TK_LESSEQ : TK_LESS);
        case '=': return MakeToken(match('=') ? TK_CMP : TK_EQ);
        case '!': return MakeToken(match('=') ? TK_NOTEQ : TK_NOT);

        default:
                return MakeToken(TK_ERROR);
        }
}
                                                                                                                                                                                                  
                                                                                 

