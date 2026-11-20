#include "leitor_grafo.hpp"

#include <fstream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace {

bool proximaLinha(std::istream &in, std::string &linha, int &numLinha) {
    while (std::getline(in, linha)) {
        numLinha++;
        size_t pos = linha.find('#');
        if (pos != std::string::npos) linha.erase(pos);
        if (linha.find_first_not_of(" \t\r") != std::string::npos) return true;
    }
    return false;
}

std::runtime_error erro(const std::string &arq, int linha, const std::string &msg) {
    return std::runtime_error(arq + ":" + std::to_string(linha) + ": " + msg);
}

std::vector<long long> lerInteiros(const std::string &linha, int k,
                                   const std::string &arq, int num,
                                   const std::string &formato) {
    std::istringstream ss(linha);
    std::vector<long long> v(k);
    for (auto &x : v)
        if (!(ss >> x)) throw erro(arq, num, "esperado '" + formato + "'");
    std::string sobra;
    if (ss >> sobra) throw erro(arq, num, "esperado '" + formato + "'");
    return v;
}

}

Grafo lerGrafo(const std::string &caminho) {
    std::ifstream in(caminho);
    if (!in) throw std::runtime_error("não foi possível abrir " + caminho);

    std::string linha;
    int num = 0;

    if (!proximaLinha(in, linha, num))
        throw std::runtime_error(caminho + ": arquivo vazio");

    auto cab = lerInteiros(linha, 4, caminho, num, "n m s t");
    long long n = cab[0], m = cab[1], s = cab[2], t = cab[3];

    if (n <= 0) throw erro(caminho, num, "n deve ser positivo");
    if (n > std::numeric_limits<int>::max())
        throw erro(caminho, num, "n muito grande (máximo " +
                   std::to_string(std::numeric_limits<int>::max()) + ")");
    if (m < 0)  throw erro(caminho, num, "m não pode ser negativo");
    if (s < 0 || s >= n) throw erro(caminho, num, "fonte fora de 0..n-1");
    if (t < 0 || t >= n) throw erro(caminho, num, "sumidouro fora de 0..n-1");
    if (s == t) throw erro(caminho, num, "fonte e sumidouro iguais");

    Grafo g;
    g.n = static_cast<int>(n);
    g.fonte = static_cast<int>(s);
    g.sumidouro = static_cast<int>(t);

    long long lidas = 0;
    while (proximaLinha(in, linha, num)) {
        auto a = lerInteiros(linha, 4, caminho, num, "u v capacidade custo");
        long long u = a[0], v = a[1], cap = a[2], custo = a[3];
        if (u < 0 || u >= n || v < 0 || v >= n)
            throw erro(caminho, num, "vértice fora de 0.." + std::to_string(n - 1));
        if (cap < 0) throw erro(caminho, num, "capacidade negativa");
        g.arestas.push_back({static_cast<int>(u), static_cast<int>(v), cap, custo});
        lidas++;
    }

    if (lidas != m)
        throw std::runtime_error(caminho + ": cabeçalho diz " + std::to_string(m) +
                                 " arestas, mas foram lidas " + std::to_string(lidas));
    return g;
}
