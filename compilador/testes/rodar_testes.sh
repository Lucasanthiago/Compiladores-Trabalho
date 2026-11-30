#!/bin/sh
# Roda a bateria de testes do compilador.
#   validos/:   compila, executa no SPIM com o .entrada e compara a saida
#               do programa com o .esperado
#   invalidos/: o compilador deve recusar o programa; compara as
#               mensagens de erro com o .esperado
# Uso (dentro de compilador/): ./testes/rodar_testes.sh
# Para regravar as saidas esperadas: ATUALIZAR=1 ./testes/rodar_testes.sh

cd "$(dirname "$0")/.." || exit 1
CMINUS=./bin/cminus
export NO_COLOR=1
ok=0
falhas=0
tmp=$(mktemp -d)

if ! command -v spim > /dev/null 2>&1; then
    echo "spim nao encontrado: instale com 'brew install spim' (macOS) ou 'sudo apt install spim' (Linux)"
    exit 1
fi

verificar() { # nome arquivo_obtido arquivo_esperado
    if [ -n "$ATUALIZAR" ]; then
        cp "$2" "$3"
    fi
    if diff -u "$3" "$2" > "$tmp/diff"; then
        ok=$((ok + 1))
        echo "  ok     $1"
    else
        falhas=$((falhas + 1))
        echo "  FALHOU $1"
        cat "$tmp/diff"
    fi
}

echo "Programas validos (compilar e executar no SPIM):"
for fonte in testes/validos/*.cm; do
    nome=$(basename "$fonte" .cm)
    if ! $CMINUS "$fonte" -o "$tmp/$nome.asm" > "$tmp/compilacao" 2>&1; then
        falhas=$((falhas + 1))
        echo "  FALHOU $nome (nao compilou)"
        cat "$tmp/compilacao"
        continue
    fi
    spim -file "$tmp/$nome.asm" < "testes/validos/$nome.entrada" 2>&1 |
        awk 'mostrar; /^Loaded:/ { mostrar = 1 }' > "$tmp/$nome.saida"
    verificar "$nome" "$tmp/$nome.saida" "testes/validos/$nome.esperado"
done

echo "Programas invalidos (o compilador deve recusar):"
for fonte in testes/invalidos/*.cm; do
    nome=$(basename "$fonte" .cm)
    if $CMINUS "$fonte" -o "$tmp/$nome.asm" > "$tmp/$nome.saida" 2>&1; then
        falhas=$((falhas + 1))
        echo "  FALHOU $nome (foi aceito)"
        continue
    fi
    verificar "$nome" "$tmp/$nome.saida" "testes/invalidos/$nome.esperado"
done

rm -rf "$tmp"
echo
echo "$ok testes ok, $falhas falhas"
[ "$falhas" -eq 0 ]
