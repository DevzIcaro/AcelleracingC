#include "sessao_ao_vivo.h"

namespace acceleracing {

EventoDaSessao SessaoAoVivo::adicionar(const PontoGps& ponto) {
    pontos_.push_back(ponto);

    if (cronometro_) {
        return cronometro_->adicionar(ponto) ? EventoDaSessao::VoltaCompleta
                                             : EventoDaSessao::Nenhum;
    }

    if (!detector_.adicionar(ponto)) return EventoDaSessao::Nenhum;
    largada_ = linhaNoInicioDoTracado(detector_.tracado());
    if (!largada_) return EventoDaSessao::Nenhum;

    fracaoDaLargada_ = fracaoDaLinhaNoTracado(detector_.tracado(), *largada_);
    contorno_ = contornoSuavizado(detector_.tracado());
    recalcularVoltas();
    return EventoDaSessao::CircuitoFechado;
}

bool SessaoAoVivo::moverLargada(double fracao) {
    const std::optional<LinhaDeLargada> nova =
        linhaNaFracaoDoTracado(detector_.tracado(), fracao);
    if (!nova) return false;

    largada_ = nova;
    fracaoDaLargada_ = fracao;
    recalcularVoltas();
    return true;
}

void SessaoAoVivo::recalcularVoltas() {
    cronometro_.emplace(*largada_);
    for (const PontoGps& ponto : pontos_) cronometro_->adicionar(ponto);
}

}  // namespace acceleracing
