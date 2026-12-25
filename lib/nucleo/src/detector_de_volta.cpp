#include "detector_de_volta.h"

#include <algorithm>
#include <cmath>
#include <cstddef>

namespace acceleracing {
namespace {

constexpr double RADIANOS_POR_GRAU = 3.14159265358979323846 / 180.0;

// Menor distância entre um ponto e o trecho reto que vai de "inicio" a "fim".
double distanciaAteTrecho(PosicaoMetros ponto, PosicaoMetros inicio, PosicaoMetros fim) {
    const PosicaoMetros trecho = fim - inicio;
    const double tamanhoAoQuadrado = produtoEscalar(trecho, trecho);
    if (tamanhoAoQuadrado == 0.0) return comprimento(ponto - inicio);

    // 0 = começo do trecho, 1 = fim.
    const double fracao = std::clamp(
        produtoEscalar(ponto - inicio, trecho) / tamanhoAoQuadrado, 0.0, 1.0);
    const PosicaoMetros maisPerto{inicio.leste + trecho.leste * fracao,
                                  inicio.norte + trecho.norte * fracao};
    return comprimento(ponto - maisPerto);
}

}  // namespace

DetectorDeVolta::DetectorDeVolta(const AjustesDoDetector& ajustes)
    : ajustes_(ajustes),
      cossenoMinimo_(
          std::cos(ajustes.diferencaMaximaDeSentidoGraus * RADIANOS_POR_GRAU)) {}

bool DetectorDeVolta::adicionar(const PontoGps& ponto) {
    if (fechou_ || !pontoConfiavel(ponto)) return false;

    if (!plano_) plano_.emplace(ponto.latitude, ponto.longitude);
    pontos_.push_back(ponto);
    if (!criarMarco(plano_->paraMetros(ponto.latitude, ponto.longitude))) return false;

    const std::optional<Reencontro> reencontro = procurarReencontro();
    if (!reencontro) {
        reencontrosSeguidos_ = 0;
        return false;
    }

    // A volta fecha no primeiro reencontro; os seguintes só confirmam.
    if (reencontrosSeguidos_ == 0) primeiroReencontro_ = reencontro;
    ++reencontrosSeguidos_;
    if (reencontrosSeguidos_ < ajustes_.marcosParaConfirmar) return false;

    guardarTracado(*primeiroReencontro_);
    fechou_ = true;
    return true;
}

bool DetectorDeVolta::pontoConfiavel(const PontoGps& ponto) const {
    // Sem precisão informada não há como desconfiar do ponto, então ele vale.
    return !ponto.precisaoMetros ||
           *ponto.precisaoMetros <= ajustes_.precisaoMaximaMetros;
}

// Só cria marco quando o kart andou o suficiente. Parado, o GPS fica
// tremendo no lugar, e o sentido desse tremor não significa nada.
bool DetectorDeVolta::criarMarco(PosicaoMetros posicao) {
    const std::size_t indiceDoPonto = pontos_.size() - 1;
    if (marcos_.empty()) {
        marcos_.push_back({posicao, {}, 0.0, indiceDoPonto});
        return false;
    }

    const Marco& anterior = marcos_.back();
    const PosicaoMetros andado = posicao - anterior.posicao;
    const double distancia = comprimento(andado);
    if (distancia < ajustes_.distanciaEntreMarcosMetros) return false;

    const PosicaoMetros sentido{andado.leste / distancia, andado.norte / distancia};
    marcos_.push_back(
        {posicao, sentido, anterior.percorridoMetros + distancia, indiceDoPonto});
    return true;
}

// Procura, na trilha já percorrida, o trecho mais perto do kart que tenha o
// mesmo sentido.
std::optional<DetectorDeVolta::Reencontro> DetectorDeVolta::procurarReencontro() const {
    const Marco& atual = marcos_.back();
    double menorDistancia = ajustes_.afastamentoMaximoMetros;
    std::optional<std::size_t> encontrado;

    for (std::size_t i = 1; i < marcos_.size(); ++i) {
        const Marco& marco = marcos_[i];
        if (atual.percorridoMetros - marco.percorridoMetros < ajustes_.voltaMinimaMetros) {
            break;  // daqui pra frente os marcos são recentes demais
        }
        if (produtoEscalar(atual.sentido, marco.sentido) < cossenoMinimo_) continue;

        const double distancia =
            distanciaAteTrecho(atual.posicao, marcos_[i - 1].posicao, marco.posicao);
        if (distancia <= menorDistancia) {
            menorDistancia = distancia;
            encontrado = i;
        }
    }
    if (!encontrado || !afastouDoPontoA(*encontrado)) return std::nullopt;
    return Reencontro{pontoMaisPertoDoKart(*encontrado), atual.indiceDoPonto};
}

bool DetectorDeVolta::afastouDoPontoA(std::size_t indiceDoMarco) const {
    const PosicaoMetros pontoA = marcos_[indiceDoMarco].posicao;
    const auto primeiro = marcos_.begin() + static_cast<std::ptrdiff_t>(indiceDoMarco);
    return std::any_of(primeiro, marcos_.end(), [&](const Marco& marco) {
        return comprimento(marco.posicao - pontoA) >=
               ajustes_.afastamentoMinimoDoPontoAMetros;
    });
}

// Entre um marco e o anterior há vários pontos do GPS. Escolhe o mais perto do
// kart, pra começo e fim do traçado se encontrarem o melhor possível.
std::size_t DetectorDeVolta::pontoMaisPertoDoKart(std::size_t indiceDoMarco) const {
    const PosicaoMetros kart = marcos_.back().posicao;
    const std::size_t ultimo = marcos_[indiceDoMarco].indiceDoPonto;
    std::size_t maisPerto = ultimo;
    double menorDistancia = comprimento(kart - marcos_[indiceDoMarco].posicao);

    for (std::size_t i = marcos_[indiceDoMarco - 1].indiceDoPonto; i < ultimo; ++i) {
        const double distancia = comprimento(
            kart - plano_->paraMetros(pontos_[i].latitude, pontos_[i].longitude));
        if (distancia < menorDistancia) {
            menorDistancia = distancia;
            maisPerto = i;
        }
    }
    return maisPerto;
}

void DetectorDeVolta::guardarTracado(const Reencontro& reencontro) {
    tracado_.assign(
        pontos_.begin() + static_cast<std::ptrdiff_t>(reencontro.pontoInicial),
        pontos_.begin() + static_cast<std::ptrdiff_t>(reencontro.pontoFinal) + 1);
}

}  // namespace acceleracing
