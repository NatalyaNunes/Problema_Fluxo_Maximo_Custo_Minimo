#include <exception>
#include <iomanip>
#include <iostream>
#include <string>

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
                  << " | Fonte: " << g.fonte << " | Sumidouro: " << g.sumidouro << "\n\n";

        GrafoResidual grafoResidual(g);

        long long fluxoEdmondsKarp = grafoResidual.edmondsKarp(g.fonte, g.sumidouro);

        ResultadoFluxo resultado = grafoResidual.fluxoCustoMinimo(g.fonte, g.sumidouro);

        std::cout << "Fluxo máximo: " << resultado.fluxo << "\n";
        std::cout << "Custo mínimo: " << resultado.custo << "\n";
        std::cout << "Fluxo máximo pelo Edmonds-Karp: " << fluxoEdmondsKarp
                  << (fluxoEdmondsKarp == resultado.fluxo ? " (confere)" : " (DIFERENTE!)")
                  << "\n\n";

        std::cout << "Fluxo em cada aresta (fluxo/capacidade, custo por unidade):\n";
        for (const ArestaFluxo &a : grafoResidual.arestasOriginais()) {
            std::string uso = std::to_string(a.fluxo) + "/" + std::to_string(a.capacidade);
            std::cout << "  " << std::setw(3) << a.origem << " -> " << std::left << std::setw(4)
                      << a.destino << std::setw(8) << uso << std::right << "custo " << a.custo
                      << "\n";
        }

        if (fluxoEdmondsKarp != resultado.fluxo) {
            std::cerr << "Erro: o fluxo de custo mínimo não é máximo\n";
            return 1;
        }
    } catch (const std::exception &e) {
        std::cerr << "Erro: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
