#include <stdio.h>
#include "ast.h"

int main() {
    const char *source = "2 + 3 * 4 - 5 / 2";
    printf("Source: %s\n", source);   

    Lexer lexer = lexer_init(source);

    ASTNode *root = parse_expression(&lexer, 0);

    printf("AST: ");
    ast_print(root);
    printf("\nResult %lf\n", evaluate(root));
    free_ast(root);

    return 0;
}