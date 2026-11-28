/* Analisador sintatico do C-Minus (GNU Bison).
 * Gramatica: as 29 regras da BNF do C-Minus. Cada reducao cria um no da
 * arvore sintatica, usada depois pela analise semantica e pela geracao
 * de codigo. Os erros sintaticos sao reportados em portugues pelo modulo
 * diagnostico, dizendo o que era esperado. */

%code requires {
#include "ast.h"
}

%{
#include "parser.h"
#include "diagnostico.h"
#include "scanner.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static Token current_token;
static Token previous_token;
static int has_previous;
static AstNode *parse_tree;

static int yylex(void);
static void yyerror(const char *message);
%}

%locations
%define parse.error custom
%define parse.lac full
%expect 0

%union {
  AstNode *node;
}

%token <node> ELSE "else" IF "if" INT "int" RETURN "return"
%token <node> VOID "void" WHILE "while"
%token <node> LE "<=" GE ">=" EQ "==" NE "!="
%token <node> PLUS "+" MINUS "-" TIMES "*" OVER "/"
%token <node> LT "<" GT ">" ASSIGN "="
%token <node> SEMI ";" COMMA ","
%token <node> LPAREN "(" RPAREN ")"
%token <node> LBRACKET "[" RBRACKET "]"
%token <node> LBRACE "{" RBRACE "}"
%token <node> ID "identificador" NUM "número"

%type <node> program declaration_list declaration var_declaration
%type <node> type_specifier fun_declaration params param_list param
%type <node> compound_stmt local_declarations statement_list statement
%type <node> expression_stmt selection_stmt iteration_stmt return_stmt
%type <node> expression var simple_expression relop additive_expression
%type <node> addop term mulop factor call args arg_list

%destructor { ast_free($$); } <node>

%precedence IF_WITHOUT_ELSE
%precedence ELSE

%start program

%%

program:
    declaration_list { parse_tree = ast_new("program", 1, $1); $$ = NULL; }
;

declaration_list:
    declaration { $$ = ast_new("declaration_list", 1, $1); }
  | declaration_list declaration
      { $$ = ast_new("declaration_list", 2, $1, $2); }
;

declaration:
    var_declaration { $$ = ast_new("declaration", 1, $1); }
  | fun_declaration { $$ = ast_new("declaration", 1, $1); }
;

var_declaration:
    type_specifier ID SEMI
      { $$ = ast_new("var_declaration", 3, $1, $2, $3); }
  | type_specifier ID LBRACKET NUM RBRACKET SEMI
      { $$ = ast_new("var_declaration", 6, $1, $2, $3, $4, $5, $6); }
;

type_specifier:
    INT { $$ = ast_new("type_specifier", 1, $1); }
  | VOID { $$ = ast_new("type_specifier", 1, $1); }
;

fun_declaration:
    type_specifier ID LPAREN params RPAREN compound_stmt
      { $$ = ast_new("fun_declaration", 6, $1, $2, $3, $4, $5, $6); }
;

params:
    param_list { $$ = ast_new("params", 1, $1); }
  | VOID { $$ = ast_new("params", 1, $1); }
;

param_list:
    param { $$ = ast_new("param_list", 1, $1); }
  | param_list COMMA param
      { $$ = ast_new("param_list", 3, $1, $2, $3); }
;

param:
    type_specifier ID { $$ = ast_new("param", 2, $1, $2); }
  | type_specifier ID LBRACKET RBRACKET
      { $$ = ast_new("param", 4, $1, $2, $3, $4); }
;

compound_stmt:
    LBRACE local_declarations statement_list RBRACE
      { $$ = ast_new("compound_stmt", 4, $1, $2, $3, $4); }
;

local_declarations:
    %empty { $$ = ast_new("local_declarations", 1, ast_empty()); }
  | local_declarations var_declaration
      { $$ = ast_new("local_declarations", 2, $1, $2); }
;

statement_list:
    %empty { $$ = ast_new("statement_list", 1, ast_empty()); }
  | statement_list statement
      { $$ = ast_new("statement_list", 2, $1, $2); }
;

