#include "ast.h"
#include "stdlib.h"
#include <stdio.h>

int infix_binding_power(const char op) {
    float bp = 0;
    switch(op) {
        case '+': case '-':
            bp = 10;
            break;
        case '*': case '/':
            bp = 20;
            break;
    }
    return bp;
}

ASTNode* parse_expression(Lexer *lexer, int min_bp) {
    Token tok = next_token(lexer);
    ASTNode *lhs = malloc(sizeof(ASTNode));

    if(tok.type == TOKEN_ATOM) {
        lhs->type = AST_VALUE;
        lhs->token = tok;
        lhs->left = NULL;
        lhs->right = NULL;
    }
    else if (tok.type == TOKEN_OP && (tok.value[0] == '(')) {
        lhs = parse_expression(lexer, 0);

        Token next_tok = next_token(lexer);
        if(next_tok.type != TOKEN_OP || next_tok.value[0] != ')') {
            fprintf(stderr, "Expected ')'\n");
            free(lhs);
            return NULL;
        }
    }
    else if (tok.type == TOKEN_OP && tok.value[0] == '-') {
        lhs->type = AST_PREFIX;
        lhs->token = tok;
        lhs->left = NULL;

        lhs->right = parse_expression(lexer, 50);
    }
    else {
        fprintf(stderr, "Unexpected token: %s\n", tok.value);
        free(lhs);
        return NULL;
    }

    while(1) {
        Token next_tok = peek_token(lexer);
        if(next_tok.type == TOKEN_EOF || next_tok.type != TOKEN_OP) break;

        int op_bp = infix_binding_power(next_tok.value[0]);

        if(op_bp <= min_bp) break;

        next_token(lexer); // consume operator

        ASTNode *new_node = malloc(sizeof(ASTNode));
        new_node->type = AST_BINARY;
        new_node->token = next_tok;

        new_node->left = lhs;

        new_node->right = parse_expression(lexer, op_bp);

        lhs = new_node;
    }

    return lhs;
};

void ast_print(const ASTNode *node) {
    if (node == NULL) return;

    // tree format eg: (+ (* 2 3) 4)
    if (node->type == AST_BINARY) {
        printf("(%s ", node->token.value);
        ast_print(node->left);
        printf(" ");
        ast_print(node->right);
        printf(")");
    } else if (node->type == AST_PREFIX) {
        printf("(%s ", node->token.value);
        ast_print(node->right);
        printf(")");
    } else if (node->type == AST_VALUE) {
        printf("%s", node->token.value);
    }
}

void free_ast(ASTNode *node) {
    if( node == NULL) return;
    free_ast(node->left);
    free_ast(node->right);
    free(node);
}

double evaluate(const ASTNode *node) {
    if (node == NULL) return 0;

    if(node->type == AST_VALUE) {
        return atof(node->token.value);
    }

    if(node->type == AST_PREFIX) {
        double right_val = evaluate(node->right);
        if(node->token.value[0] == '-') {
            return -right_val;
        }
        return right_val;
    }

    if(node->type == AST_BINARY) {
        double left_val = evaluate(node->left);
        double right_val = evaluate(node->right);

        switch(node->token.value[0]) {
            case '+': return left_val + right_val;
            case '-': return left_val - right_val;
            case '*': return left_val * right_val;
            case '/': 
                if(right_val == 0) {
                    fprintf(stderr, "Error: Division by zero\n");
                    exit(EXIT_FAILURE);
                }
                return left_val / right_val;
            default:
                fprintf(stderr, "Unknown operator: %s\n", node->token.value);
                exit(EXIT_FAILURE);
        }
    }

    return 0.0;
}