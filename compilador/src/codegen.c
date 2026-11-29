/* Geracao de codigo MIPS.
 *
 * Estrategia: maquina de pilha com acumulador.
 *   - Toda expressao deixa o resultado em $t0.
 *   - Em operacoes binarias, o operando da esquerda e empilhado, o da
 *     direita e calculado em $t0 e o da esquerda volta em $t1.
 *
 * Memoria:
 *   - Variaveis globais ficam no segmento .data com o prefixo g_
 *     (evita conflito com nomes de instrucoes, como "add" ou "b").
 *   - Cada chamada de funcao cria um registro de ativacao na pilha:
 *
 *        endereco alto
 *        | argumento 1   |  8 + 4*(n-1)($fp)
 *        | ...           |
 *        | argumento n   |  8($fp)
 *        | $ra           |  4($fp)
 *        | $fp antigo    |  0($fp)   <- $fp
 *        | locais ...    | -4($fp), -8($fp), ...
 *        endereco baixo  <- $sp
 *
 *   - Vetores locais ocupam 4*tamanho bytes; vetores passados como
 *     parametro sao passados por endereco.
 *   - O valor de retorno volta em $v0; quem chama desempilha os
 *     argumentos depois do jal.
 *
 * Erros em tempo de execucao: indice fora dos limites (para vetores de
 * tamanho conhecido) e divisao por zero imprimem uma mensagem e encerram
 * o programa. */

#include "codegen.h"

#include "arvore_util.h"
#include "tabela.h"

#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

static FILE *out;
static int instrucoes;
static int rotulos;
static int ultima_linha_comentada;
static const char *texto_fonte;
static size_t tamanho_texto;
static const Simbolo *funcao_atual;

/* ------------------------------------------------------------------ */
/* Emissao                                                             */

static void emitir(const char *formato, ...) {
    va_list args;
    fputs("        ", out);
    va_start(args, formato);
    vfprintf(out, formato, args);
    va_end(args);
    fputc('\n', out);
    instrucoes++;
}

static void rotulo(const char *formato, ...) {
    va_list args;
    va_start(args, formato);
    vfprintf(out, formato, args);
    va_end(args);
    fputs(":\n", out);
}

static int novo_rotulo(void) {
    return ++rotulos;
}

/* Comentario com a linha do codigo C-Minus correspondente. */
static void comentar_linha(int linha) {
    size_t i = 0, inicio, fim;
    int atual = 1;

    if (linha <= 0 || linha == ultima_linha_comentada || !texto_fonte)
        return;
    ultima_linha_comentada = linha;
    while (atual < linha && i < tamanho_texto) {
        if (texto_fonte[i] == '\n')
            atual++;
        i++;
    }
    while (i < tamanho_texto &&
           (texto_fonte[i] == ' ' || texto_fonte[i] == '\t'))
        i++;
    inicio = i;
    while (i < tamanho_texto && texto_fonte[i] != '\n' &&
           texto_fonte[i] != '\r')
        i++;
    fim = i;
    fprintf(out, "        # linha %d: %.*s\n", linha, (int)(fim - inicio),
            texto_fonte + inicio);
}

static void empilhar_t0(void) {
    emitir("addiu $sp, $sp, -4");
    emitir("sw    $t0, 0($sp)");
}

static void desempilhar_t1(void) {
    emitir("lw    $t1, 0($sp)");
    emitir("addiu $sp, $sp, 4");
}

/* Acesso relativo a $fp; usa $t2 se o deslocamento nao cabe em 16 bits. */
static void acesso_fp(const char *op, const char *reg, int deslocamento) {
    if (deslocamento >= -32768 && deslocamento <= 32767) {
        emitir("%-5s %s, %d($fp)", op, reg, deslocamento);
    } else {
        emitir("li    $t2, %d", deslocamento);
        emitir("addu  $t2, $fp, $t2");
        emitir("%-5s %s, 0($t2)", op, reg);
    }
}

/* ------------------------------------------------------------------ */
/* Expressoes                                                          */

static void gerar_expressao(const AstNode *e);

static const Simbolo *simbolo_da_var(const AstNode *var) {
    return filho(var, 0)->simbolo;
}