statement:
    expression_stmt { $$ = ast_new("statement", 1, $1); }
  | compound_stmt { $$ = ast_new("statement", 1, $1); }
  | selection_stmt { $$ = ast_new("statement", 1, $1); }
  | iteration_stmt { $$ = ast_new("statement", 1, $1); }
  | return_stmt { $$ = ast_new("statement", 1, $1); }
;

expression_stmt:
    expression SEMI { $$ = ast_new("expression_stmt", 2, $1, $2); }
  | SEMI { $$ = ast_new("expression_stmt", 1, $1); }
;

selection_stmt:
    IF LPAREN expression RPAREN statement %prec IF_WITHOUT_ELSE
      { $$ = ast_new("selection_stmt", 5, $1, $2, $3, $4, $5); }
  | IF LPAREN expression RPAREN statement ELSE statement
      { $$ = ast_new("selection_stmt", 7, $1, $2, $3, $4, $5, $6, $7); }
;

iteration_stmt:
    WHILE LPAREN expression RPAREN statement
      { $$ = ast_new("iteration_stmt", 5, $1, $2, $3, $4, $5); }
;

return_stmt:
    RETURN SEMI { $$ = ast_new("return_stmt", 2, $1, $2); }
  | RETURN expression SEMI
      { $$ = ast_new("return_stmt", 3, $1, $2, $3); }
;

expression:
    var ASSIGN expression { $$ = ast_new("expression", 3, $1, $2, $3); }
  | simple_expression { $$ = ast_new("expression", 1, $1); }
;

var:
    ID { $$ = ast_new("var", 1, $1); }
  | ID LBRACKET expression RBRACKET
      { $$ = ast_new("var", 4, $1, $2, $3, $4); }
;

simple_expression:
    additive_expression relop additive_expression
      { $$ = ast_new("simple_expression", 3, $1, $2, $3); }
  | additive_expression { $$ = ast_new("simple_expression", 1, $1); }
;

relop:
    LE { $$ = ast_new("relop", 1, $1); }
  | LT { $$ = ast_new("relop", 1, $1); }
  | GT { $$ = ast_new("relop", 1, $1); }
  | GE { $$ = ast_new("relop", 1, $1); }
  | EQ { $$ = ast_new("relop", 1, $1); }
  | NE { $$ = ast_new("relop", 1, $1); }
;

additive_expression:
    additive_expression addop term
      { $$ = ast_new("additive_expression", 3, $1, $2, $3); }
  | term { $$ = ast_new("additive_expression", 1, $1); }
;

addop:
    PLUS { $$ = ast_new("addop", 1, $1); }
  | MINUS { $$ = ast_new("addop", 1, $1); }
;

term:
    term mulop factor
      { $$ = ast_new("term", 3, $1, $2, $3); }
  | factor { $$ = ast_new("term", 1, $1); }
;

mulop:
    TIMES { $$ = ast_new("mulop", 1, $1); }
  | OVER { $$ = ast_new("mulop", 1, $1); }
;

factor:
    LPAREN expression RPAREN
      { $$ = ast_new("factor", 3, $1, $2, $3); }
  | var { $$ = ast_new("factor", 1, $1); }
  | call { $$ = ast_new("factor", 1, $1); }
  | NUM { $$ = ast_new("factor", 1, $1); }
;

call:
    ID LPAREN args RPAREN { $$ = ast_new("call", 4, $1, $2, $3, $4); }
;

args:
    %empty { $$ = ast_new("args", 1, ast_empty()); }
  | arg_list { $$ = ast_new("args", 1, $1); }
;

arg_list:
    expression { $$ = ast_new("arg_list", 1, $1); }
  | arg_list COMMA expression
      { $$ = ast_new("arg_list", 3, $1, $2, $3); }
;

%%

