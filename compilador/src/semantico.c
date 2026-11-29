/* Analise semantica do C-Minus.
 *
 * Verificacoes feitas (todas reportadas pelo modulo diagnostico, sem
 * parar no primeiro erro):
 *
 * Declaracoes e escopos
 *   - uso de variavel ou funcao nao declarada;
 *   - nome declarado duas vezes no mesmo escopo (inclusive parametros);
 *   - variavel ou parametro do tipo void;
 *   - vetor com tamanho zero;
 *   - funcao main ausente, com parametros ou fora da ultima posicao;
 *   - variavel declarada e nunca usada (aviso).
 *
 * Controle de tipos
 *   - operandos de + - * / e dos operadores relacionais devem ser int;
 *   - vetor usado sem indice em conta, atribuicao, condicao ou retorno;
 *   - indice aplicado a algo que nao e vetor; indice que nao e int;
 *   - indice constante fora dos limites do vetor;
 *   - atribuicao a um vetor inteiro;
 *   - funcao void usada como valor;
 *   - variavel usada como funcao e funcao usada como variavel;
 *   - numero e tipo dos argumentos de uma chamada;
 *   - return com valor em funcao void e return sem valor em funcao int;
 *   - constante que nao cabe em 32 bits.
 *
 * As funcoes input() e output(x) do C-Minus sao pre-declaradas. */

#include "semantico.h"

#include "arvore_util.h"
#include "diagnostico.h"
#include "tabela.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static Simbolo *funcao_atual;
static int bytes_locais;
static int retornos_com_valor;
static int retornos_sem_valor;
static int blocos;

/* ------------------------------------------------------------------ */
/* Mensagens                                                           */

static void posicao(const AstNode *no, int *linha, int *coluna,
                    int *comprimento) {
    const AstNode *a = primeiro_token(no);
    const AstNode *b = ultimo_token(no);
    *linha = a ? a->line : 0;
    *coluna = a ? a->column : 0;
    *comprimento = 1;
    if (a && b && a->line == b->line)
        *comprimento = b->column + (int)strlen(b->lexeme) - a->column;
}

static void erro_em(const AstNode *no, const char *formato, ...) {
    char mensagem[512];
    int linha, coluna, comprimento;
    va_list args;

    va_start(args, formato);
    vsnprintf(mensagem, sizeof(mensagem), formato, args);
    va_end(args);
    posicao(no, &linha, &coluna, &comprimento);
    diag_erro(FASE_SEMANTICA, linha, coluna, comprimento, "%s", mensagem);
}

static void aviso_em(const AstNode *no, const char *formato, ...) {
    char mensagem[512];
    int linha, coluna, comprimento;
    va_list args;

    va_start(args, formato);
    vsnprintf(mensagem, sizeof(mensagem), formato, args);
    va_end(args);
    posicao(no, &linha, &coluna, &comprimento);
    diag_aviso(linha, coluna, comprimento, "%s", mensagem);
}

static void nota_declaracao(const Simbolo *s) {
    if (s->armazenamento == ARMAZ_EMBUTIDA)
        diag_nota(0, 0, "'%s' é uma função embutida do C-Minus", s->nome);
    else
        diag_nota(s->linha, s->coluna, "'%s' foi declarado aqui", s->nome);
}

static void aviso_nao_usado(Simbolo *s) {
    if (s->categoria == SIMB_FUNCAO || s->usado ||
        s->armazenamento == ARMAZ_PARAMETRO)
        return;
    if (s->categoria == SIMB_VETOR)
        diag_aviso(s->linha, s->coluna, (int)strlen(s->nome),
                   "vetor '%s' declarado mas nunca usado", s->nome);
    else
        diag_aviso(s->linha, s->coluna, (int)strlen(s->nome),
                   "variável '%s' declarada mas nunca usada", s->nome);
}

/* Nome legivel de uma expressao para as mensagens (primeiro token). */
static const char *texto_de(const AstNode *no) {
    const AstNode *t = primeiro_token(no);
    return t ? t->lexeme : "?";
}

/* ------------------------------------------------------------------ */
/* Utilitarios                                                         */

static Tipo tipo_especificado(const AstNode *type_specifier) {
    return no_eh(filho(type_specifier, 0), "VOID") ? TIPO_VOID : TIPO_INT;
}