/* Endereco base de um vetor em $t0. */
static void base_do_vetor(const Simbolo *s) {
    if (s->armazenamento == ARMAZ_GLOBAL) {
        emitir("la    $t0, g_%s", s->nome);
    } else if (s->armazenamento == ARMAZ_PARAMETRO) {
        acesso_fp("lw", "$t0", s->deslocamento); /* recebido por endereco */
    } else if (s->deslocamento >= -32768) {
        emitir("addiu $t0, $fp, %d", s->deslocamento);
    } else {
        emitir("li    $t0, %d", s->deslocamento);
        emitir("addu  $t0, $fp, $t0");
    }
}

/* Endereco de v[indice] em $t0, com verificacao de limites. */
static void endereco_do_elemento(const AstNode *var) {
    const Simbolo *s = simbolo_da_var(var);

    gerar_expressao(filho(var, 2));
    if (s->tamanho_vetor > 0) {
        /* Comparacao sem sinal: indices negativos tambem falham. */
        emitir("li    $t1, %d", s->tamanho_vetor);
        emitir("sltu  $t1, $t0, $t1");
        emitir("beq   $t1, $zero, _erro_indice");
    }
    emitir("sll   $t0, $t0, 2");
    empilhar_t0();
    base_do_vetor(s);
    desempilhar_t1();
    emitir("addu  $t0, $t0, $t1");
}

static void carregar_var(const AstNode *var) {
    const Simbolo *s = simbolo_da_var(var);

    if (var->child_count == 4) {
        endereco_do_elemento(var);
        emitir("lw    $t0, 0($t0)");
    } else if (s->categoria == SIMB_VETOR) {
        base_do_vetor(s); /* vetor passado como argumento */
    } else if (s->armazenamento == ARMAZ_GLOBAL) {
        emitir("lw    $t0, g_%s", s->nome);
    } else {
        acesso_fp("lw", "$t0", s->deslocamento);
    }
}

static void gerar_atribuicao(const AstNode *e) {
    const AstNode *var = filho(e, 0);
    const Simbolo *s = simbolo_da_var(var);

    if (var->child_count == 4) {
        endereco_do_elemento(var);
        empilhar_t0();
        gerar_expressao(filho(e, 2));
        desempilhar_t1();
        emitir("sw    $t0, 0($t1)");
    } else {
        gerar_expressao(filho(e, 2));
        if (s->armazenamento == ARMAZ_GLOBAL)
            emitir("sw    $t0, g_%s", s->nome);
        else
            acesso_fp("sw", "$t0", s->deslocamento);
    }
    /* O valor da atribuicao continua em $t0 (permite a = b = 3). */
}

static void gerar_chamada(const AstNode *chamada) {
    const Simbolo *f = filho(chamada, 0)->simbolo;
    ListaNos args = {0};
    size_t i;

    lista_coletar(filho(filho(chamada, 2), 0), "arg_list", &args);
    if (strcmp(f->nome, "input") == 0 &&
        f->armazenamento == ARMAZ_EMBUTIDA) {
        emitir("li    $v0, 5            # input(): le um inteiro");
        emitir("syscall");
        emitir("move  $t0, $v0");
    } else if (strcmp(f->nome, "output") == 0 &&
               f->armazenamento == ARMAZ_EMBUTIDA) {
        gerar_expressao(args.itens[0]);
        emitir("move  $a0, $t0          # output(x): imprime x e quebra linha");
        emitir("li    $v0, 1");
        emitir("syscall");
        emitir("la    $a0, _nl");
        emitir("li    $v0, 4");
        emitir("syscall");
    } else {
        for (i = 0; i < args.tamanho; i++) {
            gerar_expressao(args.itens[i]);
            empilhar_t0();
        }
        emitir("jal   f_%s", f->nome);
        if (args.tamanho > 0)
            emitir("addiu $sp, $sp, %d", (int)(4 * args.tamanho));
        emitir("move  $t0, $v0");
    }
    lista_liberar(&args);
}

