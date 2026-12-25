// O traçado do circuito como um caminho fechado, em metros: depois do último
// ponto vem o primeiro de novo. Usado pela largada e pelo contorno.

#pragma once

#include <vector>

#include "plano_local.h"
#include "ponto_gps.h"

namespace acceleracing {

std::vector<PosicaoMetros> tracadoEmMetros(const PlanoLocal& plano,
                                           const std::vector<PontoGps>& tracado);

class CaminhoFechado {
public:
    // Os dois não podem estar vazios.
    explicit CaminhoFechado(std::vector<PosicaoMetros> cantos);
    CaminhoFechado(const PlanoLocal& plano, const std::vector<PontoGps>& tracado);

    // Tamanho de uma volta inteira.
    double total() const { return total_; }

    // Onde se chega andando esta distância a partir do começo. Passou de uma
    // volta, continua na seguinte; negativo anda pra trás.
    PosicaoMetros em(double metros) const;

    // O contrário: quanto se anda até o lugar do caminho mais perto da posição.
    double metrosAte(PosicaoMetros posicao) const;

private:
    std::vector<PosicaoMetros> cantos_;
    double total_ = 0.0;
};

}  // namespace acceleracing
