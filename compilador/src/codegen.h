/* Geracao de codigo MIPS (assembly para os simuladores MARS e SPIM). */
#ifndef CMINUS_CODEGEN_H
#define CMINUS_CODEGEN_H

#include "ast.h"

#include <stddef.h>
#include <stdio.h>

/* Gera o programa inteiro. A arvore precisa ter passado pela analise
 * semantica sem erros. Devolve o numero de instrucoes emitidas. */
int gerar_codigo(AstNode *programa, FILE *saida, const char *arquivo_fonte,
                 const char *fonte, size_t tamanho_fonte);

#endif
