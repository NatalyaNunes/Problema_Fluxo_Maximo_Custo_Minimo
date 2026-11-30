#!/usr/bin/env bash
# Compila o projeto e roda o programa nos grafos de tests/data/.
#   - tests/data/valid/*.txt e tests/data/edge_cases/*.txt devem ser ACEITOS (saída 0);
#     se o arquivo tiver a linha "# Resposta esperada: ...", o fluxo máximo e o
#     custo mínimo impressos também precisam bater com ela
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

# conferir_resposta <arquivo> <saída do programa>
# Se o arquivo tiver a linha
#     # Resposta esperada: fluxo máximo = X, custo mínimo = Y
# confere se o programa imprimiu esse fluxo e esse custo. Imprime o problema
# encontrado, ou nada se estiver tudo certo (ou se o arquivo não tiver a linha).
conferir_resposta() {
    local arq=$1 saida=$2 linha fluxo_esp custo_esp fluxo custo
    linha=$(grep -m1 '^# *Resposta esperada:' "$arq") || return 0
    fluxo_esp=$(sed -n 's/.*fluxo máximo *= *\(-\?[0-9]\+\).*/\1/p' <<< "$linha")
    custo_esp=$(sed -n 's/.*custo mínimo *= *\(-\?[0-9]\+\).*/\1/p' <<< "$linha")
    fluxo=$(sed -n 's/^Fluxo máximo: *\(-\?[0-9]\+\)$/\1/p' <<< "$saida")
    custo=$(sed -n 's/^Custo mínimo: *\(-\?[0-9]\+\)$/\1/p' <<< "$saida")

    if [ "$fluxo" != "$fluxo_esp" ] || [ "$custo" != "$custo_esp" ]; then
        echo "esperado: fluxo $fluxo_esp e custo $custo_esp; obtido: fluxo ${fluxo:-?} e custo ${custo:-?}"
    fi
}

# testar <arquivo> <aceitar|rejeitar>
# Aceitar = sair com código 0 e, se o arquivo tiver "Resposta esperada", imprimir
# o fluxo e o custo certos. Rejeitar = sair com código diferente de 0.
testar() {
    local arq=$1 esperado=$2 saida codigo
    saida=$(./fluxo "$arq" 2>&1)
    codigo=$?

    local problema=""
    if [ "$esperado" = aceitar ] && [ $codigo -ne 0 ]; then
        problema="esperado: aceitar, código de saída: $codigo"
    elif [ "$esperado" = rejeitar ] && [ $codigo -eq 0 ]; then
        problema="esperado: rejeitar, código de saída: 0"
    elif [ "$esperado" = aceitar ]; then
        problema=$(conferir_resposta "$arq" "$saida")
    fi

    if [ -z "$problema" ]; then
        printf "${VERDE}PASSOU${NORMAL}  %s\n" "$arq"
        passou=$((passou + 1))
    else
        printf "${VERMELHO}FALHOU${NORMAL}  %s (%s)\n" "$arq" "$problema"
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
