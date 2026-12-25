// Contorno suavizado do circuito, usado SÓ no desenho do minimapa (tarefa 1.6, T13).
//
// Os pontos daqui são calculados, não vieram do GPS. Por isso eles têm um tipo
// próprio (PosicaoGeografica), diferente do PontoGps que vai pro CSV: misturar
// os dois nem compila.

#pragma once

#include <vector>

#include "ponto_gps.h"

namespace acceleracing {

struct PosicaoGeografica {
    double latitude = 0.0;
    double longitude = 0.0;
};

// Recebe os pontos reais da primeira volta e não mexe neles.
// O contorno é fechado: depois do último ponto vem o primeiro.
// Devolve vazio se não houver traçado.
std::vector<PosicaoGeografica> contornoSuavizado(const std::vector<PontoGps>& tracado);

}  // namespace acceleracing
