#include "lexer.h"
#include <string.h>
#include <ctype.h>

#define MAX_TOKEN_SIZE 64

Lexer lexer_init(const char *source) {
    Lexer lexer;
    lexer.source = source;
    lexer.pos = 0;
    lexer.length = strlen(source);
    return lexer;
}

Token next_token(Lexer *lexer) {
    Token tok;
    memset(&tok.value, 0, sizeof(tok.value));

    while (lexer->pos < lexer->length && isspace(lexer->source[lexer->pos])) {
        lexer->pos++;
    }
    
    // EOF
    if(lexer->source[lexer->pos] == '\0') {
        tok.type = TOKEN_EOF;
        strcpy(tok.value, "EOF");
        return tok;
    }

    char c = lexer->source[lexer->pos];

    if(!isalnum(c)) {
        tok.type = TOKEN_OP;
        tok.value[0] = c;
        tok.value[1] = '\0';
        lexer->pos++;
        return tok;
    }

    tok.type = TOKEN_ATOM;
    int i = 0;

    while(lexer->pos < lexer->length && isalnum(lexer->source[lexer->pos])) {
        if(i < MAX_TOKEN_SIZE) {
            tok.value[i++] = lexer->source[lexer->pos];
        }
        lexer->pos++;
    }

    tok.value[i] = '\0';
    return tok;
}

Token peek_token(Lexer *lexer) {
    size_t saved_pos = lexer->pos;
    Token tok = next_token(lexer);
    lexer->pos = saved_pos;
    return tok;
}