static void gerar_binaria(const AstNode *e) {
    const char *op = filho(filho(e, 1), 0)->lexeme;

    gerar_expressao(filho(e, 0));
    empilhar_t0();
    gerar_expressao(filho(e, 2));
    desempilhar_t1(); /* $t1 = esquerda, $t0 = direita */

    if (strcmp(op, "+") == 0) {
        emitir("addu  $t0, $t1, $t0");
    } else if (strcmp(op, "-") == 0) {
        emitir("subu  $t0, $t1, $t0");
    } else if (strcmp(op, "*") == 0) {
        emitir("mul   $t0, $t1, $t0");
    } else if (strcmp(op, "/") == 0) {
        emitir("beq   $t0, $zero, _erro_divisao");
        emitir("div   $t1, $t0");
        emitir("mflo  $t0");
    } else if (strcmp(op, "<") == 0) {
        emitir("slt   $t0, $t1, $t0");
    } else if (strcmp(op, ">") == 0) {
        emitir("slt   $t0, $t0, $t1");
    } else if (strcmp(op, "<=") == 0) {
        emitir("slt   $t0, $t0, $t1");
        emitir("xori  $t0, $t0, 1");
    } else if (strcmp(op, ">=") == 0) {
        emitir("slt   $t0, $t1, $t0");
        emitir("xori  $t0, $t0, 1");
    } else if (strcmp(op, "==") == 0) {
        emitir("subu  $t0, $t1, $t0");
        emitir("sltiu $t0, $t0, 1");
    } else if (strcmp(op, "!=") == 0) {
        emitir("subu  $t0, $t1, $t0");
        emitir("sltu  $t0, $zero, $t0");
    }
}

static void gerar_expressao(const AstNode *e) {
    if (!e)
        return;
    if (no_eh(e, "expression") && e->child_count == 3)
        gerar_atribuicao(e);
    else if ((no_eh(e, "simple_expression") ||
              no_eh(e, "additive_expression") || no_eh(e, "term")) &&
             e->child_count == 3)
        gerar_binaria(e);
    else if (no_eh(e, "factor") && e->child_count == 3)
        gerar_expressao(filho(e, 1));
    else if (no_eh(e, "var"))
        carregar_var(e);
    else if (no_eh(e, "call"))
        gerar_chamada(e);
    else if (no_eh(e, "NUM"))
        emitir("li    $t0, %s", e->lexeme);
    else if (e->child_count == 1)
        gerar_expressao(filho(e, 0));
}

/* ------------------------------------------------------------------ */
/* Comandos                                                            */

static void gerar_comando(const AstNode *cmd);

static void gerar_composto(const AstNode *composto) {
    ListaNos comandos = {0};
    size_t i;

    lista_coletar(filho(composto, 2), "statement_list", &comandos);
    for (i = 0; i < comandos.tamanho; i++)
        gerar_comando(comandos.itens[i]);
    lista_liberar(&comandos);
}

static void gerar_comando(const AstNode *cmd) {
    const AstNode *c = filho(cmd, 0);
    const AstNode *t = primeiro_token(c);

    if (!no_eh(c, "compound_stmt") && t)
        comentar_linha(t->line);

    if (no_eh(c, "expression_stmt")) {
        if (c->child_count == 2)
            gerar_expressao(filho(c, 0));
    } else if (no_eh(c, "compound_stmt")) {
        gerar_composto(c);
    } else if (no_eh(c, "selection_stmt")) {
        int senao = novo_rotulo(), fim = novo_rotulo();
        gerar_expressao(filho(c, 2));
        emitir("beq   $t0, $zero, L%d", c->child_count == 7 ? senao : fim);
        gerar_comando(filho(c, 4));
        if (c->child_count == 7) {
            emitir("j     L%d", fim);
            rotulo("L%d", senao);
            gerar_comando(filho(c, 6));
        }
        rotulo("L%d", fim);
    } else if (no_eh(c, "iteration_stmt")) {
        int inicio = novo_rotulo(), fim = novo_rotulo();
        rotulo("L%d", inicio);
        gerar_expressao(filho(c, 2));
        emitir("beq   $t0, $zero, L%d", fim);
        gerar_comando(filho(c, 4));
        ultima_linha_comentada = 0;
        emitir("j     L%d", inicio);
        rotulo("L%d", fim);
    } else if (no_eh(c, "return_stmt")) {
        if (c->child_count == 3) {
            gerar_expressao(filho(c, 1));
            emitir("move  $v0, $t0");
        }
        emitir("j     f_%s_fim", funcao_atual->nome);
    }
}

/* ------------------------------------------------------------------ */
/* Funcoes e programa                                                  */

