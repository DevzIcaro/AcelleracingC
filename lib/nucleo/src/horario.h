// Conversão de hora UTC pra hora local (tarefa 1.2, T28).
//
// Por dentro o sistema só guarda UTC. A hora local serve pra mostrar na tela
// e pra dar nome ao arquivo.

#pragma once

#include <cstdint>

namespace acceleracing {

// Diferença entre a hora local e o UTC, em minutos.
// Em minutos porque existem fusos quebrados (ex.: Índia, +5h30).
struct Fuso {
    int minutosDeDiferenca;
};

// Fuso padrão do sistema (T28): 3 horas atrás do UTC.
constexpr Fuso FUSO_BRASILIA{-3 * 60};

struct DataHora {
    int ano;
    int mes;  // 1 a 12
    int dia;  // 1 a 31
    int hora;
    int minuto;
    int segundo;
    int milissegundo;
};

// Recebe milissegundos desde 01/01/1970 em UTC e devolve a data e hora local.
DataHora converterUtcParaLocal(std::int64_t horaUtcMs, Fuso fuso = FUSO_BRASILIA);

}  // namespace acceleracing
