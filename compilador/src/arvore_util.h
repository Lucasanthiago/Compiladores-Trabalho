/* Funcoes auxiliares para percorrer a arvore sintatica gerada pelo Bison.
 * Os nos tem o nome do nao terminal (ex.: "var_declaration") ou do token
 * (ex.: "ID"), como em parser.y. */
#ifndef CMINUS_ARVORE_UTIL_H
#define CMINUS_ARVORE_UTIL_H

#include "ast.h"

#include <stdlib.h>
#include <string.h>

static inline int no_eh(const AstNode *no, const char *nome) {
    return no && strcmp(no->name, nome) == 0;
}

static inline AstNode *filho(const AstNode *no, size_t i) {
    return no && i < no->child_count ? no->children[i] : NULL;
}

/* Primeiro token (folha com lexema) de uma subarvore: usado para indicar
 * a posicao de uma expressao nas mensagens de erro. */
static inline const AstNode *primeiro_token(const AstNode *no) {
    size_t i;
    if (!no)
        return NULL;
    if (no->lexeme)
        return no;
    for (i = 0; i < no->child_count; i++) {
        const AstNode *t = primeiro_token(no->children[i]);
        if (t)
            return t;
    }
    return NULL;
}

/* Ultimo token de uma subarvore (para sublinhar a expressao inteira). */
static inline const AstNode *ultimo_token(const AstNode *no) {
    size_t i;
    if (!no)
        return NULL;
    if (no->lexeme)
        return no;
    for (i = no->child_count; i > 0; i--) {
        const AstNode *t = ultimo_token(no->children[i - 1]);
        if (t)
            return t;
    }
    return NULL;
}

/* Listas recursivas a esquerda (declaration_list, param_list, ...):
 * coloca os elementos em ordem num vetor. O elemento e o ultimo filho e a
 * sublista e o primeiro filho quando o no tem mais de um filho. */
typedef struct {
    AstNode **itens;
    size_t tamanho;
} ListaNos;

static inline void lista_coletar(AstNode *no, const char *nome_lista,
                                 ListaNos *lista) {
    if (!no || no_eh(no, "epsilon"))
        return;
    if (no_eh(no, nome_lista)) {
        if (no->child_count == 1) {
            lista_coletar(no->children[0], nome_lista, lista);
        } else {
            lista_coletar(no->children[0], nome_lista, lista);
            lista_coletar(no->children[no->child_count - 1], nome_lista,
                          lista);
        }
        return;
    }
    lista->itens = realloc(lista->itens,
                           sizeof(AstNode *) * (lista->tamanho + 1));
    if (!lista->itens)
        abort();
    lista->itens[lista->tamanho++] = no;
}

static inline void lista_liberar(ListaNos *lista) {
    free(lista->itens);
    lista->itens = NULL;
    lista->tamanho = 0;
}

#endif
