/* Compilador C-Minus -> MIPS.
 *
 * Uso: cminus programa.cm [-o saida.asm] [--tokens] [--arvore] [--tabela]
 *
 * Fases:
 *   1. analise lexica    (scanner.c)    - passagem completa, lista todos
 *                                          os erros lexicos
 *   2. analise sintatica (parser.y)     - Bison, monta a arvore sintatica
 *   3. analise semantica (semantico.c)  - tabela de simbolos e tipos
 *   4. geracao de codigo (codegen.c)    - assembly MIPS para MARS/SPIM
 *
 * Cada fase so roda se a anterior terminou sem erros. Os erros de todas
 * as fases passam pelo modulo diagnostico.c. */

#include "ast.h"
#include "codegen.h"
#include "diagnostico.h"
#include "parser.h"
#include "scanner.h"
#include "semantico.h"
#include "tabela.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#endif

typedef struct {
    const char *entrada;
    const char *saida;
    int mostrar_tokens;
    int mostrar_arvore;
    int mostrar_tabela;
} Opcoes;

static void uso(const char *programa) {
    fprintf(stderr,
            "Compilador C-Minus -> MIPS\n\n"
            "Uso: %s programa.cm [opcoes]\n\n"
            "Opcoes:\n"
            "  -o ARQUIVO   arquivo de saida (padrao: programa.asm)\n"
            "  --tokens     mostra os tokens reconhecidos\n"
            "  --arvore     mostra a arvore sintatica\n"
            "  --tabela     mostra a tabela de simbolos\n"
            "  --ajuda      mostra esta mensagem\n\n"
            "O arquivo gerado pode ser aberto no MARS ou executado com\n"
            "  spim -file programa.asm\n",
            programa);
}

static int ler_opcoes(int argc, char **argv, Opcoes *op) {
    int i;
    memset(op, 0, sizeof(*op));
    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-o") == 0 && i + 1 < argc)
            op->saida = argv[++i];
        else if (strcmp(argv[i], "--tokens") == 0)
            op->mostrar_tokens = 1;
        else if (strcmp(argv[i], "--arvore") == 0)
            op->mostrar_arvore = 1;
        else if (strcmp(argv[i], "--tabela") == 0)
            op->mostrar_tabela = 1;
        else if (strcmp(argv[i], "--ajuda") == 0 ||
                 strcmp(argv[i], "-h") == 0)
            return 0;
        else if (argv[i][0] == '-') {
            fprintf(stderr, "opcao desconhecida: %s\n\n", argv[i]);
            return 0;
        } else if (!op->entrada)
            op->entrada = argv[i];
        else {
            fprintf(stderr, "informe apenas um arquivo de entrada\n\n");
            return 0;
        }
    }
    return op->entrada != NULL;
}

/* programa.cm -> programa.asm */
static char *nome_saida_padrao(const char *entrada) {
    size_t n = strlen(entrada);
    const char *ponto = strrchr(entrada, '.');
    const char *barra = strrchr(entrada, '/');
    char *nome;

    if (ponto && (!barra || ponto > barra))
        n = (size_t)(ponto - entrada);
    nome = malloc(n + 5);
    if (!nome)
        abort();
    memcpy(nome, entrada, n);
    strcpy(nome + n, ".asm");
    return nome;
}

static void fase(int numero, const char *nome, const char *resultado) {
    int largura = 0;
    const char *p;

    /* Conta caracteres, nao bytes (os acentos ocupam 2 bytes em UTF-8). */
    for (p = nome; *p; p++)
        if ((*p & 0xC0) != 0x80)
            largura++;
    fflush(stderr);
    printf("  [%d/4] %s %.*s %s\n", numero, nome, 22 - largura,
           "......................", resultado);
    fflush(stdout);
}

static const char *plural(int n, const char *singular, const char *plural_) {
    return n == 1 ? singular : plural_;
}

static int interromper(Fase f, const char *singular, const char *plural_) {
    int n = diag_total_erros(f);
    printf("\nCompilação interrompida: %d %s %s. Nenhum código foi gerado.\n",
           n, plural(n, "erro", "erros"), plural(n, singular, plural_));
    return EXIT_FAILURE;
}

