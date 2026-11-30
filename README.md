# Fluxo Máximo com Custo Mínimo

Leitura de grafos (capacidade e custo por aresta) para o problema de fluxo máximo com custo mínimo, em C++.

## Estrutura

```
.
├── include/            # Headers (.hpp)
│   └── leitor_grafo.hpp  # Structs do grafo + lerGrafo()
├── src/                # Implementações (.cpp)
│   ├── leitor_grafo.cpp
│   └── main.cpp
└── tests/
    ├── data/               # grafos usados nos testes
    │   ├── valid/          # grafos de entrada válidos
    │   │   ├── grafo1_pequeno.txt
    │   │   ├── grafo2_medio.txt
    │   │   └── grafo3_desvio.txt
    │   ├── edge_cases/     # formatos incomuns que o leitor deve ACEITAR
    │   └── invalid/        # arquivos que o leitor deve REJEITAR (um erro por arquivo)
    └── run_tests.sh        # roda todos os testes
```

## Testes

```bash
tests/run_tests.sh      # compila e roda todos os grafos de tests/data/
tests/run_tests.sh -v   # mostra também a saída do programa para cada arquivo
```

O script confere se os grafos válidos e os casos limite foram **aceitos** e
se os inválidos foram **rejeitados**, e mostra `PASSOU`/`FALHOU` para cada um.
Quando o arquivo tem a linha `# Resposta esperada: fluxo máximo = X, custo mínimo = Y`,
o script também confere se o programa calculou exatamente esse fluxo e esse custo.

## Grafos de teste

Arquivos em `tests/data/valid/`:

| Arquivo | Vértices | Arestas | Fluxo máximo | Custo mínimo | O que testa |
|---|---|---|---|---|---|
| `grafo1_pequeno.txt` | 4 | 5 | 6 | 24 | caso básico, dá para conferir à mão |
| `grafo2_medio.txt` | 6 | 10 | 14 | 137 | vários caminhos com custos diferentes |
| `grafo3_desvio.txt` | 8 | 10 | 5 | 35 | precisa usar aresta reversa; tem vértice isolado |

## Compilar e executar

```bash
g++ -std=c++17 -Wall -Iinclude src/*.cpp -o fluxo
./fluxo tests/data/valid/grafo1_pequeno.txt
```

## Formato do arquivo de entrada

```
# comentários e linhas em branco são ignorados
n m s t               # nº de vértices, nº de arestas, fonte, sumidouro
u v capacidade custo  # uma linha por aresta (vértices de 0 a n-1)
```
