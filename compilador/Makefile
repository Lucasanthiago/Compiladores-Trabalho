# Compilador C-Minus -> MIPS
#
#   make          compila o executavel bin/cminus
#   make test     roda os testes (exige o simulador spim no PATH)
#   make exemplos gera o .asm de cada programa em exemplos/
#   make clean    remove os arquivos gerados
#
# parser.tab.c/parser.tab.h ja estao no repositorio; o Bison so e
# necessario se parser.y for alterado.

CC     ?= gcc
CFLAGS ?= -std=c11 -Wall -Wextra -O2
BISON  ?= bison

SRC = src/main.c src/scanner.c src/parser.tab.c src/ast.c \
      src/diagnostico.c src/tabela.c src/semantico.c src/codegen.c
HDR = src/scanner.h src/parser.h src/parser.tab.h src/ast.h \
      src/arvore_util.h src/diagnostico.h src/tabela.h src/semantico.h \
      src/codegen.h

all: bin/cminus

bin/cminus: $(SRC) $(HDR)
	@mkdir -p bin
	$(CC) $(CFLAGS) -D_POSIX_C_SOURCE=200809L -o $@ $(SRC)

src/parser.tab.c src/parser.tab.h: src/parser.y
	$(BISON) -Wall -Wcounterexamples -d -o src/parser.tab.c src/parser.y

exemplos: bin/cminus
	@for f in exemplos/*.cm; do ./bin/cminus $$f > /dev/null || exit 1; done
	@echo "Arquivos .asm gerados em exemplos/"

test: bin/cminus
	@./testes/rodar_testes.sh

clean:
	rm -f bin/cminus

.PHONY: all exemplos test clean