/* Se a expressao for so uma constante (ex.: v[3]), devolve 1 e o valor. */
static int valor_constante(const AstNode *no, long long *valor) {
    while (no && !no->lexeme) {
        if (no->child_count == 1)
            no = no->children[0];
        else if (no_eh(no, "factor") && no->child_count == 3)
            no = no->children[1];
        else
            return 0;
    }
    if (!no_eh(no, "NUM"))
        return 0;
    *valor = strtoll(no->lexeme, NULL, 10);
    return 1;
}

static Tipo analisar_expressao(AstNode *e);

/* Exige que uma expressao seja um int (valor). */
static void exigir_int(const AstNode *no, Tipo tipo, const char *contexto) {
    if (tipo == TIPO_VETOR)
        erro_em(no, "vetor '%s' usado sem índice (em %s); use %s[i]",
                texto_de(no), contexto, texto_de(no));
    else if (tipo == TIPO_VOID)
        erro_em(no, "a função '%s' é void e não devolve valor (em %s)",
                texto_de(no), contexto);
}

/* ------------------------------------------------------------------ */
/* Declaracoes                                                         */

static int reportar_se_redeclarado(const AstNode *id) {
    Simbolo *anterior = tabela_buscar_no_escopo_atual(id->lexeme);
    if (!anterior)
        return 0;
    erro_em(id, "'%s' já foi declarado neste escopo", id->lexeme);
    nota_declaracao(anterior);
    return 1;
}

static void analisar_declaracao_variavel(AstNode *decl) {
    AstNode *id = filho(decl, 1);
    int eh_vetor = decl->child_count == 6;
    int tamanho = 0;
    Simbolo *s;

    int com_erro = 0;

    if (tipo_especificado(filho(decl, 0)) == TIPO_VOID) {
        erro_em(decl, "variável '%s' não pode ser do tipo void; só funções "
                      "podem ser void",
                id->lexeme);
        com_erro = 1;
    }
    if (reportar_se_redeclarado(id))
        return;
    if (eh_vetor) {
        AstNode *num = filho(decl, 3);
        long long valor = strtoll(num->lexeme, NULL, 10);
        if (valor <= 0) {
            erro_em(num, "o vetor '%s' precisa ter tamanho maior que zero",
                    id->lexeme);
            valor = 1;
            com_erro = 1;
        } else if (valor > 1000000) {
            erro_em(num, "o vetor '%s' é grande demais (máximo de 1000000 "
                         "posições)",
                    id->lexeme);
            valor = 1;
        }
        tamanho = (int)valor;
    }

    s = tabela_inserir(id->lexeme, eh_vetor ? SIMB_VETOR : SIMB_VARIAVEL,
                       TIPO_INT, id->line, id->column);
    s->tamanho_vetor = tamanho;
    s->usado = com_erro; /* sem aviso extra para declaracao ja com erro */
    if (s->nivel > 0) {
        s->armazenamento = ARMAZ_LOCAL;
        bytes_locais += eh_vetor ? 4 * tamanho : 4;
        /* Vetor local: deslocamento aponta para a posicao 0 (mais baixa). */
        s->deslocamento = -bytes_locais;
    }
    id->simbolo = s;
}

/* ------------------------------------------------------------------ */
/* Expressoes                                                          */

static Tipo analisar_var(AstNode *var) {
    AstNode *id = filho(var, 0);
    Simbolo *s = tabela_buscar(id->lexeme);
    int indexado = var->child_count == 4;

    if (indexado) {
        AstNode *indice = filho(var, 2);
        exigir_int(indice, analisar_expressao(indice), "índice de vetor");
    }
    if (!s) {
        erro_em(id, "variável '%s' não foi declarada", id->lexeme);
        /* Registra o nome para nao repetir o mesmo erro a cada uso. */
        s = tabela_inserir(id->lexeme,
                           indexado ? SIMB_VETOR : SIMB_VARIAVEL, TIPO_INT,
                           id->line, id->column);
        s->usado = 1;
        s->tamanho_vetor = -1;
        return var->tipo = TIPO_ERRO;
    }
    s->usado = 1;
    id->simbolo = s;
    if (s->categoria == SIMB_FUNCAO) {
        erro_em(id, "'%s' é uma função e foi usada como variável; para "
                    "chamá-la escreva %s(...)",
                id->lexeme, id->lexeme);
        return var->tipo = TIPO_ERRO;
    }
    if (indexado) {
        long long valor;
        if (s->categoria != SIMB_VETOR) {
            erro_em(var, "'%s' não é um vetor e não pode ser indexado",
                    id->lexeme);
            nota_declaracao(s);
            return var->tipo = TIPO_ERRO;
        }
        if (s->tamanho_vetor > 0 && valor_constante(filho(var, 2), &valor) &&
            valor >= s->tamanho_vetor) {
            erro_em(filho(var, 2), "índice %lld fora dos limites do vetor "
                                   "'%s', que tem %d posições (0 a %d)",
                    valor, id->lexeme, s->tamanho_vetor,
                    s->tamanho_vetor - 1);
        }
        return var->tipo = TIPO_INT;
    }
    return var->tipo = s->categoria == SIMB_VETOR ? TIPO_VETOR : TIPO_INT;
}

