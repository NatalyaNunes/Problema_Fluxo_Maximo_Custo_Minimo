#include "grafo_residual.hpp"
#include "leitor_grafo.hpp"
#include <fstream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <vector>

// Cria o grafo residual a partir do grafo recebido
GrafoResidual::GrafoResidual(const Grafo& grafo)
    : adjacencias(grafo.n) {
    for (const Aresta& aresta : grafo.arestas) {
        adicionarAresta(
            aresta.u,
            aresta.v,
            aresta.capacidade,
            aresta.custo
        );
    }
}

// Adiciona as arestas de u -> v e v -> u.
void GrafoResidual::adicionarAresta(int origem, int destino, long long capacidade, long long custo) {
    std::size_t indiceDireta = arestas.size();

    arestas.push_back({origem, destino, capacidade, 0, custo});

    arestas.push_back({destino, origem, 0, 0, -custo});

    adjacencias[origem].push_back(indiceDireta);
    adjacencias[destino].push_back(indiceDireta + 1);
}
 
bool GrafoResidual::dfs(int origem, int sumidouro, std::vector<bool>& visitado, std::vector<int>& verticeAnterior, std::vector<std::size_t>& arestaAnterior) const {
    visitado[origem] = true;

    if (origem == sumidouro) {
        return true;
    }

    for (std::size_t indiceAresta : adjacencias[origem]) {
        const ArestaFluxo& aresta = arestas[indiceAresta];
        int destino = aresta.destino;

        if (!visitado[destino] && aresta.capacidadeResidual() > 0) {
            verticeAnterior[destino] = origem;
            arestaAnterior[destino] = indiceAresta;

            if (dfs(destino, sumidouro, visitado, verticeAnterior, arestaAnterior)) {
                return true;
            }
        }
    }

    return false;
}

bool GrafoResidual::existeCaminhoAumentante(int fonte, int sumidouro, std::vector<int>& verticeAnterior, std::vector<std::size_t>& arestaAnterior) const {
   const std::size_t n = adjacencias.size();

    const std::size_t semAresta = std::numeric_limits<std::size_t>::max();

    std::vector<bool> visitado(n, false);

    verticeAnterior.assign(n, -1);
    arestaAnterior.assign(n, semAresta);

    verticeAnterior[fonte] = fonte;

    return dfs(fonte,sumidouro,visitado,verticeAnterior,arestaAnterior);
}

long long GrafoResidual::fordFulkerson(int fonte, int sumidouro) {
    if (fonte == sumidouro) {
        return 0;
    }

    for (ArestaFluxo& aresta : arestas) {
        aresta.fluxo = 0;
    }

    long long fluxoMaximo = 0;

    std::vector<int> verticeAnterior;
    std::vector<std::size_t> arestaAnterior;

    while (existeCaminhoAumentante(fonte, sumidouro, verticeAnterior, arestaAnterior)) {
        long long gargalo = std::numeric_limits<long long>::max();

        for (int v = sumidouro; v != fonte; v = verticeAnterior[v]) {
            std::size_t indiceAresta = arestaAnterior[v];

            gargalo = std::min(gargalo, arestas[indiceAresta].capacidadeResidual());
        
        }

        for (int v = sumidouro; v != fonte; v = verticeAnterior[v]) {
            std::size_t indiceDireta = arestaAnterior[v];

            std::size_t indiceReversa = indiceDireta ^ 1U;

            arestas[indiceDireta].fluxo += gargalo;
            arestas[indiceReversa].fluxo -= gargalo;
        }

        fluxoMaximo += gargalo;
    }

    return fluxoMaximo;
}