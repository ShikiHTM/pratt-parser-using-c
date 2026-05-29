#pragma once

typedef enum {
    TOKEN_EOF,
    TOKEN_ATOM,
    TOKEN_OP
} TokenType;

typedef struct {
    TokenType type;
    char value[64];
} Token;