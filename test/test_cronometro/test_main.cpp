// Testes da tarefa 1.4: linha de largada e tempo de volta.
// Usam circuitos simulados. Falta conferir com a gravação real (tarefa 0.5).

#include <unity.h>

#include <cstdio>
#include <cstdlib>

#include "cronometro.h"
#include "detector_de_volta.h"
#include "simulador_de_gps.h"

using namespace acceleracing;
using namespace simulador;

void setUp() {}
void tearDown() {}

static Cronometro cronometrar(const LinhaDeLargada& linha, const std::vector<PontoGps>& pontos) {
    Cronometro cronometro(linha);
    for (const PontoGps& ponto : pontos) cronometro.adicionar(ponto);
    return cronometro;
}

// Como no uso real: descobre o circuito, cria a linha e cronometra a sessão toda.
static Cronometro sessaoCompleta(const std::vector<PontoGps>& pontos) {
    DetectorDeVolta detector;
    for (const PontoGps& ponto : pontos) detector.adicionar(ponto);
    TEST_ASSERT_TRUE(detector.fechou());
    const std::optional<LinhaDeLargada> linha = linhaNoInicioDoTracado(detector.tracado());
    TEST_ASSERT_TRUE(linha.has_value());
    return cronometrar(*linha, pontos);
}

static void conferirTempo(double esperadoSegundos, std::int64_t obtidoMs, int toleranciaMs) {
    char registro[80];
    std::snprintf(registro, sizeof(registro), "esperado %.3f s, cronometrado %.3f s",
                  esperadoSegundos, static_cast<double>(obtidoMs) / 1000.0);
    TEST_MESSAGE(registro);
    const std::int64_t diferenca =
        obtidoMs - static_cast<std::int64_t>(esperadoSegundos * 1000.0 + 0.5);
    TEST_ASSERT_TRUE_MESSAGE(std::llabs(diferenca) <= toleranciaMs, registro);
}

// Volta que começa no meio de uma reta que vai pro leste.
static Caminho voltaDeTeste() { return comecarEm(quarteirao(100, 80), 0.1); }

static LinhaDeLargada linhaNoComecoDaVolta(const Caminho& volta) {
    const PontoGps inicio = gravar(volta, {}).front();
    return {inicio.latitude, inicio.longitude, 90.0};
}

void test_tempos_ultima_e_melhor_volta() {
    // Volta de 360 m. A primeira só leva o kart até a linha.
    const Caminho volta = voltaDeTeste();
    const Cronometro cronometro =
        cronometrar(linhaNoComecoDaVolta(volta), gravarVoltas(volta, {15, 10, 20, 12, 15}, {}));

    TEST_ASSERT_EQUAL_INT(3, static_cast<int>(cronometro.temposMs().size()));
    conferirTempo(36.0, cronometro.temposMs()[0], 5);
    conferirTempo(18.0, cronometro.temposMs()[1], 5);
    conferirTempo(30.0, cronometro.temposMs()[2], 5);
    conferirTempo(30.0, cronometro.ultimaVoltaMs().value(), 5);
    conferirTempo(18.0, cronometro.melhorVoltaMs().value(), 5);
    TEST_ASSERT_EQUAL_INT(4, cronometro.voltaAtual());
}

void test_uma_leitura_por_segundo_ainda_acerta_o_milissegundo() {
    // Sem erro de GPS, o cálculo entre dois pontos compensa a leitura lenta.
    AjustesDoGps lento;
    lento.leiturasPorSegundo = 1.0;
    const Caminho volta = voltaDeTeste();
    const Cronometro cronometro =
        cronometrar(linhaNoComecoDaVolta(volta), gravarVoltas(volta, {11, 11, 11, 11}, lento));
    conferirTempo(360.0 / 11.0, cronometro.temposMs().at(0), 5);
}

void test_antes_de_completar_nao_inventa_tempo() {
    const Caminho volta = voltaDeTeste();
    const Cronometro cronometro =
        cronometrar(linhaNoComecoDaVolta(volta), gravarVoltas(volta, {15}, {}));
    TEST_ASSERT_EQUAL_INT(0, cronometro.voltaAtual());
    TEST_ASSERT_FALSE(cronometro.ultimaVoltaMs().has_value());
    TEST_ASSERT_FALSE(cronometro.melhorVoltaMs().has_value());
}

