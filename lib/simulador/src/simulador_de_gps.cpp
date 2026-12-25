#include "simulador_de_gps.h"

#include <algorithm>
#include <cmath>
#include <random>

namespace simulador {
namespace {

using acceleracing::PontoGps;
using acceleracing::PosicaoMetros;

constexpr double PI = 3.14159265358979323846;
constexpr double METROS_POR_GRAU = 6371008.8 * PI / 180.0;

// Ponto inventado no meio do mar, pra não apontar pra lugar nenhum.
constexpr double LATITUDE_BASE = -24.0;
constexpr double LONGITUDE_BASE = -40.0;
constexpr std::int64_t HORA_INICIAL_MS = 1800000000000;

class ErroDoGps {
public:
    explicit ErroDoGps(const AjustesDoGps& ajustes)
        : ajustes_(ajustes),
          sorteio_(ajustes.semente),
          // A deriva leva uns 60 segundos pra mudar por completo.
          memoria_(std::exp(-1.0 / (60.0 * ajustes.leiturasPorSegundo))) {
        deriva_ = {ajustes.derivaMetros * normal(), ajustes.derivaMetros * normal()};
    }

    PosicaoMetros proximo() {
        const double novidade = ajustes_.derivaMetros * std::sqrt(1 - memoria_ * memoria_);
        deriva_.leste = deriva_.leste * memoria_ + novidade * normal();
        deriva_.norte = deriva_.norte * memoria_ + novidade * normal();
        return {deriva_.leste + ajustes_.tremorMetros * normal(),
                deriva_.norte + ajustes_.tremorMetros * normal()};
    }

private:
    // Conta própria (Box-Muller) porque std::normal_distribution dá números
    // diferentes em cada compilador, e o teste tem que ser igual em todos.
    double normal() {
        const double a = (sorteio_() + 1.0) / 4294967297.0;
        const double b = (sorteio_() + 1.0) / 4294967297.0;
        return std::sqrt(-2.0 * std::log(a)) * std::cos(2.0 * PI * b);
    }

