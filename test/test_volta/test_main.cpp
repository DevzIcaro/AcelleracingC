// Testes da tarefa 1.3: fechar a primeira volta numa pista nova (T12).
// Usam circuitos simulados. Falta conferir com a gravação real (tarefa 0.5).

#include <unity.h>

#include <cmath>
#include <cstdio>

#include "detector_de_volta.h"
#include "simulador_de_gps.h"

using namespace acceleracing;
using namespace simulador;

void setUp() {}
void tearDown() {}

static DetectorDeVolta rodar(const std::vector<PontoGps>& pontos) {
    DetectorDeVolta detector;
    for (const PontoGps& ponto : pontos) detector.adicionar(ponto);
    return detector;
}

// Quantos metros o kart andou de verdade dentro do traçado encontrado.
static double metrosDoTracado(const DetectorDeVolta& detector, const AjustesDoGps& gps) {
    const auto& tracado = detector.tracado();
    const double segundos =
        static_cast<double>(tracado.back().horaUtcMs - tracado.front().horaUtcMs) / 1000.0;
    return segundos * gps.velocidadeMetrosPorSegundo;
}

static void conferirVolta(const char* nome, const Caminho& volta, const AjustesDoGps& gps,
                          double toleranciaMetros) {
    const DetectorDeVolta detector = rodar(gravar(repetir(volta, 3), gps));
    TEST_ASSERT_TRUE_MESSAGE(detector.fechou(), nome);

    const double esperado = comprimentoDoCaminho(volta);
    const double obtido = metrosDoTracado(detector, gps);
    char registro[120];
    std::snprintf(registro, sizeof(registro), "%s: volta de %.0f m, achou %.0f m", nome,
                  esperado, obtido);
    TEST_MESSAGE(registro);
    TEST_ASSERT_TRUE_MESSAGE(std::fabs(obtido - esperado) <= toleranciaMetros, registro);
}

static AjustesDoGps gpsDoCelular(std::uint32_t semente) {
    AjustesDoGps gps;
    gps.leiturasPorSegundo = 1.0;
    gps.velocidadeMetrosPorSegundo = 10.0;
    gps.derivaMetros = 3.0;
    gps.tremorMetros = 0.5;
    gps.semente = semente;
    return gps;
}

void test_quarteirao() { conferirVolta("quarteirao", quarteirao(100, 80), {}, 15); }

void test_kartodromo_com_retas_vizinhas() {
    conferirVolta("kartodromo", kartodromo(), {}, 15);
}

void test_kartodromo_no_sentido_inverso() {
    conferirVolta("kartodromo inverso", inverter(kartodromo()), {}, 15);
}

void test_oito_nao_fecha_no_cruzamento() {
    conferirVolta("oito, largando no cruzamento", oito(80), {}, 15);
    conferirVolta("oito, largando fora dele", comecarEm(oito(80), 0.13), {}, 15);
}

void test_gps_de_celular_com_erro() {
    for (std::uint32_t semente = 1; semente <= 20; ++semente) {
        conferirVolta("quarteirao, celular", quarteirao(100, 80), gpsDoCelular(semente), 30);
        conferirVolta("kartodromo, celular", kartodromo(), gpsDoCelular(semente), 30);
    }
}

void test_saindo_do_box_fora_do_tracado() {
    Caminho caminho{{75, -60}};
    const Caminho voltas = repetir(quarteirao(100, 80), 3);
    caminho.push_back({75, 0});
    caminho.push_back({100, 0});
    caminho.insert(caminho.end(), voltas.begin() + 2, voltas.end());

    const AjustesDoGps gps;
    const DetectorDeVolta detector = rodar(gravar(caminho, gps));
    TEST_ASSERT_TRUE(detector.fechou());
    TEST_ASSERT_TRUE(std::fabs(metrosDoTracado(detector, gps) - 360.0) <= 15.0);
}

void test_ida_e_volta_na_mesma_rua_nao_e_volta() {
    TEST_ASSERT_FALSE(rodar(gravar({{0, 0}, {300, 0}, {0, 0}}, {})).fechou());
}

void test_caminho_que_nao_volta() {
    TEST_ASSERT_FALSE(rodar(gravar({{0, 0}, {400, 0}, {400, 500}}, {})).fechou());
}

void test_parado_nao_fecha_volta() {
    AjustesDoGps gps = gpsDoCelular(1);
    gps.derivaMetros = 5.0;
    gps.tremorMetros = 1.0;
    for (gps.semente = 1; gps.semente <= 20; ++gps.semente) {
        TEST_ASSERT_FALSE(rodar(gravarParado(20 * 60, gps)).fechou());
    }
}

void test_ponto_impreciso_e_ignorado() {
    std::vector<PontoGps> pontos = gravar(repetir(quarteirao(100, 80), 2), {});
    PontoGps ruim = pontos[100];
    ruim.latitude += 0.01;  // pula mais de 1 km
    ruim.precisaoMetros = 500.0f;
    pontos.insert(pontos.begin() + 100, ruim);

    const DetectorDeVolta detector = rodar(pontos);
    TEST_ASSERT_TRUE(detector.fechou());
    for (const PontoGps& ponto : detector.tracado()) {
        TEST_ASSERT_FALSE(ponto.latitude == ruim.latitude);
    }
}

void test_tracado_so_tem_pontos_reais_do_gps() {  // T13
    const std::vector<PontoGps> pontos = gravar(repetir(quarteirao(100, 80), 2), {});
    const DetectorDeVolta detector = rodar(pontos);
    TEST_ASSERT_TRUE(detector.fechou());

    std::size_t i = 0;
    while (pontos[i].horaUtcMs != detector.tracado().front().horaUtcMs) ++i;
    for (const PontoGps& ponto : detector.tracado()) {
        TEST_ASSERT_TRUE(ponto.latitude == pontos[i].latitude);
        TEST_ASSERT_TRUE(ponto.longitude == pontos[i].longitude);
        ++i;
    }
}

void test_avisa_o_fechamento_uma_vez_so() {
    DetectorDeVolta detector;
    int avisos = 0;
    for (const PontoGps& ponto : gravar(repetir(quarteirao(100, 80), 4), {})) {
        if (detector.adicionar(ponto)) ++avisos;
    }
    TEST_ASSERT_EQUAL_INT(1, avisos);
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_quarteirao);
    RUN_TEST(test_kartodromo_com_retas_vizinhas);
    RUN_TEST(test_kartodromo_no_sentido_inverso);
    RUN_TEST(test_oito_nao_fecha_no_cruzamento);
    RUN_TEST(test_gps_de_celular_com_erro);
    RUN_TEST(test_saindo_do_box_fora_do_tracado);
    RUN_TEST(test_ida_e_volta_na_mesma_rua_nao_e_volta);
    RUN_TEST(test_caminho_que_nao_volta);
    RUN_TEST(test_parado_nao_fecha_volta);
    RUN_TEST(test_ponto_impreciso_e_ignorado);
    RUN_TEST(test_tracado_so_tem_pontos_reais_do_gps);
    RUN_TEST(test_avisa_o_fechamento_uma_vez_so);
    return UNITY_END();
}
