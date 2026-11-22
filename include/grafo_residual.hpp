#pragma once

#include <string>
#include <vector>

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

class GrafoResidual {

    private:
        std::vector<ArestaFluxo> arestas;
        std::vector<std::vector<std::size_t>> adjacencias;

    public:
        explicit GrafoResidual(const Grafo& grafo);

        explicit GrafoResidual(std::size_t quantidadeVertices): adjacencias(quantidadeVertices) {}

        long long fordFulkerson(int fonte, int sumidouro);

    private:
        void adicionarAresta(int origem, int destino, long long capacidade, long long custo);

        bool existeCaminhoAumentante(int fonte, int sumidouro, std::vector<int>& verticeAnterior, std::vector<std::size_t>& arestaAnterior) const;

        bool dfs(int origem, int sumidouro, std::vector<bool>& visitado, std::vector<int>& verticeAnterior, std::vector<std::size_t>& arestaAnterior) const;
};