/* Fase 1: percorre todos os tokens uma vez, reportando os erros lexicos. */
static int analise_lexica(int mostrar_tokens) {
    Token t;
    int total = 0;

    if (mostrar_tokens)
        printf("\n%-6s %-6s %-10s %s\n", "LINHA", "COLUNA", "TOKEN", "LEXEMA");
    lexer_rewind();
    for (;;) {
        TokenKind k = lexer_next_token(&t);
        if (k == TOKEN_EOF)
            break;
        if (k == TOKEN_ERROR) {
            if (strncmp(t.error_message, "coment", 6) == 0)
                diag_erro(FASE_LEXICA, t.line, t.column, (int)t.length, "%s",
                          t.error_message);
            else
                diag_erro(FASE_LEXICA, t.line, t.column, (int)t.length,
                          "%s '%.*s'", t.error_message, (int)t.length,
                          t.lexeme);
            continue;
        }
        total++;
        if (mostrar_tokens)
            printf("%-6d %-6d %-10s %.*s\n", t.line, t.column,
                   token_kind_name(k), (int)t.length, t.lexeme);
    }
    if (mostrar_tokens)
        printf("\n");
    return total;
}

int main(int argc, char **argv) {
    Opcoes op;
    FILE *entrada, *saida;
    char *nome_saida;
    const char *fonte;
    size_t tamanho;
    AstNode *arvore;
    char resumo[128];
    int tokens, instrucoes, avisos;

#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8); /* acentos das mensagens no console */
#endif
    if (!ler_opcoes(argc, argv, &op)) {
        uso(argv[0]);
        return argc > 1 && (strcmp(argv[1], "--ajuda") == 0 ||
                            strcmp(argv[1], "-h") == 0)
                   ? EXIT_SUCCESS
                   : EXIT_FAILURE;
    }

    entrada = fopen(op.entrada, "rb");
    if (!entrada) {
        fprintf(stderr, "erro: não foi possível abrir '%s'\n", op.entrada);
        return EXIT_FAILURE;
    }
    if (!lexer_init(entrada)) {
        fprintf(stderr, "erro: falha ao ler '%s'\n", op.entrada);
        fclose(entrada);
        return EXIT_FAILURE;
    }
    fclose(entrada);
    fonte = lexer_source(&tamanho);
    diag_iniciar(op.entrada, fonte, tamanho);

    printf("Compilando %s\n", op.entrada);
    fflush(stdout);

    /* 1. Analise lexica */
    tokens = analise_lexica(op.mostrar_tokens);
    if (diag_total_erros(FASE_LEXICA)) {
        snprintf(resumo, sizeof(resumo), "%d %s", diag_total_erros(FASE_LEXICA),
                 plural(diag_total_erros(FASE_LEXICA), "erro", "erros"));
        fase(1, "análise léxica", resumo);
        return interromper(FASE_LEXICA, "léxico", "léxicos");
    }
    snprintf(resumo, sizeof(resumo), "ok (%d tokens)", tokens);
    fase(1, "análise léxica", resumo);

    /* 2. Analise sintatica */
    arvore = analisar_sintaxe();
    if (!arvore) {
        fase(2, "análise sintática", "erro");
        return interromper(FASE_SINTATICA, "sintático", "sintáticos");
    }
    fase(2, "análise sintática", "ok");
    if (op.mostrar_arvore) {
        printf("\nÁrvore sintática:\n");
        ast_print(stdout, arvore, 1);
        printf("\n");
    }

    /* 3. Analise semantica */
    analisar_semantica(arvore);
    avisos = diag_total_avisos();
    if (op.mostrar_tabela) {
        printf("\nTabela de símbolos:\n");
        tabela_imprimir(stdout);
        printf("\n");
    }
    if (diag_total_erros(FASE_SEMANTICA)) {
        snprintf(resumo, sizeof(resumo), "%d %s",
                 diag_total_erros(FASE_SEMANTICA),
                 plural(diag_total_erros(FASE_SEMANTICA), "erro", "erros"));
        fase(3, "análise semântica", resumo);
        ast_free(arvore);
        tabela_liberar();
        return interromper(FASE_SEMANTICA, "semântico", "semânticos");
    }
    snprintf(resumo, sizeof(resumo), "ok (%d símbolos, %d %s)",
             tabela_total_simbolos(), avisos, plural(avisos, "aviso", "avisos"));
    fase(3, "análise semântica", resumo);

    /* 4. Geracao de codigo */
    nome_saida = op.saida ? NULL : nome_saida_padrao(op.entrada);
    saida = fopen(op.saida ? op.saida : nome_saida, "w");
    if (!saida) {
        fprintf(stderr, "erro: não foi possível criar '%s'\n",
                op.saida ? op.saida : nome_saida);
        free(nome_saida);
        return EXIT_FAILURE;
    }
    instrucoes = gerar_codigo(arvore, saida, op.entrada, fonte, tamanho);
    fclose(saida);
    snprintf(resumo, sizeof(resumo), "ok (%d instruções)", instrucoes);
    fase(4, "geração de código", resumo);
    printf("\nCódigo MIPS gravado em %s\n", op.saida ? op.saida : nome_saida);

    free(nome_saida);
    ast_free(arvore);
    tabela_liberar();
    diag_finalizar();
    lexer_destroy();
    return EXIT_SUCCESS;
}