void test_circuito_novo_cronometra_ja_a_primeira_volta() {
    for (const Caminho& volta : {quarteirao(100, 80), kartodromo(), inverter(kartodromo())}) {
        const Cronometro cronometro = sessaoCompleta(gravar(repetir(volta, 4), {}));
        TEST_ASSERT_EQUAL_INT(3, static_cast<int>(cronometro.temposMs().size()));
        for (const std::int64_t tempo : cronometro.temposMs()) {
            conferirTempo(comprimentoDoCaminho(volta) / 15.0, tempo, 20);
        }
    }
}

void test_oito_com_a_linha_perto_do_cruzamento() {
    const Cronometro cronometro = sessaoCompleta(gravar(repetir(oito(80), 4), {}));
    TEST_ASSERT_EQUAL_INT(3, static_cast<int>(cronometro.temposMs().size()));
}

void test_sentido_contrario_nao_conta() {
    const Caminho volta = voltaDeTeste();
    const Cronometro cronometro = cronometrar(
        linhaNoComecoDaVolta(volta), gravarVoltas(inverter(volta), {15, 15, 15}, {}));
    TEST_ASSERT_EQUAL_INT(0, cronometro.voltaAtual());
}

void test_parado_em_cima_da_linha_nao_conta_voltas() {
    AjustesDoGps gps;
    gps.leiturasPorSegundo = 1.0;
    gps.derivaMetros = 5.0;
    gps.tremorMetros = 1.0;
    for (gps.semente = 1; gps.semente <= 20; ++gps.semente) {
        const PontoGps centro = gravarParado(1, {}).front();
        const Cronometro cronometro = cronometrar(
            {centro.latitude, centro.longitude, 90.0}, gravarParado(20 * 60, gps));
        TEST_ASSERT_TRUE(cronometro.temposMs().empty());
    }
}

void test_gps_de_celular_com_erro() {
    AjustesDoGps celular;
    celular.leiturasPorSegundo = 1.0;
    celular.velocidadeMetrosPorSegundo = 10.0;
    celular.derivaMetros = 3.0;
    celular.tremorMetros = 0.5;
    for (celular.semente = 1; celular.semente <= 20; ++celular.semente) {
        const Cronometro cronometro =
            sessaoCompleta(gravar(repetir(quarteirao(100, 80), 5), celular));
        TEST_ASSERT_EQUAL_INT(4, static_cast<int>(cronometro.temposMs().size()));
        // Alguns metros de erro a 10 m/s viram décimos de segundo.
        for (const std::int64_t tempo : cronometro.temposMs()) conferirTempo(36.0, tempo, 1500);
    }
}

void test_ponto_repetido_ou_fora_de_ordem_e_ignorado() {
    const Caminho volta = voltaDeTeste();
    std::vector<PontoGps> pontos = gravarVoltas(volta, {15, 15, 15}, {});
    pontos.insert(pontos.begin() + 300, pontos[299]);
    pontos.insert(pontos.begin() + 400, pontos[200]);
    const Cronometro cronometro = cronometrar(linhaNoComecoDaVolta(volta), pontos);
    TEST_ASSERT_EQUAL_INT(1, static_cast<int>(cronometro.temposMs().size()));
    conferirTempo(24.0, cronometro.temposMs()[0], 5);
}

void test_tracado_vazio_ou_curto_nao_gera_linha() {
    TEST_ASSERT_FALSE(linhaNoInicioDoTracado({}).has_value());
    TEST_ASSERT_FALSE(linhaNoInicioDoTracado(gravar({{0, 0}, {5, 0}}, {})).has_value());
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_tempos_ultima_e_melhor_volta);
    RUN_TEST(test_uma_leitura_por_segundo_ainda_acerta_o_milissegundo);
    RUN_TEST(test_antes_de_completar_nao_inventa_tempo);
    RUN_TEST(test_circuito_novo_cronometra_ja_a_primeira_volta);
    RUN_TEST(test_oito_com_a_linha_perto_do_cruzamento);
    RUN_TEST(test_sentido_contrario_nao_conta);
    RUN_TEST(test_parado_em_cima_da_linha_nao_conta_voltas);
    RUN_TEST(test_gps_de_celular_com_erro);
    RUN_TEST(test_ponto_repetido_ou_fora_de_ordem_e_ignorado);
    RUN_TEST(test_tracado_vazio_ou_curto_nao_gera_linha);
    return UNITY_END();
}
