// Um ponto lido do GPS (tarefa 1.1).
//
// Serve pra qualquer aparelho (T32): a placa e o celular preenchem a mesma
// estrutura. O que o aparelho não informar fica vazio (T34), por isso alguns
// campos são std::optional: "vazio" é diferente de "zero".

#pragma once

#include <cstdint>
#include <optional>

namespace acceleracing {

struct PontoGps {
    // Milissegundos desde 01/01/1970 00:00 em UTC (T28).
    std::int64_t horaUtcMs = 0;

    // Em graus. É double porque float erraria a posição em até quase um metro.
    double latitude = 0.0;
    double longitude = 0.0;

    // O GPS do celular às vezes não informa a velocidade.
    std::optional<float> velocidadeMetrosPorSegundo;

    // Margem de erro da posição, em metros (T40).
    std::optional<float> precisaoMetros;
};

}  // namespace acceleracing