    AjustesDoGps ajustes_;
    std::mt19937 sorteio_;
    double memoria_;
    PosicaoMetros deriva_;
};

PontoGps montarPonto(PosicaoMetros real, ErroDoGps& erro, double segundos, double velocidade) {
    const PosicaoMetros desvio = erro.proximo();
    PontoGps ponto;
    ponto.horaUtcMs = HORA_INICIAL_MS + std::llround(segundos * 1000.0);
    ponto.latitude = LATITUDE_BASE + (real.norte + desvio.norte) / METROS_POR_GRAU;
    ponto.longitude = LONGITUDE_BASE + (real.leste + desvio.leste) /
                                           (METROS_POR_GRAU * std::cos(LATITUDE_BASE * PI / 180.0));
    ponto.velocidadeMetrosPorSegundo = static_cast<float>(velocidade);
    return ponto;
}

PosicaoMetros posicaoEm(const Caminho& caminho, double metros) {
    for (std::size_t i = 1; i < caminho.size(); ++i) {
        const PosicaoMetros trecho = caminho[i] - caminho[i - 1];
        const double tamanho = comprimento(trecho);
        if (metros <= tamanho && tamanho > 0) {
            const double fracao = metros / tamanho;
            return {caminho[i - 1].leste + trecho.leste * fracao,
                    caminho[i - 1].norte + trecho.norte * fracao};
        }
        metros -= tamanho;
    }
    return caminho.back();
}

}  // namespace

double comprimentoDoCaminho(const Caminho& caminho) {
    double total = 0.0;
    for (std::size_t i = 1; i < caminho.size(); ++i) {
        total += comprimento(caminho[i] - caminho[i - 1]);
    }
    return total;
}

Caminho repetir(const Caminho& volta, int vezes) {
    Caminho resultado = volta;
    for (int i = 1; i < vezes; ++i) {
        resultado.insert(resultado.end(), volta.begin() + 1, volta.end());
    }
    return resultado;
}

Caminho inverter(Caminho caminho) {
    std::reverse(caminho.begin(), caminho.end());
    return caminho;
}

Caminho comecarEm(const Caminho& volta, double fracao) {
    double falta = comprimentoDoCaminho(volta) * fracao;
    const PosicaoMetros inicio = posicaoEm(volta, falta);
    std::size_t canto = 1;
    while (canto + 1 < volta.size() &&
           falta >= comprimento(volta[canto] - volta[canto - 1])) {
        falta -= comprimento(volta[canto] - volta[canto - 1]);
        ++canto;
    }
    Caminho resultado{inicio};
    resultado.insert(resultado.end(), volta.begin() + static_cast<long>(canto), volta.end());
    resultado.insert(resultado.end(), volta.begin() + 1, volta.begin() + static_cast<long>(canto));
    resultado.push_back(inicio);
    return resultado;
}

Caminho quarteirao(double largura, double altura) {
    return {{0, 0}, {largura, 0}, {largura, altura}, {0, altura}, {0, 0}};
}

// Começa no cruzamento do meio, que é o caso mais difícil pro detector.
Caminho oito(double raio) {
    Caminho caminho;
    constexpr int PARTES = 180;
    for (int i = 0; i <= PARTES; ++i) {
        const double angulo = 2.0 * PI * i / PARTES;
        caminho.push_back({raio * std::sin(angulo), raio * std::sin(angulo) * std::cos(angulo)});
    }
    return caminho;
}

Caminho kartodromo() {
    return {{0, 0},    {150, 0},  {165, 10}, {165, 35}, {150, 45}, {60, 45}, {55, 49},
            {60, 53},  {130, 53}, {140, 65}, {130, 80}, {20, 80},  {0, 70},  {-10, 40},
            {-10, 10}, {0, 0}};
}

std::vector<PontoGps> gravar(const Caminho& caminho, const AjustesDoGps& ajustes) {
    ErroDoGps erro(ajustes);
    std::vector<PontoGps> pontos;
    const double total = comprimentoDoCaminho(caminho);
    for (int i = 0;; ++i) {
        const double segundos = i / ajustes.leiturasPorSegundo;
        const double metros = segundos * ajustes.velocidadeMetrosPorSegundo;
        if (metros > total) return pontos;
        pontos.push_back(montarPonto(posicaoEm(caminho, metros), erro, segundos,
                                     ajustes.velocidadeMetrosPorSegundo));
    }
}

std::vector<PontoGps> gravarVoltas(const Caminho& volta, const std::vector<double>& velocidades,
                                   const AjustesDoGps& ajustes) {
    ErroDoGps erro(ajustes);
    std::vector<PontoGps> pontos;
    const double tamanho = comprimentoDoCaminho(volta);
    double inicioDaVolta = 0.0;
    int leitura = 0;
    for (const double velocidade : velocidades) {
        const double fimDaVolta = inicioDaVolta + tamanho / velocidade;
        for (;; ++leitura) {
            const double segundos = leitura / ajustes.leiturasPorSegundo;
            if (segundos >= fimDaVolta) break;
            const double metros = (segundos - inicioDaVolta) * velocidade;
            pontos.push_back(montarPonto(posicaoEm(volta, metros), erro, segundos, velocidade));
        }
        inicioDaVolta = fimDaVolta;
    }
    return pontos;
}

std::vector<PontoGps> gravarParado(double segundos, const AjustesDoGps& ajustes) {
    ErroDoGps erro(ajustes);
    std::vector<PontoGps> pontos;
    for (int i = 0; i / ajustes.leiturasPorSegundo < segundos; ++i) {
        pontos.push_back(montarPonto({0, 0}, erro, i / ajustes.leiturasPorSegundo, 0.0));
    }
    return pontos;
}

}  // namespace simulador
