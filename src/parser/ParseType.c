#include "parse.h"
#include <stdio.h>

Type CreateType(TypeKind type, bool is_unsigned, int long_count)
{
Type t = {0};
t.type = type;
t.is_unsigned = is_unsigned;
t.long_count = long_count;
return t;
}

Type ParseType(void)
{
        bool is_unsigned = false;
        int long_count = 0;

     while (current_token.type == TK_LONG || current_token.type == TK_UNSIGNED) {
                if (match(TK_LONG))  {
                        long_count++;
                        if (long_count > 2) {
                        fprintf(stderr, "Error at line %d: 'long long long' is too long\n", previous_token.line);
                        exit(EXIT_FAILURE);
                }
        }
        else if (match(TK_UNSIGNED)) {
                if (is_unsigned) {
                        fprintf(stderr, "Error at line %d: duplicate 'unsigned'\n", previous_token.line);
                        exit(EXIT_FAILURE);
                }
                  is_unsigned = true;
        }
     }

     if (match(TK_VOID)) {
                if (is_unsigned ||  long_count > 0) {
                        fprintf(stderr, "Error at line %d: 'void' cannot be unsigned or long\n", previous_token.line);
                        exit(EXIT_FAILURE);
                }
                return CreateType(TY_VOID, false, 0);
        }


    if(match(TK_INT) || long_count > 0  || is_unsigned) {
        TypeKind type;
        if (long_count > 0) {
        type = is_unsigned ?  TY_ULONG : TY_LONG;
        }
        else {
        type = is_unsigned ? TY_UINT : TY_INT;
        }
        return CreateType(type, is_unsigned, long_count);
    }
 fprintf(stderr, "Error at line %d: Expected type specifier\n", current_token.line);
        exit(EXIT_FAILURE);
}

