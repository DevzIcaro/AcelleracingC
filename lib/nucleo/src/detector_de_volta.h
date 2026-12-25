// Descobre quando o kart fecha a primeira volta numa pista nova (tarefa 1.3, T12).
//
// A ideia: o caminho vira uma trilha de marcos, um a cada poucos metros. A
// volta fecha quando o kart passa de novo por um trecho da trilha NO MESMO
// SENTIDO. O sentido é o que evita os enganos:
//   - circuito em forma de oito: no cruzamento, o kart passa atravessado;
//   - retas vizinhas ou ida e volta na mesma rua: passa ao contrário.
//
// O ponto A não precisa ser onde a gravação começou. Assim funciona também
// quando a sessão começa no box, fora do traçado.
//
// Aqui só se descobre o traçado. O tempo de volta é da tarefa 1.4.

#pragma once

#include <cstddef>
#include <optional>
#include <vector>

#include "plano_local.h"
#include "ponto_gps.h"

namespace acceleracing {

// Valores iniciais, acertados com circuitos simulados.
// Precisam ser conferidos com gravações reais (tarefa 0.5).
struct AjustesDoDetector {
    double distanciaEntreMarcosMetros = 5.0;
    // Cobre o erro do GPS entre uma passada e outra.
    double afastamentoMaximoMetros = 10.0;
    double diferencaMaximaDeSentidoGraus = 35.0;
    // Evita comparar o kart com o trecho que ele acabou de percorrer.
    double voltaMinimaMetros = 100.0;
    // A volta precisa se afastar isto do ponto A. Sem essa regra, o tremor do
    // GPS com o kart parado muito tempo acaba "fechando" uma volta.
    double afastamentoMinimoDoPontoAMetros = 40.0;
    // Marcos seguidos que precisam bater, pra uma coincidência não valer.
    int marcosParaConfirmar = 3;
    // Ponto com erro maior que este é ignorado.
    float precisaoMaximaMetros = 20.0f;
};

class DetectorDeVolta {
public:
    explicit DetectorDeVolta(const AjustesDoDetector& ajustes = {});

    // Recebe o próximo ponto do GPS. Devolve true quando a volta fecha.
    // Depois disso, os pontos novos são ignorados.
    bool adicionar(const PontoGps& ponto);

    bool fechou() const { return fechou_; }

    // Pontos reais do GPS da primeira volta. Vazio enquanto ela não fechar.
    const std::vector<PontoGps>& tracado() const { return tracado_; }

private:
    struct Marco {
        PosicaoMetros posicao;
        PosicaoMetros sentido;     // tamanho 1, vindo do marco anterior
        double percorridoMetros;   // desde o começo da gravação
        std::size_t indiceDoPonto;
    };

    struct Reencontro {
        std::size_t pontoInicial;
        std::size_t pontoFinal;
    };

    bool pontoConfiavel(const PontoGps& ponto) const;
    bool criarMarco(PosicaoMetros posicao);
    std::optional<Reencontro> procurarReencontro() const;
    bool afastouDoPontoA(std::size_t indiceDoMarco) const;
    std::size_t pontoMaisPertoDoKart(std::size_t indiceDoMarco) const;
    void guardarTracado(const Reencontro& reencontro);

    AjustesDoDetector ajustes_;
    double cossenoMinimo_;
    std::optional<PlanoLocal> plano_;
    std::vector<PontoGps> pontos_;
    std::vector<Marco> marcos_;
    std::optional<Reencontro> primeiroReencontro_;
    int reencontrosSeguidos_ = 0;
    bool fechou_ = false;
    std::vector<PontoGps> tracado_;
};

}  // namespace acceleracing
