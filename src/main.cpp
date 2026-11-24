#include <exception>
#include <iostream>

#include "leitor_grafo.hpp"
#include "grafo_residual.hpp"

int main(int argc, char *argv[]) {
    if (argc != 2) {
        std::cerr << "Uso: " << argv[0] << " <arquivo_do_grafo>\n";
        return 1;
    }

    try {
        Grafo g = lerGrafo(argv[1]);

        std::cout << "Vértices: " << g.n << " | Arestas: " << g.arestas.size()
                  << " | Fonte: " << g.fonte << " | Sumidouro: " << g.sumidouro << "\n";
        for (const auto &a : g.arestas)
            std::cout << "  " << a.u << " -> " << a.v
                      << "  capacidade=" << a.capacidade
                      << "  custo=" << a.custo << "\n";

        GrafoResidual grafoResidual(g);

        long long fluxoMaximo = grafoResidual.edmondsKarp(g.fonte, g.sumidouro);

        auto menorCaminho = grafoResidual.menorCaminho(g.fonte, g.sumidouro);

        std::cout<< "Fluxo maximo: " << fluxoMaximo << '\n';
        
        if (menorCaminho.has_value()){
            std::cout<< "Menor custo: " << menorCaminho->custo << '\n';
        }

    } catch (const std::exception &e) {
        std::cerr << "Erro: " << e.what() << "\n";
        return 1;
    }

    return 0;
}