# Compilador C-Minus → MIPS

Compilador simplificado da linguagem C-Minus (as 29 regras da BNF) com as
quatro fases pedidas no trabalho, gerando assembly MIPS para o MARS ou o SPIM.

Grupo 8: Gabriel Cantuaria, Lorhan Silva e Lucas Santhiago. Compiladores,
UFF, 2026.2, Profa. Flavia Bernardini.

## Como usar

O executável já compilado está em `bin/`:

| Sistema | Executável |
|---|---|
| Linux x86-64 | `bin/cminus` |
| Windows x86-64 | `bin/cminus.exe` |
| macOS | rode `make` (precisa só do compilador C) |

```bash
./bin/cminus exemplos/fatorial.cm            # gera exemplos/fatorial.asm
./bin/cminus exemplos/fatorial.cm -o saida.txt
./bin/cminus exemplos/ordena.cm --tabela     # mostra a tabela de símbolos
./bin/cminus exemplos/mdc.cm --tokens --arvore
```

Opções: `-o ARQUIVO`, `--tokens`, `--arvore`, `--tabela` e `--ajuda`.

Saída de uma compilação bem-sucedida:

```
Compilando exemplos/fatorial.cm
  [1/4] análise léxica ........ ok (51 tokens)
  [2/4] análise sintática ..... ok
  [3/4] análise semântica ..... ok (6 símbolos, 0 avisos)
  [4/4] geração de código ..... ok (77 instruções)

Código MIPS gravado em exemplos/fatorial.asm
```

### Executar o código gerado

- **MARS**: abra o `.asm` (ou `.txt`), clique em *Assemble* (F3) e depois em
  *Go* (F5). Os valores de `input()` são digitados no painel *Run I/O*.
- **SPIM**: `spim -file exemplos/fatorial.asm`

## Compilar o compilador

```bash
make          # gera bin/cminus (precisa de gcc ou clang)
make test     # roda os 17 testes (precisa do spim: sudo apt install spim)
make exemplos # gera o .asm de cada programa em exemplos/
```

`src/parser.tab.c` e `src/parser.tab.h` já estão no repositório. O GNU Bison
só é necessário se `src/parser.y` for alterado.

## Estrutura

```
compilador/
├── bin/            executáveis (Linux e Windows)
├── src/
│   ├── main.c          driver: executa as 4 fases em ordem
│   ├── scanner.c/.h    1. análise léxica
│   ├── parser.y        2. análise sintática (Bison) + mensagens de erro
│   ├── ast.c/.h        árvore sintática
│   ├── tabela.c/.h     tabela de símbolos (pilha de escopos com hash)
│   ├── semantico.c/.h  3. análise semântica
│   ├── codegen.c/.h    4. geração de código MIPS
│   ├── diagnostico.c/.h  tratamento de erros (formato único)
│   └── arvore_util.h   funções auxiliares para percorrer a árvore
├── exemplos/       programas C-Minus e o MIPS gerado para cada um
└── testes/
    ├── validos/    programa, entrada e saída esperada no SPIM
    ├── invalidos/  programa e mensagens de erro esperadas
    └── rodar_testes.sh
```

## O que cada fase faz

**1. Análise léxica.** Percorre o arquivo inteiro antes do parser e lista
*todos* os erros léxicos (caractere inválido, número mal formado como `12abc`
e comentário não fechado). As palavras reservadas são separadas dos
identificadores.

**2. Análise sintática.** Parser LALR(1) gerado pelo Bison com as 29 regras
da BNF, sem conflitos (`%expect 0`; o *dangling else* é resolvido por
precedência). Cada redução cria um nó da árvore sintática. Os erros dizem o
que era esperado e tratam casos comuns com mensagens próprias:

```
programa.cm:4:13: erro sintático: falta ';' depois de '1'
    4 |     return 1
      |             ^
```

**3. Análise semântica.** Usa uma tabela de símbolos com escopos aninhados
(global → função → blocos), onde cada escopo é uma tabela hash. Verifica:

- declaração: uso sem declarar, redeclaração no mesmo escopo, variável ou
  parâmetro `void`, vetor de tamanho zero, `main` ausente ou com parâmetros;
- tipos: vetor usado sem índice em conta, condição, atribuição ou retorno;
  indexação de algo que não é vetor; índice constante fora dos limites;
  atribuição a um vetor inteiro; função `void` usada como valor; função usada
  como variável e vice-versa; constante maior que 32 bits;
- chamadas: número de argumentos e vetor × inteiro em cada argumento;
- `return`: com valor em função `void` e sem valor em função `int`;
- avisos (não impedem a compilação): variável nunca usada, função `int` sem
  `return` e `main` fora da última posição.

Todos os erros semânticos são listados de uma vez, sem parar no primeiro, e
erros em cascata são evitados com um tipo interno de erro.

`input()` (lê um inteiro) e `output(x)` (imprime e pula linha) são funções
pré-declaradas, como na especificação do C-Minus.

**4. Geração de código.** Máquina de pilha com acumulador: toda expressão
deixa o resultado em `$t0`. Globais vão para o `.data` com prefixo `g_`;
cada chamada cria um registro de ativação com `$fp`, `$ra`, parâmetros
(deslocamentos positivos) e locais (negativos). Vetores passados como
parâmetro vão por endereço. O assembly traz como comentário a linha do
C-Minus de cada trecho.

O código gerado também verifica, durante a execução, **índice de vetor fora
dos limites** e **divisão por zero**, mostrando uma mensagem e encerrando o
programa.

## Testes

`make test` compila e executa no SPIM 9 programas válidos (fatorial,
MDC, ordenação, crivo de primos, expressões, escopos, recursão com vetores e
os dois erros de execução), comparando a saída com o esperado. Também confere
que 8 programas inválidos (léxicos, sintáticos e semânticos) são recusados
com as mensagens esperadas.
