// Junta o detector de volta e o cronômetro durante a corrida (tarefa 2.3).
//
// Num circuito novo ainda não existe linha de largada. Quando a primeira volta
// fecha, a linha é criada (T44) e os pontos já gravados passam de novo no
// cronômetro. Assim a primeira volta também tem tempo. O mesmo acontece quando
// o piloto muda a largada de lugar (T24).

#pragma once

#include <optional>
#include <vector>

#include "contorno.h"
#include "cronometro.h"
#include "detector_de_volta.h"
#include "ponto_gps.h"

namespace acceleracing {

enum class EventoDaSessao {
    Nenhum = 0,
    // A primeira volta fechou. É a hora de avisar o piloto pra conferir a largada.
    CircuitoFechado = 1,
    VoltaCompleta = 2,
};

class SessaoAoVivo {
public:
    EventoDaSessao adicionar(const PontoGps& ponto);

    // Põe a largada em outro lugar do circuito e recalcula todas as voltas.
    // Fração de 0 a 1, contada a partir do ponto A. Devolve false se ainda não
    // houver circuito.
    bool moverLargada(double fracao);

    // Vazios enquanto o circuito não é conhecido.
    const std::optional<Cronometro>& cronometro() const { return cronometro_; }
    const std::optional<LinhaDeLargada>& largada() const { return largada_; }
    // Os pontos reais da primeira volta.
    const std::vector<PontoGps>& tracado() const { return detector_.tracado(); }
    // O mesmo circuito, suavizado. Só pra desenhar (T13).
    const std::vector<PosicaoGeografica>& contorno() const { return contorno_; }
    // Em que parte do circuito a largada está, de 0 a 1. É 0 sem circuito.
    double fracaoDaLargada() const { return fracaoDaLargada_; }

private:
    void recalcularVoltas();

    DetectorDeVolta detector_;
    std::vector<PosicaoGeografica> contorno_;
    std::optional<LinhaDeLargada> largada_;
    double fracaoDaLargada_ = 0.0;
    std::optional<Cronometro> cronometro_;
    // Guarda a sessão toda, pra poder recalcular. No celular cabe com folga;
    // na placa, os pontos vão ter que vir do cartão (etapa 6).
    std::vector<PontoGps> pontos_;
};

}  // namespace acceleracing
