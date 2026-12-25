// Nome automático de circuito novo (tarefa 1.5, T14).

#pragma once

#include <string>
#include <vector>

namespace acceleracing {

// Recebe os nomes de todos os circuitos já cadastrados, inclusive os que o
// piloto renomeou, e devolve "Circuito N". Com 5 cadastrados, vem o "Circuito 6".
// Se esse nome já estiver em uso, pula pro próximo número livre.
std::string nomeDeCircuitoNovo(const std::vector<std::string>& nomesCadastrados);

}  // namespace acceleracing