static int yylex(void) {
    TokenKind kind;
    int token;

    if (current_token.lexeme) {
        previous_token = current_token;
        has_previous = 1;
    }
    for (;;) {
        kind = lexer_next_token(&current_token);

        yylloc.first_line = current_token.line;
        yylloc.last_line = current_token.line;
        yylloc.first_column = current_token.column;
        yylloc.last_column = current_token.column +
                             (current_token.length ? (int)current_token.length - 1 : 0);

        /* Erros lexicos ja foram reportados na passagem anterior. */
        if (kind == TOKEN_ERROR)
            continue;
        break;
    }

    switch (kind) {
    case TOKEN_EOF: return 0;
    case TOKEN_ELSE: token = ELSE; break;
    case TOKEN_IF: token = IF; break;
    case TOKEN_INT: token = INT; break;
    case TOKEN_RETURN: token = RETURN; break;
    case TOKEN_VOID: token = VOID; break;
    case TOKEN_WHILE: token = WHILE; break;
    case TOKEN_LE: token = LE; break;
    case TOKEN_GE: token = GE; break;
    case TOKEN_EQ: token = EQ; break;
    case TOKEN_NE: token = NE; break;
    case TOKEN_PLUS: token = PLUS; break;
    case TOKEN_MINUS: token = MINUS; break;
    case TOKEN_TIMES: token = TIMES; break;
    case TOKEN_OVER: token = OVER; break;
    case TOKEN_LT: token = LT; break;
    case TOKEN_GT: token = GT; break;
    case TOKEN_ASSIGN: token = ASSIGN; break;
    case TOKEN_SEMI: token = SEMI; break;
    case TOKEN_COMMA: token = COMMA; break;
    case TOKEN_LPAREN: token = LPAREN; break;
    case TOKEN_RPAREN: token = RPAREN; break;
    case TOKEN_LBRACKET: token = LBRACKET; break;
    case TOKEN_RBRACKET: token = RBRACKET; break;
    case TOKEN_LBRACE: token = LBRACE; break;
    case TOKEN_RBRACE: token = RBRACE; break;
    case TOKEN_ID: token = ID; break;
    case TOKEN_NUM: token = NUM; break;
    default: return YYUNDEF;
    }

    yylval.node = ast_token(token_kind_name(kind), current_token.lexeme,
                            current_token.length, current_token.line,
                            current_token.column);
    return token;
}

/* Nome de um simbolo terminal para as mensagens: 'x', identificador... */
static void descrever_simbolo(yysymbol_kind_t simbolo, char *buffer,
                              size_t tamanho) {
    const char *nome;
    size_t n;

    switch (simbolo) {
    case YYSYMBOL_YYEOF: snprintf(buffer, tamanho, "fim do arquivo"); return;
    case YYSYMBOL_ID: snprintf(buffer, tamanho, "identificador"); return;
    case YYSYMBOL_NUM: snprintf(buffer, tamanho, "número"); return;
    default: break;
    }
    nome = yysymbol_name(simbolo);
    n = strlen(nome);
    if (n >= 2 && nome[0] == '"' && nome[n - 1] == '"')
        snprintf(buffer, tamanho, "'%.*s'", (int)(n - 2), nome + 1);
    else
        snprintf(buffer, tamanho, "'%s'", nome);
}

/* Descricao do token encontrado, com o lexema quando ajuda. */
static void descrever_encontrado(yysymbol_kind_t simbolo, char *buffer,
                                 size_t tamanho) {
    if (simbolo == YYSYMBOL_ID)
        snprintf(buffer, tamanho, "o identificador '%.*s'",
                 (int)current_token.length, current_token.lexeme);
    else if (simbolo == YYSYMBOL_NUM)
        snprintf(buffer, tamanho, "o número %.*s",
                 (int)current_token.length, current_token.lexeme);
    else if (simbolo == YYSYMBOL_YYEOF)
        snprintf(buffer, tamanho, "o fim do arquivo");
    else {
        char nome[64];
        descrever_simbolo(simbolo, nome, sizeof(nome));
        snprintf(buffer, tamanho, "%s", nome);
    }
}

