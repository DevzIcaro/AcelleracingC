// Ponte entre a página (JavaScript) e o núcleo em C++ (tarefa 2.1, T30, T32).
//
// Só repassa valores, sem nenhuma lógica: a lógica fica no núcleo, que é o
// mesmo da placa. Tudo vai como double porque é o número que o JavaScript usa.
// "Vazio" vira NaN na ida e na volta.

#include <emscripten/emscripten.h>

#include <cmath>
#include <optional>

#include "sessao_ao_vivo.h"

using namespace acceleracing;

namespace {

SessaoAoVivo sessao;

std::optional<float> opcional(double valor) {
    if (std::isnan(valor)) return std::nullopt;
    return static_cast<float>(valor);
}

double paraJavaScript(const std::optional<std::int64_t>& valor) {
    return valor ? static_cast<double>(*valor) : std::nan("");
}

}  // namespace

extern "C" {

EMSCRIPTEN_KEEPALIVE void nova_sessao() { sessao = SessaoAoVivo(); }

EMSCRIPTEN_KEEPALIVE int adicionar_ponto(double horaUtcMs, double latitude, double longitude,
                                         double velocidade, double precisao) {
    PontoGps ponto;
    ponto.horaUtcMs = static_cast<std::int64_t>(horaUtcMs);
    ponto.latitude = latitude;
    ponto.longitude = longitude;
    ponto.velocidadeMetrosPorSegundo = opcional(velocidade);
    ponto.precisaoMetros = opcional(precisao);
    return static_cast<int>(sessao.adicionar(ponto));
}

EMSCRIPTEN_KEEPALIVE int volta_atual() {
    return sessao.cronometro() ? sessao.cronometro()->voltaAtual() : 0;
}

EMSCRIPTEN_KEEPALIVE int quantidade_de_voltas() {
    return sessao.cronometro() ? static_cast<int>(sessao.cronometro()->temposMs().size()) : 0;
}

// Tempo de uma volta completa. A primeira é a de índice 0.
EMSCRIPTEN_KEEPALIVE double tempo_da_volta_ms(int indice) {
    return static_cast<double>(sessao.cronometro()->temposMs().at(static_cast<std::size_t>(indice)));
}

// O contorno é o circuito já suavizado, só pra desenhar (T13).
EMSCRIPTEN_KEEPALIVE int pontos_do_contorno() {
    return static_cast<int>(sessao.contorno().size());
}

EMSCRIPTEN_KEEPALIVE double latitude_do_contorno(int indice) {
    return sessao.contorno().at(static_cast<std::size_t>(indice)).latitude;
}

EMSCRIPTEN_KEEPALIVE double longitude_do_contorno(int indice) {
    return sessao.contorno().at(static_cast<std::size_t>(indice)).longitude;
}

EMSCRIPTEN_KEEPALIVE double fracao_da_largada() { return sessao.fracaoDaLargada(); }

// Só chamar depois que o circuito fechou.
EMSCRIPTEN_KEEPALIVE double largada_latitude() { return sessao.largada()->latitude; }
EMSCRIPTEN_KEEPALIVE double largada_longitude() { return sessao.largada()->longitude; }
EMSCRIPTEN_KEEPALIVE double largada_rumo() { return sessao.largada()->rumoGraus; }

EMSCRIPTEN_KEEPALIVE int mover_largada(double fracao) {
    return sessao.moverLargada(fracao) ? 1 : 0;
}

EMSCRIPTEN_KEEPALIVE double inicio_da_volta_ms() {
    return sessao.cronometro() ? paraJavaScript(sessao.cronometro()->inicioDaVoltaMs())
                               : std::nan("");
}

EMSCRIPTEN_KEEPALIVE double ultima_volta_ms() {
    return sessao.cronometro() ? paraJavaScript(sessao.cronometro()->ultimaVoltaMs())
                               : std::nan("");
}

EMSCRIPTEN_KEEPALIVE double melhor_volta_ms() {
    return sessao.cronometro() ? paraJavaScript(sessao.cronometro()->melhorVoltaMs())
                               : std::nan("");
}

}  // extern "C"
