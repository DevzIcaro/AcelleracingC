// Marca o tempo de cada volta pela linha de largada/chegada (tarefa 1.4).
//
// O GPS quase nunca tem um ponto exatamente em cima da linha. Por isso a hora
// da passagem é calculada entre o ponto de antes e o de depois da linha.

#pragma once

#include <cstdint>
#include <optional>
#include <vector>

#include "plano_local.h"
#include "ponto_gps.h"

namespace acceleracing {

struct LinhaDeLargada {
    // Meio da linha.
    double latitude = 0.0;
    double longitude = 0.0;
    // Pra onde o kart anda ao cruzar: 0 = norte, 90 = leste, 180 = sul.
    double rumoGraus = 0.0;
};

// Cria a linha a partir do traçado de um circuito novo (DetectorDeVolta).
// Ela fica alguns metros depois do ponto A, porque é preciso ter ponto do GPS
// dos dois lados da linha pra cronometrar já a primeira volta.
// Devolve vazio se o traçado for curto demais.
std::optional<LinhaDeLargada> linhaNoInicioDoTracado(const std::vector<PontoGps>& tracado);

// Linha em qualquer lugar do circuito, pro piloto corrigir a largada (T24, T44).
// A fração vai de 0 (ponto A) a 1 (uma volta inteira, de novo no ponto A).
std::optional<LinhaDeLargada> linhaNaFracaoDoTracado(const std::vector<PontoGps>& tracado,
                                                     double fracao);

// O contrário: em que parte do circuito a linha está, de 0 a 1.
// O traçado não pode estar vazio.
double fracaoDaLinhaNoTracado(const std::vector<PontoGps>& tracado, const LinhaDeLargada& linha);

// Valores iniciais, acertados com circuitos simulados.
// Precisam ser conferidos com gravações reais (tarefa 0.5).
struct AjustesDoCronometro {
    // Quanto a linha se estende pra cada lado. Mais larga que a pista, pra
    // cobrir o erro do GPS: perder uma passagem juntaria duas voltas numa só.
    double meiaLarguraMetros = 15.0;
    double diferencaMaximaDeSentidoGraus = 60.0;
    // Quanto o kart precisa andar pra dar pra confiar no sentido dele.
    double distanciaParaSentidoMetros = 5.0;
    // Depois de cruzar, só vale cruzar de novo após se afastar isto da linha.
    double afastamentoMinimoMetros = 40.0;
    // Ponto com erro maior que este é ignorado.
    float precisaoMaximaMetros = 20.0f;
};

class Cronometro {
public:
    explicit Cronometro(const LinhaDeLargada& linha, const AjustesDoCronometro& ajustes = {});

    // Recebe o próximo ponto. Quando ele completa uma volta, devolve o tempo
    // dela em milissegundos.
    std::optional<std::int64_t> adicionar(const PontoGps& ponto);

    // 0 antes de cruzar a linha pela primeira vez; depois 1, 2, 3...
    int voltaAtual() const { return voltaAtual_; }

    // Hora em que a volta atual começou. Vazio antes da primeira passagem.
    std::optional<std::int64_t> inicioDaVoltaMs() const { return inicioDaVoltaMs_; }

    // Tempos de todas as voltas completas, em milissegundos, na ordem.
    const std::vector<std::int64_t>& temposMs() const { return temposMs_; }
    std::optional<std::int64_t> ultimaVoltaMs() const;
    std::optional<std::int64_t> melhorVoltaMs() const;

private:
    struct Passagem {
        PosicaoMetros posicao;
        std::int64_t horaUtcMs;
    };

    bool pontoAproveitavel(const PontoGps& ponto) const;
    bool andandoNoSentidoDaLinha(PosicaoMetros posicao) const;
    std::optional<std::int64_t> horaDoCruzamento(const Passagem& antes,
                                                 const Passagem& depois) const;
    void atualizarReferenciaDeSentido(PosicaoMetros posicao);

    AjustesDoCronometro ajustes_;
    PlanoLocal plano_;               // a origem (0, 0) é o meio da linha
    PosicaoMetros sentidoDaLinha_;   // tamanho 1
    double cossenoMinimo_;

    std::optional<Passagem> anterior_;
    // Onde o kart estava há alguns metros, e um pouco antes disso.
    std::optional<PosicaoMetros> referencia_;
    std::optional<PosicaoMetros> referenciaAntiga_;

    bool podeCruzar_ = true;
    std::optional<std::int64_t> inicioDaVoltaMs_;
    int voltaAtual_ = 0;
    std::vector<std::int64_t> temposMs_;
};

}  // namespace acceleracing
