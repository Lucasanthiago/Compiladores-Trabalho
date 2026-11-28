/* Tabela de simbolos com escopos aninhados. */
#ifndef CMINUS_TABELA_H
#define CMINUS_TABELA_H

#include <stdio.h>

/* Tipos usados na verificacao de expressoes. */
typedef enum {
    TIPO_INT,
    TIPO_VOID,
    TIPO_VETOR, /* nome de vetor usado sem indice (endereco) */
    TIPO_ERRO   /* ja reportado: evita erros em cascata */
} Tipo;

typedef enum {
    SIMB_VARIAVEL,
    SIMB_VETOR,
    SIMB_FUNCAO
} TipoSimbolo;

typedef enum {
    ARMAZ_GLOBAL,    /* segmento .data */
    ARMAZ_LOCAL,     /* registro de ativacao, deslocamento negativo de $fp */
    ARMAZ_PARAMETRO, /* registro de ativacao, deslocamento positivo de $fp */
    ARMAZ_EMBUTIDA   /* input() e output() */
} Armazenamento;

typedef struct Simbolo {
    char *nome;
    TipoSimbolo categoria;
    Tipo tipo;            /* int ou void (tipo base / tipo de retorno) */
    Armazenamento armazenamento;
    int tamanho_vetor;    /* -1 para vetor recebido como parametro */
    int deslocamento;     /* em relacao a $fp (locais e parametros) */
    int linha, coluna;
    int usado;
    const char *escopo;   /* nome do escopo, para a listagem */
    int nivel;            /* 0 = global */
    /* Somente para funcoes. */
    int num_parametros;
    int *parametro_vetor; /* 1 se o parametro i e vetor */
    int tamanho_quadro;   /* bytes de variaveis locais */
    struct Simbolo *proximo_no_escopo;
    struct Simbolo *proximo_geral;
} Simbolo;

void tabela_iniciar(void);
void tabela_liberar(void);

void tabela_abrir_escopo(const char *nome);
/* Fecha o escopo atual; chama o callback para cada simbolo (ex.: aviso
 * de variavel nao usada). */
void tabela_fechar_escopo(void (*ao_fechar)(Simbolo *));

Simbolo *tabela_inserir(const char *nome, TipoSimbolo categoria, Tipo tipo,
                        int linha, int coluna);
Simbolo *tabela_buscar_no_escopo_atual(const char *nome);
Simbolo *tabela_buscar(const char *nome);
int tabela_nivel_atual(void);
const char *tabela_nome_escopo_atual(void);

/* Lista todos os simbolos ja inseridos (opcao --tabela). */
void tabela_imprimir(FILE *saida);
int tabela_total_simbolos(void);
/* Primeiro simbolo da lista geral (percorrer com proximo_geral). */
Simbolo *tabela_primeiro(void);

#endif
