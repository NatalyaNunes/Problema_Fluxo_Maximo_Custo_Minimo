#pragma once

#include <string>
#include <vector>

struct Aresta {
    int u, v;
    long long capacidade;
    long long custo;
};

struct Grafo {
    int n = 0;          // numero de vértices
    int fonte = 0;
    int sumidouro = 0;
    std::vector<Aresta> arestas;
};

/*
 * Lê um grafo de um arquivo texto.
 *
 * Formato:
 *     n m s t              <- número de vértices, número de arestas, fonte, sumidouro
 *     u v capacidade custo <- uma linha por aresta (m linhas)
 *
 * - Vértices numerados de 0 a n-1.
 * - Linhas em branco e comentários (a partir de '#') são ignorados.
 *
 * Lança std::runtime_error com arquivo e número da linha em caso de erro.
 */
Grafo lerGrafo(const std::string &caminho);
