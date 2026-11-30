#include "grafo_residual.hpp"
#include "leitor_grafo.hpp"
#include <fstream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <vector>
#include <queue>
#include <algorithm>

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
 
bool GrafoResidual::bfs(int origem, int sumidouro, std::vector<bool>& visitado, std::vector<int>& verticeAnterior, std::vector<std::size_t>& arestaAnterior) const {

    std::queue<int> fila;
    
    fila.push(origem);
    visitado[origem] = true;

    while(!fila.empty()) {
        int atual = fila.front();
        fila.pop();

        for (std::size_t indiceAresta :adjacencias[atual]) {
            const ArestaFluxo& aresta = arestas[indiceAresta];
            int destino = aresta.destino;

            if (!visitado[destino] && aresta.capacidadeResidual() > 0) {
                visitado[destino] = true;
                verticeAnterior[destino] = atual;
                arestaAnterior[destino] = indiceAresta;

                if (destino == sumidouro) {
                    return true;
                }

                fila.push(destino);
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

    return bfs(fonte,sumidouro,visitado,verticeAnterior,arestaAnterior);
}

long long GrafoResidual::edmondsKarp(int fonte, int sumidouro) {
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

std::optional<ResultadoCaminho> GrafoResidual::menorCaminho(int fonte, int sumidouro) const {

    const long long INF = std::numeric_limits<long long>::max();

    if (fonte < 0 || fonte >= static_cast<int>(adjacencias.size()) ||
        sumidouro < 0 || sumidouro >= static_cast<int>(adjacencias.size())) {
        throw std::out_of_range("Vertice invalido");
    }

    int n = static_cast<int>(adjacencias.size());

    std::vector<long long> distancia(n, INF);

    std::vector<std::size_t> arestaAnterior(n,std::numeric_limits<std::size_t>::max());

    distancia[fonte] = 0;

    // Algoritmo de Bellman-Ford
    for (int i = 0; i < n - 1; i++) {

        bool houveAlteracao = false;

        for (int u = 0; u < n; u++) {

            if (distancia[u] == INF) {
                continue;
            }

            for (std::size_t indice : adjacencias[u]) {

                const ArestaFluxo& aresta = arestas[indice];

                if (aresta.capacidadeResidual() <= 0) {
                    continue;
                }

                int v = aresta.destino;

                long long novoCusto = distancia[u] + aresta.custo;

                if (novoCusto < distancia[v]) {

                    distancia[v] = novoCusto;
                    arestaAnterior[v] = indice;

                    houveAlteracao = true;
                }
            }
        }

        if (!houveAlteracao) {
            break;
        }
    }

    // Verifica se existe ciclo negativo alcancavel
    for (int u = 0; u < n; u++) {

        if (distancia[u] == INF) {
            continue;
        }

        for (std::size_t indice : adjacencias[u]) {

            const ArestaFluxo& aresta = arestas[indice];

            if (aresta.capacidadeResidual() <= 0) {
                continue;
            }

            int v = aresta.destino;

            if (distancia[u] + aresta.custo < distancia[v]) {
                throw std::runtime_error(
                    "Ciclo de custo negativo detectado"
                );
            }
        }
    }

    if (distancia[sumidouro] == INF) {
        return std::nullopt;
    }

    return ResultadoCaminho{
        distancia[sumidouro],
        arestaAnterior
    };
}


ResultadoFluxo GrafoResidual::fluxoCustoMinimo(int fonte, int sumidouro) {
    for (ArestaFluxo& aresta : arestas) {
        aresta.fluxo = 0;
    }

    ResultadoFluxo resultado{0, 0};

    while (std::optional<ResultadoCaminho> caminho = menorCaminho(fonte, sumidouro)) {
        const std::vector<std::size_t>& arestaAnterior = caminho->arestaAnterior;

        long long gargalo = std::numeric_limits<long long>::max();
        for (int v = sumidouro; v != fonte; v = arestas[arestaAnterior[v]].origem) {
            gargalo = std::min(gargalo, arestas[arestaAnterior[v]].capacidadeResidual());
        }

        for (int v = sumidouro; v != fonte; v = arestas[arestaAnterior[v]].origem) {
            std::size_t indiceDireta = arestaAnterior[v];
            arestas[indiceDireta].fluxo += gargalo;
            arestas[indiceDireta ^ 1U].fluxo -= gargalo;
        }

        resultado.fluxo += gargalo;
        resultado.custo += gargalo * caminho->custo;
    }

    return resultado;
}

std::vector<ArestaFluxo> GrafoResidual::arestasOriginais() const {
    std::vector<ArestaFluxo> originais;
    originais.reserve(arestas.size() / 2);

    for (std::size_t i = 0; i < arestas.size(); i += 2) {
        originais.push_back(arestas[i]);
    }

    return originais;
}
