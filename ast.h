#pragma once
#include "token.h"
#include "lexer.h"

typedef enum {
    AST_VALUE,
    AST_BINARY,
    AST_PREFIX
} ASTNodeType;

typedef struct ASTNode {
    ASTNodeType type;
    Token token;

    struct ASTNode *left;
    struct ASTNode *right;
} ASTNode;

void ast_print(const ASTNode *node);
int infix_binding_power(const char op);
ASTNode* parse_expression(Lexer *lexer, int min_bp);
double evaluate(const ASTNode *node);
void free_ast(ASTNode *node);