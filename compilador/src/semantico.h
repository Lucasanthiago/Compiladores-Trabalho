/* Analise semantica: declaracoes, escopos e controle de tipos. */
#ifndef CMINUS_SEMANTICO_H
#define CMINUS_SEMANTICO_H

#include "ast.h"

/* Percorre a arvore, preenche a tabela de simbolos e anota os nos com
 * simbolos e tipos. Devolve o numero de erros semanticos encontrados. */
int analisar_semantica(AstNode *programa);

#endif