static Tipo analisar_chamada(AstNode *chamada) {
    AstNode *id = filho(chamada, 0);
    AstNode *args = filho(chamada, 2);
    Simbolo *s = tabela_buscar(id->lexeme);
    ListaNos lista = {0};
    size_t i;
    Tipo *tipos;

    lista_coletar(filho(args, 0), "arg_list", &lista);
    tipos = calloc(lista.tamanho + 1, sizeof(Tipo));
    if (!tipos)
        abort();
    for (i = 0; i < lista.tamanho; i++)
        tipos[i] = analisar_expressao(lista.itens[i]);

    if (!s) {
        erro_em(id, "função '%s' não foi declarada", id->lexeme);
        chamada->tipo = TIPO_ERRO;
    } else if (s->categoria != SIMB_FUNCAO) {
        erro_em(id, "'%s' não é uma função e não pode ser chamada",
                id->lexeme);
        nota_declaracao(s);
        s->usado = 1;
        chamada->tipo = TIPO_ERRO;
    } else {
        s->usado = 1;
        id->simbolo = s;
        if ((int)lista.tamanho != s->num_parametros) {
            erro_em(id, "a função '%s' espera %d argumento%s, mas recebeu %d",
                    id->lexeme, s->num_parametros,
                    s->num_parametros == 1 ? "" : "s", (int)lista.tamanho);
            nota_declaracao(s);
        }
        for (i = 0; i < lista.tamanho && (int)i < s->num_parametros; i++) {
            char contexto[128];
            if (s->parametro_vetor[i]) {
                if (tipos[i] != TIPO_VETOR && tipos[i] != TIPO_ERRO)
                    erro_em(lista.itens[i], "o argumento %d de '%s' deve "
                                            "ser um vetor (sem índice)",
                            (int)i + 1, id->lexeme);
            } else {
                snprintf(contexto, sizeof(contexto), "argumento %d de '%s'",
                         (int)i + 1, id->lexeme);
                exigir_int(lista.itens[i], tipos[i], contexto);
            }
        }
        chamada->tipo = s->tipo;
    }
    free(tipos);
    lista_liberar(&lista);
    return (Tipo)chamada->tipo;
}

static Tipo analisar_binaria(AstNode *e) {
    AstNode *esquerda = filho(e, 0);
    AstNode *operador = filho(filho(e, 1), 0);
    AstNode *direita = filho(e, 2);
    char contexto[64];
    Tipo te = analisar_expressao(esquerda);
    Tipo td = analisar_expressao(direita);

    snprintf(contexto, sizeof(contexto), "operação '%s'", operador->lexeme);
    exigir_int(esquerda, te, contexto);
    exigir_int(direita, td, contexto);
    return e->tipo = (te == TIPO_ERRO || td == TIPO_ERRO) ? TIPO_ERRO
                                                          : TIPO_INT;
}

