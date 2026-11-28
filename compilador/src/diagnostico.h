/* Modulo de tratamento de erros: formato unico para todas as fases. */
#ifndef CMINUS_DIAGNOSTICO_H
#define CMINUS_DIAGNOSTICO_H

#include <stddef.h>

typedef enum {
    FASE_LEXICA,
    FASE_SINTATICA,
    FASE_SEMANTICA
} Fase;

/* Guarda o nome do arquivo e uma copia do codigo-fonte, usados para
 * mostrar a linha do erro com um marcador embaixo da coluna. */
void diag_iniciar(const char *arquivo, const char *fonte, size_t tamanho);
void diag_finalizar(void);

/* comprimento: quantos caracteres sublinhar a partir da coluna (>= 1). */
void diag_erro(Fase fase, int linha, int coluna, int comprimento,
               const char *formato, ...);
void diag_aviso(int linha, int coluna, int comprimento,
                const char *formato, ...);
/* Observacao ligada ao erro anterior (ex.: onde algo foi declarado). */
void diag_nota(int linha, int coluna, const char *formato, ...);

int diag_total_erros(Fase fase);
int diag_total_avisos(void);

#endif