static void gerar_funcao(const AstNode *decl) {
    const Simbolo *f = filho(decl, 1)->simbolo;

    funcao_atual = f;
    fprintf(out, "\n# funcao %s %s(%d parametro%s), %d bytes de locais\n",
            f->tipo == TIPO_VOID ? "void" : "int", f->nome, f->num_parametros,
            f->num_parametros == 1 ? "" : "s", f->tamanho_quadro);
    rotulo("f_%s", f->nome);
    emitir("addiu $sp, $sp, -8       # prologo");
    emitir("sw    $ra, 4($sp)");
    emitir("sw    $fp, 0($sp)");
    emitir("move  $fp, $sp");
    if (f->tamanho_quadro > 0) {
        if (f->tamanho_quadro <= 32767) {
            emitir("addiu $sp, $sp, -%d     # variaveis locais",
                   f->tamanho_quadro);
        } else {
            emitir("li    $t1, %d", f->tamanho_quadro);
            emitir("subu  $sp, $sp, $t1     # variaveis locais");
        }
    }
    gerar_composto(filho(decl, 5));
    rotulo("f_%s_fim", f->nome);
    emitir("move  $sp, $fp           # epilogo");
    emitir("lw    $fp, 0($sp)");
    emitir("lw    $ra, 4($sp)");
    emitir("addiu $sp, $sp, 8");
    emitir("jr    $ra");
}

int gerar_codigo(AstNode *programa, FILE *saida, const char *arquivo_fonte,
                 const char *fonte, size_t tamanho_fonte) {
    ListaNos declaracoes = {0};
    const Simbolo *s;
    size_t i;

    out = saida;
    instrucoes = 0;
    rotulos = 0;
    ultima_linha_comentada = 0;
    texto_fonte = fonte;
    tamanho_texto = tamanho_fonte;

    fprintf(out, "# Codigo MIPS gerado pelo compilador C-Minus\n");
    fprintf(out, "# Fonte: %s\n", arquivo_fonte);
    fprintf(out, "# Execute no MARS (Run > Assemble, depois Go) ou no SPIM "
                 "(spim -file arquivo.asm)\n\n");

    fprintf(out, "        .data\n");
    fprintf(out, "_nl:            .asciiz \"\\n\"\n");
    fprintf(out, "_msg_indice:    .asciiz \"\\nErro em tempo de execucao: "
                 "indice de vetor fora dos limites\\n\"\n");
    fprintf(out, "_msg_divisao:   .asciiz \"\\nErro em tempo de execucao: "
                 "divisao por zero\\n\"\n");
    fprintf(out, "        .align 2\n");
    for (s = tabela_primeiro(); s; s = s->proximo_geral) {
        if (s->armazenamento != ARMAZ_GLOBAL || s->categoria == SIMB_FUNCAO)
            continue;
        int espacos = 14 - (int)strlen(s->nome);
        if (espacos < 1)
            espacos = 1;
        if (s->categoria == SIMB_VETOR)
            fprintf(out, "g_%s:%*s.space %d   # int %s[%d]\n", s->nome,
                    espacos, "", 4 * s->tamanho_vetor, s->nome,
                    s->tamanho_vetor);
        else
            fprintf(out, "g_%s:%*s.word 0      # int %s\n", s->nome,
                    espacos, "", s->nome);
    }

    fprintf(out, "\n        .text\n        .globl main\n");
    fprintf(out, "# ponto de entrada: chama main() e encerra\n");
    rotulo("main");
    emitir("jal   f_main");
    emitir("li    $v0, 10");
    emitir("syscall");

    lista_coletar(filho(programa, 0), "declaration_list", &declaracoes);
    for (i = 0; i < declaracoes.tamanho; i++) {
        const AstNode *d = filho(declaracoes.itens[i], 0);
        if (no_eh(d, "fun_declaration"))
            gerar_funcao(d);
    }
    lista_liberar(&declaracoes);

    fprintf(out, "\n# tratamento de erros em tempo de execucao\n");
    rotulo("_erro_indice");
    emitir("la    $a0, _msg_indice");
    emitir("j     _erro_fim");
    rotulo("_erro_divisao");
    emitir("la    $a0, _msg_divisao");
    rotulo("_erro_fim");
    emitir("li    $v0, 4");
    emitir("syscall");
    emitir("li    $v0, 10");
    emitir("syscall");
    return instrucoes;
}