static Tipo analisar_expressao(AstNode *e) {
    if (!e)
        return TIPO_ERRO;
    if (no_eh(e, "expression") && e->child_count == 3) {
        AstNode *var = filho(e, 0);
        AstNode *valor = filho(e, 2);
        Tipo tv = analisar_var(var);
        Tipo tval = analisar_expressao(valor);
        if (tv == TIPO_VETOR)
            erro_em(var, "não é possível atribuir a um vetor inteiro; "
                         "use um índice, como %s[i] = ...",
                    texto_de(var));
        exigir_int(valor, tval, "atribuição");
        return e->tipo = tv == TIPO_ERRO ? TIPO_ERRO : TIPO_INT;
    }
    if ((no_eh(e, "simple_expression") || no_eh(e, "additive_expression") ||
         no_eh(e, "term")) &&
        e->child_count == 3)
        return analisar_binaria(e);
    if (no_eh(e, "factor") && e->child_count == 3)
        return e->tipo = analisar_expressao(filho(e, 1));
    if (no_eh(e, "var"))
        return analisar_var(e);
    if (no_eh(e, "call"))
        return analisar_chamada(e);
    if (no_eh(e, "NUM")) {
        long long valor = strtoll(e->lexeme, NULL, 10);
        if (strlen(e->lexeme) > 10 || valor > 2147483647LL) {
            erro_em(e, "a constante %s não cabe em um int de 32 bits "
                       "(máximo 2147483647)",
                    e->lexeme);
            return e->tipo = TIPO_ERRO;
        }
        return e->tipo = TIPO_INT;
    }
    /* Nos com um unico filho: expression, simple_expression, ... */
    if (e->child_count == 1)
        return e->tipo = analisar_expressao(filho(e, 0));
    return e->tipo = TIPO_ERRO;
}

/* ------------------------------------------------------------------ */
/* Comandos                                                            */

static void analisar_composto(AstNode *composto, int escopo_da_funcao);

static void analisar_comando(AstNode *cmd) {
    AstNode *c = filho(cmd, 0);

    if (no_eh(c, "expression_stmt")) {
        if (c->child_count == 2)
            analisar_expressao(filho(c, 0));
    } else if (no_eh(c, "compound_stmt")) {
        analisar_composto(c, 0);
    } else if (no_eh(c, "selection_stmt") || no_eh(c, "iteration_stmt")) {
        AstNode *condicao = filho(c, 2);
        exigir_int(condicao, analisar_expressao(condicao),
                   no_eh(c, "selection_stmt") ? "condição do if"
                                              : "condição do while");
        analisar_comando(filho(c, 4));
        if (c->child_count == 7)
            analisar_comando(filho(c, 6));
    } else if (no_eh(c, "return_stmt")) {
        if (c->child_count == 3) {
            AstNode *valor = filho(c, 1);
            Tipo t = analisar_expressao(valor);
            if (funcao_atual && funcao_atual->tipo == TIPO_VOID)
                erro_em(c, "a função '%s' é void e não pode retornar um "
                           "valor; use apenas 'return;'",
                        funcao_atual->nome);
            else
                exigir_int(valor, t, "return");
            retornos_com_valor++;
        } else if (retornos_sem_valor++, funcao_atual &&
                   funcao_atual->tipo == TIPO_INT) {
            erro_em(c, "a função '%s' é do tipo int e precisa retornar um "
                       "valor, como 'return 0;'",
                    funcao_atual->nome);
        }
    }
}

static void analisar_composto(AstNode *composto, int escopo_da_funcao) {
    ListaNos declaracoes = {0}, comandos = {0};
    size_t i;

    if (!escopo_da_funcao) {
        char nome[96];
        const AstNode *chave = filho(composto, 0);
        snprintf(nome, sizeof(nome), "bloco L%d em %s", chave->line,
                 funcao_atual ? funcao_atual->nome : "?");
        blocos++;
        tabela_abrir_escopo(nome);
    }
    lista_coletar(filho(composto, 1), "local_declarations", &declaracoes);
    lista_coletar(filho(composto, 2), "statement_list", &comandos);
    for (i = 0; i < declaracoes.tamanho; i++)
        analisar_declaracao_variavel(declaracoes.itens[i]);
    for (i = 0; i < comandos.tamanho; i++)
        analisar_comando(comandos.itens[i]);
    if (!escopo_da_funcao)
        tabela_fechar_escopo(aviso_nao_usado);
    lista_liberar(&declaracoes);
    lista_liberar(&comandos);
}

/* ------------------------------------------------------------------ */
/* Funcoes                                                             */

