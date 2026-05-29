#pragma once
#include <stddef.h>
#include "token.h"

typedef struct {
    const char *source;
    size_t pos;
    size_t length;
} Lexer;

Lexer lexer_init(const char *source);
Token next_token(Lexer *lexer);
Token peek_token(Lexer *lexer);