static int yyreport_syntax_error(const yypcontext_t *ctx) {
    yysymbol_kind_t encontrado = yypcontext_token(ctx);
    const YYLTYPE *loc = yypcontext_location(ctx);
    int total = yypcontext_expected_tokens(ctx, NULL, 0);
    yysymbol_kind_t *esperados = NULL;
    char texto_encontrado[128];
    char lista[512] = "";
    int espera_ponto_virgula = 0, espera_fecha_parenteses = 0;
    int espera_fecha_colchete = 0, espera_declaracao = 0;
    int anterior_fecha_comando;
    int i;

    if (total > 0) {
        esperados = malloc(sizeof(*esperados) * (size_t)total);
        if (!esperados)
            return YYENOMEM;
        total = yypcontext_expected_tokens(ctx, esperados, total);
    }
    for (i = 0; i < total; i++) {
        char nome[64];
        size_t usado = strlen(lista);
        if (esperados[i] == YYSYMBOL_SEMI)
            espera_ponto_virgula = 1;
        if (esperados[i] == YYSYMBOL_RPAREN)
            espera_fecha_parenteses = 1;
        if (esperados[i] == YYSYMBOL_RBRACKET)
            espera_fecha_colchete = 1;
        if (esperados[i] == YYSYMBOL_INT)
            espera_declaracao = 1;
        descrever_simbolo(esperados[i], nome, sizeof(nome));
        snprintf(lista + usado, sizeof(lista) - usado, "%s%s",
                 i == 0 ? "" : (i == total - 1 ? " ou " : ", "), nome);
    }
    descrever_encontrado(encontrado, texto_encontrado,
                         sizeof(texto_encontrado));
    anterior_fecha_comando = has_previous &&
                             (previous_token.kind == TOKEN_SEMI ||
                              previous_token.kind == TOKEN_LBRACE ||
                              previous_token.kind == TOKEN_RBRACE);

    if (espera_ponto_virgula && has_previous && !anterior_fecha_comando &&
        (encontrado == YYSYMBOL_YYEOF ||
         loc->first_line > previous_token.line ||
         encontrado == YYSYMBOL_ELSE || encontrado == YYSYMBOL_RBRACE ||
         encontrado == YYSYMBOL_ID || encontrado == YYSYMBOL_NUM ||
         encontrado == YYSYMBOL_IF || encontrado == YYSYMBOL_WHILE ||
         encontrado == YYSYMBOL_RETURN || encontrado == YYSYMBOL_INT ||
         encontrado == YYSYMBOL_VOID)) {
        /* ';' esquecido: o erro so aparece no token seguinte, entao
         * apontamos para o fim do token anterior. */
        diag_erro(FASE_SINTATICA, previous_token.line,
                  previous_token.column + (int)previous_token.length, 1,
                  "falta ';' depois de '%.*s'", (int)previous_token.length,
                  previous_token.lexeme);
    } else if ((encontrado == YYSYMBOL_INT || encontrado == YYSYMBOL_VOID) &&
               !espera_declaracao && anterior_fecha_comando) {
        diag_erro(FASE_SINTATICA, loc->first_line, loc->first_column,
                  loc->last_column - loc->first_column + 1,
                  "declaração fora do lugar: no C-Minus as variáveis "
                  "locais devem ser declaradas no início do bloco, antes "
                  "dos comandos");
    } else if (total > 0 && total <= 6) {
        diag_erro(FASE_SINTATICA, loc->first_line, loc->first_column,
                  loc->last_column - loc->first_column + 1,
                  "esperava %s, mas encontrou %s", lista, texto_encontrado);
    } else if (espera_fecha_parenteses || espera_fecha_colchete) {
        diag_erro(FASE_SINTATICA, loc->first_line, loc->first_column,
                  loc->last_column - loc->first_column + 1,
                  "esperava '%c' para fechar a expressão, mas encontrou %s",
                  espera_fecha_parenteses ? ')' : ']', texto_encontrado);
    } else {
        diag_erro(FASE_SINTATICA, loc->first_line, loc->first_column,
                  loc->last_column - loc->first_column + 1,
                  "%s não era esperado aqui", texto_encontrado);
    }
    free(esperados);
    return 0;
}

static void yyerror(const char *message) {
    diag_erro(FASE_SINTATICA, yylloc.first_line, yylloc.first_column, 1,
              "%s", message);
}

AstNode *analisar_sintaxe(void) {
    parse_tree = NULL;
    has_previous = 0;
    memset(&current_token, 0, sizeof(current_token));
    lexer_rewind();
    if (yyparse() != 0) {
        ast_free(parse_tree);
        return NULL;
    }
    return parse_tree;
}
