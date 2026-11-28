/* Tabela de simbolos.
 *
 * Estrutura: uma pilha de escopos. Cada escopo e uma tabela hash com
 * encadeamento (31 posicoes). A busca comeca no escopo do topo e desce
 * ate o global, o que implementa a regra de visibilidade do C-Minus
 * (o nome declarado no bloco mais interno esconde o de fora).
 *
 * Todos os simbolos tambem ficam numa lista geral, que nao e liberada ao
 * fechar o escopo: a geracao de codigo e a opcao --tabela ainda usam os
 * simbolos depois da analise semantica. */

#include "tabela.h"

#include <stdlib.h>
#include <string.h>

#define TAMANHO_HASH 31

typedef struct Escopo {
    char *nome;
    int nivel;
    Simbolo *baldes[TAMANHO_HASH];
    struct Escopo *pai;
} Escopo;

static Escopo *topo;
static Simbolo *todos, *ultimo;
static int total;
static char **nomes_escopos;
static int num_nomes_escopos;

static unsigned hash(const char *texto) {
    unsigned h = 0;
    while (*texto)
        h = h * 31 + (unsigned char)*texto++;
    return h % TAMANHO_HASH;
}

static char *duplicar(const char *texto) {
    size_t n = strlen(texto) + 1;
    char *copia = malloc(n);
    if (!copia)
        abort();
    memcpy(copia, texto, n);
    return copia;
}

void tabela_iniciar(void) {
    tabela_liberar();
    tabela_abrir_escopo("global");
}

void tabela_abrir_escopo(const char *nome) {
    Escopo *escopo = calloc(1, sizeof(*escopo));
    if (!escopo)
        abort();
    escopo->nome = duplicar(nome);
    escopo->nivel = topo ? topo->nivel + 1 : 0;
    escopo->pai = topo;
    topo = escopo;
    /* Guarda o nome para que os simbolos continuem apontando para ele. */
    nomes_escopos = realloc(nomes_escopos,
                            sizeof(char *) * (size_t)(num_nomes_escopos + 1));
    if (!nomes_escopos)
        abort();
    nomes_escopos[num_nomes_escopos++] = escopo->nome;
}

void tabela_fechar_escopo(void (*ao_fechar)(Simbolo *)) {
    Escopo *escopo = topo;
    int i;

    if (!escopo)
        return;
    if (ao_fechar) {
        for (i = 0; i < TAMANHO_HASH; i++) {
            Simbolo *s;
            for (s = escopo->baldes[i]; s; s = s->proximo_no_escopo)
                ao_fechar(s);
        }
    }
    topo = escopo->pai;
    free(escopo); /* o nome fica em nomes_escopos */
}

Simbolo *tabela_inserir(const char *nome, TipoSimbolo categoria, Tipo tipo,
                        int linha, int coluna) {
    Simbolo *s = calloc(1, sizeof(*s));
    unsigned h = hash(nome);

    if (!s)
        abort();
    s->nome = duplicar(nome);
    s->categoria = categoria;
    s->tipo = tipo;
    s->linha = linha;
    s->coluna = coluna;
    s->escopo = topo->nome;
    s->nivel = topo->nivel;
    s->armazenamento = topo->nivel == 0 ? ARMAZ_GLOBAL : ARMAZ_LOCAL;
    s->proximo_no_escopo = topo->baldes[h];
    topo->baldes[h] = s;
    if (ultimo)
        ultimo->proximo_geral = s;
    else
        todos = s;
    ultimo = s;
    total++;
    return s;
}

static Simbolo *buscar_em(Escopo *escopo, const char *nome) {
    Simbolo *s;
    for (s = escopo->baldes[hash(nome)]; s; s = s->proximo_no_escopo)
        if (strcmp(s->nome, nome) == 0)
            return s;
    return NULL;
}

Simbolo *tabela_buscar_no_escopo_atual(const char *nome) {
    return topo ? buscar_em(topo, nome) : NULL;
}

Simbolo *tabela_buscar(const char *nome) {
    Escopo *e;
    for (e = topo; e; e = e->pai) {
        Simbolo *s = buscar_em(e, nome);
        if (s)
            return s;
    }
    return NULL;
}

int tabela_nivel_atual(void) {
    return topo ? topo->nivel : -1;
}

const char *tabela_nome_escopo_atual(void) {
    return topo ? topo->nome : "";
}

static const char *nome_categoria(const Simbolo *s) {
    switch (s->categoria) {
    case SIMB_VARIAVEL: return "variavel";
    case SIMB_VETOR: return "vetor";
    case SIMB_FUNCAO: return "funcao";
    }
    return "?";
}

static const char *nome_armazenamento(const Simbolo *s) {
    switch (s->armazenamento) {
    case ARMAZ_GLOBAL: return "global";
    case ARMAZ_LOCAL: return "local";
    case ARMAZ_PARAMETRO: return "parametro";
    case ARMAZ_EMBUTIDA: return "embutida";
    }
    return "?";
}

void tabela_imprimir(FILE *saida) {
    Simbolo *s;

    fprintf(saida, "%-12s %-9s %-5s %-10s %-22s %-8s %s\n", "NOME",
            "CATEGORIA", "TIPO", "ARMAZEN.", "ESCOPO", "LINHA",
            "ENDERECO/INFO");
    for (s = todos; s; s = s->proximo_geral) {
        char info[64];
        if (s->categoria == SIMB_FUNCAO)
            snprintf(info, sizeof(info), "%d param., quadro %d bytes",
                     s->num_parametros, s->tamanho_quadro);
        else if (s->armazenamento == ARMAZ_GLOBAL)
            snprintf(info, sizeof(info), "g_%s", s->nome);
        else
            snprintf(info, sizeof(info), "%d($fp)", s->deslocamento);
        if (s->categoria == SIMB_VETOR && s->tamanho_vetor > 0) {
            size_t n = strlen(info);
            snprintf(info + n, sizeof(info) - n, ", %d posicoes",
                     s->tamanho_vetor);
        }
        char linha[16];
        if (s->linha > 0)
            snprintf(linha, sizeof(linha), "%d", s->linha);
        else
            snprintf(linha, sizeof(linha), "-");
        fprintf(saida, "%-12s %-9s %-5s %-10s %-22s %-8s %s\n", s->nome,
                nome_categoria(s), s->tipo == TIPO_VOID ? "void" : "int",
                nome_armazenamento(s), s->escopo, linha, info);
    }
}

Simbolo *tabela_primeiro(void) {
    return todos;
}

int tabela_total_simbolos(void) {
    return total;
}

void tabela_liberar(void) {
    Simbolo *s = todos;
    int i;

    while (topo)
        tabela_fechar_escopo(NULL);
    while (s) {
        Simbolo *proximo = s->proximo_geral;
        free(s->nome);
        free(s->parametro_vetor);
        free(s);
        s = proximo;
    }
    todos = ultimo = NULL;
    total = 0;
    for (i = 0; i < num_nomes_escopos; i++)
        free(nomes_escopos[i]);
    free(nomes_escopos);
    nomes_escopos = NULL;
    num_nomes_escopos = 0;
}
