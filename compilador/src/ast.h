#ifndef CMINUS_AST_H
#define CMINUS_AST_H

#include <stddef.h>
#include <stdio.h>

typedef struct AstNode AstNode;
struct Simbolo;

struct AstNode {
    const char *name;
    char *lexeme;
    int line;
    int column;
    size_t child_count;
    AstNode **children;
    /* Anotacoes preenchidas pela analise semantica e usadas na geracao
     * de codigo: simbolo ligado a um identificador e tipo da expressao. */
    struct Simbolo *simbolo;
    int tipo;
};

AstNode *ast_new(const char *name, size_t child_count, ...);
AstNode *ast_token(const char *name, const char *lexeme, size_t length,
                   int line, int column);
AstNode *ast_empty(void);
void ast_print(FILE *output, const AstNode *node, size_t depth);
void ast_free(AstNode *node);

#endif
