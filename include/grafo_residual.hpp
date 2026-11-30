#pragma once

#include <string>
#include <vector>

#include <optional>
#include <utility>

struct Grafo;

struct ArestaFluxo {
    int origem;
    int destino;
    long long capacidade;
    long long fluxo;
    long long custo;

    long long capacidadeResidual() const {
        return capacidade - fluxo;
    }
};

struct ResultadoCaminho {
    long long custo;
    std::vector<std::size_t> arestaAnterior;
};

struct ResultadoFluxo {
    long long fluxo;
    long long custo;
};

class GrafoResidual {

    private:
        std::vector<ArestaFluxo> arestas;
        std::vector<std::vector<std::size_t>> adjacencias;

    public:
        explicit GrafoResidual(const Grafo& grafo);

        explicit GrafoResidual(std::size_t quantidadeVertices): adjacencias(quantidadeVertices) {}

        long long edmondsKarp(int fonte, int sumidouro);

        std::optional<ResultadoCaminho> menorCaminho(int fonte, int sumidouro) const;

        ResultadoFluxo fluxoCustoMinimo(int fonte, int sumidouro);

        std::vector<ArestaFluxo> arestasOriginais() const;

    private:
        void adicionarAresta(int origem, int destino, long long capacidade, long long custo);

        bool existeCaminhoAumentante(int fonte, int sumidouro, std::vector<int>& verticeAnterior, std::vector<std::size_t>& arestaAnterior) const;

        bool bfs(int origem, int sumidouro, std::vector<bool>& visitado, std::vector<int>& verticeAnterior, std::vector<std::size_t>& arestaAnterior) const;
};