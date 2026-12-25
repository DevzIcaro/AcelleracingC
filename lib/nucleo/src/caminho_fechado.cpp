#include "caminho_fechado.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <utility>

namespace acceleracing {
namespace {

PosicaoMetros entre(PosicaoMetros inicio, PosicaoMetros fim, double fracao) {
    const PosicaoMetros trecho = fim - inicio;
    return {inicio.leste + trecho.leste * fracao, inicio.norte + trecho.norte * fracao};
}

}  // namespace

std::vector<PosicaoMetros> tracadoEmMetros(const PlanoLocal& plano,
                                           const std::vector<PontoGps>& tracado) {
    std::vector<PosicaoMetros> posicoes;
    posicoes.reserve(tracado.size());
    for (const PontoGps& ponto : tracado) {
        posicoes.push_back(plano.paraMetros(ponto.latitude, ponto.longitude));
    }
    return posicoes;
}

CaminhoFechado::CaminhoFechado(std::vector<PosicaoMetros> cantos) : cantos_(std::move(cantos)) {
    const PosicaoMetros primeiro = cantos_.front();
    cantos_.push_back(primeiro);
    for (std::size_t i = 1; i < cantos_.size(); ++i) {
        total_ += comprimento(cantos_[i] - cantos_[i - 1]);
    }
}

CaminhoFechado::CaminhoFechado(const PlanoLocal& plano, const std::vector<PontoGps>& tracado)
    : CaminhoFechado(tracadoEmMetros(plano, tracado)) {}

PosicaoMetros CaminhoFechado::em(double metros) const {
    metros = std::fmod(metros, total_);
    if (metros < 0.0) metros += total_;
    for (std::size_t i = 1; i < cantos_.size(); ++i) {
        const double tamanho = comprimento(cantos_[i] - cantos_[i - 1]);
        if (metros <= tamanho && tamanho > 0.0) {
            return entre(cantos_[i - 1], cantos_[i], metros / tamanho);
        }
        metros -= tamanho;
    }
    return cantos_.back();
}

double CaminhoFechado::metrosAte(PosicaoMetros posicao) const {
    double menorDistancia = std::numeric_limits<double>::infinity();
    double melhor = 0.0;
    double percorrido = 0.0;
    for (std::size_t i = 1; i < cantos_.size(); ++i) {
        const PosicaoMetros trecho = cantos_[i] - cantos_[i - 1];
        const double tamanho = comprimento(trecho);
        if (tamanho <= 0.0) continue;

        const double projecao =
            produtoEscalar(posicao - cantos_[i - 1], trecho) / (tamanho * tamanho);
        const double fracao = std::clamp(projecao, 0.0, 1.0);
        const double distancia =
            comprimento(posicao - entre(cantos_[i - 1], cantos_[i], fracao));
        if (distancia < menorDistancia) {
            menorDistancia = distancia;
            melhor = percorrido + tamanho * fracao;
        }
        percorrido += tamanho;
    }
    return melhor;
}

}  // namespace acceleracing
