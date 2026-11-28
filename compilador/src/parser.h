/* Interface do analisador sintatico gerado pelo Bison. */
#ifndef CMINUS_PARSER_H
#define CMINUS_PARSER_H

#include "ast.h"

/* Le os tokens do analisador lexico e devolve a arvore sintatica, ou
 * NULL se houver erro sintatico (ja reportado pelo modulo diagnostico). */
AstNode *analisar_sintaxe(void);

#endif