static void analisar_funcao(AstNode *decl, int eh_ultima) {
    AstNode *id = filho(decl, 1);
    AstNode *params = filho(decl, 3);
    ListaNos lista = {0};
    Simbolo *f;
    char nome_escopo[96];
    size_t i;
    int n;

    reportar_se_redeclarado(id);
    f = tabela_inserir(id->lexeme, SIMB_FUNCAO,
                       tipo_especificado(filho(decl, 0)), id->line,
                       id->column);
    id->simbolo = f;
    lista_coletar(filho(params, 0), "param_list", &lista);
    if (lista.tamanho == 1 && no_eh(lista.itens[0], "VOID"))
        lista.tamanho = 0; /* params -> void */
    n = (int)lista.tamanho;
    f->num_parametros = n;
    f->parametro_vetor = calloc((size_t)n + 1, sizeof(int));
    if (!f->parametro_vetor)
        abort();

    funcao_atual = f;
    bytes_locais = 0;
    retornos_com_valor = 0;
    retornos_sem_valor = 0;
    snprintf(nome_escopo, sizeof(nome_escopo), "funcao %s", f->nome);
    tabela_abrir_escopo(nome_escopo);

    for (i = 0; i < lista.tamanho; i++) {
        AstNode *p = lista.itens[i];
        AstNode *pid = filho(p, 1);
        int eh_vetor = p->child_count == 4;
        Simbolo *ps;
        if (tipo_especificado(filho(p, 0)) == TIPO_VOID)
            erro_em(p, "parâmetro '%s' não pode ser do tipo void",
                    pid->lexeme);
        if (reportar_se_redeclarado(pid))
            continue;
        ps = tabela_inserir(pid->lexeme, eh_vetor ? SIMB_VETOR : SIMB_VARIAVEL,
                            TIPO_INT, pid->line, pid->column);
        ps->armazenamento = ARMAZ_PARAMETRO;
        ps->tamanho_vetor = eh_vetor ? -1 : 0;
        /* Argumentos empilhados da esquerda para a direita; depois vem
         * $ra e $fp antigo (8 bytes). */
        ps->deslocamento = 8 + 4 * (n - 1 - (int)i);
        pid->simbolo = ps;
        f->parametro_vetor[i] = eh_vetor;
    }

    /* O corpo da funcao compartilha o escopo dos parametros. */
    analisar_composto(filho(decl, 5), 1);
    tabela_fechar_escopo(aviso_nao_usado);
    f->tamanho_quadro = bytes_locais;

    if (f->tipo == TIPO_INT && retornos_com_valor + retornos_sem_valor == 0)
        aviso_em(id, "a função '%s' é do tipo int, mas não tem nenhum "
                     "'return'; o valor devolvido será indefinido",
                 f->nome);
    if (strcmp(f->nome, "main") == 0) {
        if (n > 0)
            erro_em(id, "a função main não deve ter parâmetros; use "
                        "main(void)");
        if (!eh_ultima)
            aviso_em(id, "no C-Minus a função main deve ser a última "
                         "declaração do programa");
    }
    funcao_atual = NULL;
    lista_liberar(&lista);
}

/* ------------------------------------------------------------------ */

static void declarar_embutidas(void) {
    Simbolo *input = tabela_inserir("input", SIMB_FUNCAO, TIPO_INT, 0, 0);
    Simbolo *output = tabela_inserir("output", SIMB_FUNCAO, TIPO_VOID, 0, 0);
    input->armazenamento = ARMAZ_EMBUTIDA;
    input->parametro_vetor = calloc(1, sizeof(int));
    output->armazenamento = ARMAZ_EMBUTIDA;
    output->num_parametros = 1;
    output->parametro_vetor = calloc(1, sizeof(int));
    if (!input->parametro_vetor || !output->parametro_vetor)
        abort();
}

int analisar_semantica(AstNode *programa) {
    ListaNos declaracoes = {0};
    Simbolo *main_simbolo;
    size_t i;

    tabela_iniciar();
    declarar_embutidas();
    blocos = 0;
    lista_coletar(filho(programa, 0), "declaration_list", &declaracoes);
    for (i = 0; i < declaracoes.tamanho; i++) {
        AstNode *d = filho(declaracoes.itens[i], 0);
        if (no_eh(d, "var_declaration"))
            analisar_declaracao_variavel(d);
        else
            analisar_funcao(d, i + 1 == declaracoes.tamanho);
    }

    main_simbolo = tabela_buscar("main");
    if (!main_simbolo || main_simbolo->categoria != SIMB_FUNCAO) {
        const AstNode *ultimo = ultimo_token(programa);
        diag_erro(FASE_SEMANTICA, ultimo ? ultimo->line : 1, 1, 1,
                  "o programa não tem a função main(void), por onde a "
                  "execução começa");
    }
    /* Fecha o escopo global (avisos de globais nao usadas). */
    tabela_fechar_escopo(aviso_nao_usado);
    lista_liberar(&declaracoes);
    return diag_total_erros(FASE_SEMANTICA);
}
