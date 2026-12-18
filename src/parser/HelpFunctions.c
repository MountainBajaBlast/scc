#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "parse.h"
#include "../lex.h"
#include "Arr.h"

void advance_tok(void)
{
        previous_token = current_token;
        current_token = ScanTok();
}

bool match(TokenType type)
{
        if (current_token.type != type) {
                return false;
        }

        advance_tok();
        return true;
}

Token peek(void)
{
        return current_token;
}

Token consume(TokenType type, const char *message)
{
        if (match(type)) {
                return previous_token;
        }

        Token token = peek();

        fprintf(stderr, "Error at line %d: %s\n", token.line, message);

        exit(EXIT_FAILURE);
}

bool IsEnd(void)
{
        return peek().type == TK_EOF;
}

bool IsItType(TokenType type)
{
   switch (type) {
	case TK_INT:
        case TK_VOID:
        case TK_UNSIGNED:
        case TK_LONG:
		return true;
	default: 
	       return false;
    }

}
