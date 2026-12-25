#include "nome_de_circuito.h"

#include <algorithm>
#include <cstddef>

namespace acceleracing {

std::string nomeDeCircuitoNovo(const std::vector<std::string>& nomesCadastrados) {
    const auto emUso = [&](const std::string& nome) {
        return std::find(nomesCadastrados.begin(), nomesCadastrados.end(), nome) !=
               nomesCadastrados.end();
    };

    std::size_t numero = nomesCadastrados.size() + 1;
    while (emUso("Circuito " + std::to_string(numero))) ++numero;
    return "Circuito " + std::to_string(numero);
}

}  // namespace acceleracing
