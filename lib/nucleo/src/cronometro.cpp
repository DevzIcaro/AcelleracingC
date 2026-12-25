#include "cronometro.h"

#include <algorithm>
#include <cmath>

#include "caminho_fechado.h"

namespace acceleracing {
namespace {

constexpr double RADIANOS_POR_GRAU = 3.14159265358979323846 / 180.0;
constexpr double DISTANCIA_DA_LINHA_ATE_O_PONTO_A = 10.0;

double rumoEmGraus(PosicaoMetros andado) {
    const double rumo = std::atan2(andado.leste, andado.norte) / RADIANOS_POR_GRAU;
    return rumo < 0.0 ? rumo + 360.0 : rumo;
}

}  // namespace

std::optional<LinhaDeLargada> linhaNoInicioDoTracado(const std::vector<PontoGps>& tracado) {
    if (tracado.empty()) return std::nullopt;

    const PontoGps& pontoA = tracado.front();
    const PlanoLocal plano(pontoA.latitude, pontoA.longitude);
    const PontoGps* meioDaLinha = nullptr;
    for (const PontoGps& ponto : tracado) {
        const PosicaoMetros andado = plano.paraMetros(ponto.latitude, ponto.longitude);
        if (!meioDaLinha) {
            if (comprimento(andado) >= DISTANCIA_DA_LINHA_ATE_O_PONTO_A) meioDaLinha = &ponto;
            continue;
        }
        if (comprimento(andado) < 2.0 * DISTANCIA_DA_LINHA_ATE_O_PONTO_A) continue;

        // O rumo vai do ponto A até um pouco depois da linha. Com a linha no
        // meio desse trecho, ele sai certo mesmo se a pista fizer curva ali.
        return LinhaDeLargada{meioDaLinha->latitude, meioDaLinha->longitude,
                              rumoEmGraus(andado)};
    }
    return std::nullopt;
}

std::optional<LinhaDeLargada> linhaNaFracaoDoTracado(const std::vector<PontoGps>& tracado,
                                                     double fracao) {
    if (tracado.size() < 2) return std::nullopt;

    const PlanoLocal plano(tracado.front().latitude, tracado.front().longitude);
    const CaminhoFechado caminho(plano, tracado);
    // Precisa caber o trecho de antes e o de depois da linha.
    if (caminho.total() < 4.0 * DISTANCIA_DA_LINHA_ATE_O_PONTO_A) return std::nullopt;

    const double metros = fracao * caminho.total();
    const PosicaoMetros antes = caminho.em(metros - DISTANCIA_DA_LINHA_ATE_O_PONTO_A);
    const PosicaoMetros depois = caminho.em(metros + DISTANCIA_DA_LINHA_ATE_O_PONTO_A);
    const PosicaoMetros meio = caminho.em(metros);
    return LinhaDeLargada{plano.latitudeDe(meio), plano.longitudeDe(meio),
                          rumoEmGraus(depois - antes)};
}

double fracaoDaLinhaNoTracado(const std::vector<PontoGps>& tracado, const LinhaDeLargada& linha) {
    const PlanoLocal plano(tracado.front().latitude, tracado.front().longitude);
    const CaminhoFechado caminho(plano, tracado);
    return caminho.metrosAte(plano.paraMetros(linha.latitude, linha.longitude)) / caminho.total();
}

Cronometro::Cronometro(const LinhaDeLargada& linha, const AjustesDoCronometro& ajustes)
    : ajustes_(ajustes),
      plano_(linha.latitude, linha.longitude),
      sentidoDaLinha_{std::sin(linha.rumoGraus * RADIANOS_POR_GRAU),
                      std::cos(linha.rumoGraus * RADIANOS_POR_GRAU)},
      cossenoMinimo_(
          std::cos(ajustes.diferencaMaximaDeSentidoGraus * RADIANOS_POR_GRAU)) {}

std::optional<std::int64_t> Cronometro::adicionar(const PontoGps& ponto) {
    if (!pontoAproveitavel(ponto)) return std::nullopt;

    const Passagem atual{plano_.paraMetros(ponto.latitude, ponto.longitude),
                         ponto.horaUtcMs};
    if (comprimento(atual.posicao) >= ajustes_.afastamentoMinimoMetros) podeCruzar_ = true;

    std::optional<std::int64_t> cruzamento;
    if (anterior_ && podeCruzar_ && andandoNoSentidoDaLinha(atual.posicao)) {
        cruzamento = horaDoCruzamento(*anterior_, atual);
    }
    anterior_ = atual;
    atualizarReferenciaDeSentido(atual.posicao);
    if (!cruzamento) return std::nullopt;

    podeCruzar_ = false;
    ++voltaAtual_;
    const std::optional<std::int64_t> inicio = inicioDaVoltaMs_;
    inicioDaVoltaMs_ = cruzamento;
    if (!inicio) return std::nullopt;  // foi a largada, ainda não há volta completa

    temposMs_.push_back(*cruzamento - *inicio);
    return temposMs_.back();
}

std::optional<std::int64_t> Cronometro::ultimaVoltaMs() const {
    if (temposMs_.empty()) return std::nullopt;
    return temposMs_.back();
}

std::optional<std::int64_t> Cronometro::melhorVoltaMs() const {
    if (temposMs_.empty()) return std::nullopt;
    return *std::min_element(temposMs_.begin(), temposMs_.end());
}

bool Cronometro::pontoAproveitavel(const PontoGps& ponto) const {
    if (ponto.precisaoMetros && *ponto.precisaoMetros > ajustes_.precisaoMaximaMetros) {
        return false;
    }
    // Ponto repetido ou fora de ordem estragaria a conta do tempo.
    return !anterior_ || ponto.horaUtcMs > anterior_->horaUtcMs;
}

// Compara com a posição de alguns metros atrás, e não com o ponto anterior:
// a 10 leituras por segundo o kart anda pouco, e o erro do GPS esconderia o sentido.
bool Cronometro::andandoNoSentidoDaLinha(PosicaoMetros posicao) const {
    if (!referencia_) return false;
    PosicaoMetros andado = posicao - *referencia_;
    if (comprimento(andado) < ajustes_.distanciaParaSentidoMetros && referenciaAntiga_) {
        andado = posicao - *referenciaAntiga_;
    }
    const double distancia = comprimento(andado);
    return distancia > 0.0 &&
           produtoEscalar(andado, sentidoDaLinha_) >= cossenoMinimo_ * distancia;
}

std::optional<std::int64_t> Cronometro::horaDoCruzamento(const Passagem& antes,
                                                         const Passagem& depois) const {
    // Negativo = ainda não chegou na linha. Positivo = já passou.
    const double faltava = produtoEscalar(antes.posicao, sentidoDaLinha_);
    const double passou = produtoEscalar(depois.posicao, sentidoDaLinha_);
    if (faltava >= 0.0 || passou < 0.0) return std::nullopt;

    const double fracao = -faltava / (passou - faltava);
    const PosicaoMetros andado = depois.posicao - antes.posicao;
    const PosicaoMetros local{antes.posicao.leste + andado.leste * fracao,
                              antes.posicao.norte + andado.norte * fracao};
    // Longe do meio da linha é outra parte da pista.
    if (comprimento(local) > ajustes_.meiaLarguraMetros) return std::nullopt;

    const double intervaloMs = static_cast<double>(depois.horaUtcMs - antes.horaUtcMs);
    return antes.horaUtcMs + std::llround(intervaloMs * fracao);
}

void Cronometro::atualizarReferenciaDeSentido(PosicaoMetros posicao) {
    if (referencia_ &&
        comprimento(posicao - *referencia_) < ajustes_.distanciaParaSentidoMetros) {
        return;
    }
    referenciaAntiga_ = referencia_;
    referencia_ = posicao;
}

}  // namespace acceleracing
