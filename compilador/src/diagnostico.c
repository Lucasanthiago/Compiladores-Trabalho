/* Modulo de tratamento de erros.
 *
 * Todas as fases (lexica, sintatica e semantica) reportam erros por aqui,
 * no formato:
 *
 *   programa.cm:7:5: erro semantico: variavel 'x' nao foi declarada
 *       7 |     x = y + 1;
 *         |     ^
 *
 * A linha do codigo e o marcador ^ ajudam o usuario a achar o problema.
 * As cores so sao usadas quando a saida e um terminal. */

#include "diagnostico.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static const char *nome_arquivo = "entrada";
static char *fonte;
static size_t tamanho_fonte;
static int erros[3];
static int avisos;
static int usar_cores;

#define COR(c) (usar_cores ? (c) : "")
#define VERMELHO "\033[1;31m"
#define AMARELO "\033[1;33m"
#define CIANO "\033[1;36m"
#define NEGRITO "\033[1m"
#define NORMAL "\033[0m"

void diag_iniciar(const char *arquivo, const char *texto, size_t tamanho) {
    diag_finalizar();
    nome_arquivo = arquivo ? arquivo : "entrada";
    fonte = malloc(tamanho + 1);
    if (fonte) {
        memcpy(fonte, texto, tamanho);
        fonte[tamanho] = '\0';
        tamanho_fonte = tamanho;
    }
    memset(erros, 0, sizeof(erros));
    avisos = 0;
#ifdef _WIN32
    usar_cores = 0; /* o console antigo do Windows nao entende ANSI */
#else
    usar_cores = isatty(fileno(stderr)) && !getenv("NO_COLOR");
#endif
}

void diag_finalizar(void) {
    free(fonte);
    fonte = NULL;
    tamanho_fonte = 0;
}

/* Devolve o inicio da linha pedida (1-based) e seu tamanho. */
static const char *buscar_linha(int linha, size_t *comprimento) {
    size_t i = 0;
    int atual = 1;
    size_t inicio;

    if (!fonte || linha < 1)
        return NULL;
    while (atual < linha && i < tamanho_fonte) {
        if (fonte[i] == '\n')
            atual++;
        i++;
    }
    if (atual != linha)
        return NULL;
    inicio = i;
    while (i < tamanho_fonte && fonte[i] != '\n' && fonte[i] != '\r')
        i++;
    *comprimento = i - inicio;
    return fonte + inicio;
}

static void mostrar_trecho(int linha, int coluna, int comprimento,
                           const char *cor) {
    size_t tamanho_linha;
    const char *texto = buscar_linha(linha, &tamanho_linha);
    int i;

    if (!texto)
        return;
    fprintf(stderr, "%5d | %.*s\n", linha, (int)tamanho_linha, texto);
    fprintf(stderr, "      | ");
    /* Repete tabulacoes para o marcador ficar alinhado com o texto. */
    for (i = 1; i < coluna && (size_t)(i - 1) < tamanho_linha; i++)
        fputc(texto[i - 1] == '\t' ? '\t' : ' ', stderr);
    fputs(COR(cor), stderr);
    fputc('^', stderr);
    for (i = 1; i < comprimento; i++)
        fputc('~', stderr);
    fprintf(stderr, "%s\n", COR(NORMAL));
}

static const char *nome_fase(Fase fase) {
    switch (fase) {
    case FASE_LEXICA: return "erro léxico";
    case FASE_SINTATICA: return "erro sintático";
    case FASE_SEMANTICA: return "erro semântico";
    }
    return "erro";
}

void diag_erro(Fase fase, int linha, int coluna, int comprimento,
               const char *formato, ...) {
    va_list args;

    erros[fase]++;
    fprintf(stderr, "%s%s:%d:%d:%s %s%s:%s ", COR(NEGRITO), nome_arquivo,
            linha, coluna, COR(NORMAL), COR(VERMELHO), nome_fase(fase),
            COR(NORMAL));
    va_start(args, formato);
    vfprintf(stderr, formato, args);
    va_end(args);
    fputc('\n', stderr);
    mostrar_trecho(linha, coluna, comprimento > 0 ? comprimento : 1,
                   VERMELHO);
}

void diag_aviso(int linha, int coluna, int comprimento,
                const char *formato, ...) {
    va_list args;

    avisos++;
    fprintf(stderr, "%s%s:%d:%d:%s %saviso:%s ", COR(NEGRITO), nome_arquivo,
            linha, coluna, COR(NORMAL), COR(AMARELO), COR(NORMAL));
    va_start(args, formato);
    vfprintf(stderr, formato, args);
    va_end(args);
    fputc('\n', stderr);
    mostrar_trecho(linha, coluna, comprimento > 0 ? comprimento : 1,
                   AMARELO);
}

void diag_nota(int linha, int coluna, const char *formato, ...) {
    va_list args;

    if (linha > 0)
        fprintf(stderr, "%s%s:%d:%d:%s ", COR(NEGRITO), nome_arquivo, linha,
                coluna, COR(NORMAL));
    fprintf(stderr, "%snota:%s ", COR(CIANO), COR(NORMAL));
    va_start(args, formato);
    vfprintf(stderr, formato, args);
    va_end(args);
    fputc('\n', stderr);
}

int diag_total_erros(Fase fase) {
    return erros[fase];
}

int diag_total_avisos(void) {
    return avisos;
}
