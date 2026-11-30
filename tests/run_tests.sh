#!/usr/bin/env bash
# Compila o projeto e roda o programa nos grafos de tests/data/.
#   - tests/data/valid/*.txt e tests/data/edge_cases/*.txt devem ser ACEITOS (saída 0)
#   - tests/data/invalid/*.txt devem ser REJEITADOS (saída diferente de 0)
#
# Uso: tests/run_tests.sh        (mostra só o resumo de cada arquivo)
#      tests/run_tests.sh -v     (mostra também a saída do programa)

# Obtém o diretório onde o script está localizado (tests/) e muda o diretório
# de trabalho para o diretório pai (raiz do projeto). Assim, o script sempre
# roda a partir da raiz do projeto, independentemente de onde ele é chamado.
cd "$(dirname "$0")/.." || exit 1

VERBOSO=0
[ "$1" = "-v" ] && VERBOSO=1

VERDE='\033[32m'; VERMELHO='\033[31m'; NORMAL='\033[0m'

echo "Compilando..."
g++ -std=c++17 -Wall -Iinclude src/*.cpp -o fluxo || { echo "Falha na compilação"; exit 1; }

passou=0
falhou=0

# testar <arquivo> <aceitar|rejeitar>
testar() {
    local arq=$1 esperado=$2 saida codigo
    saida=$(./fluxo "$arq" 2>&1)
    codigo=$?

    if { [ "$esperado" = aceitar ] && [ $codigo -eq 0 ]; } ||
       { [ "$esperado" = rejeitar ] && [ $codigo -ne 0 ]; }; then
        printf "${VERDE}PASSOU${NORMAL}  %s\n" "$arq"
        passou=$((passou + 1))
    else
        printf "${VERMELHO}FALHOU${NORMAL}  %s (esperado: %s, código de saída: %d)\n" \
               "$arq" "$esperado" "$codigo"
        falhou=$((falhou + 1))
        VERBOSO_LOCAL=1
    fi

    if [ $VERBOSO -eq 1 ] || [ -n "$VERBOSO_LOCAL" ]; then
        echo "$saida" | sed 's/^/        /'
    fi
    unset VERBOSO_LOCAL
}

echo
echo "== Grafos válidos (devem ser aceitos)"
for f in tests/data/valid/*.txt; do testar "$f" aceitar; done

echo
echo "== Casos limite (devem ser aceitos)"
for f in tests/data/edge_cases/*.txt; do testar "$f" aceitar; done

echo
echo "== Inválidos (devem ser rejeitados)"
for f in tests/data/invalid/*.txt; do testar "$f" rejeitar; done

echo
echo "Resultado: $passou passaram, $falhou falharam"
[ $falhou -eq 0 ]
