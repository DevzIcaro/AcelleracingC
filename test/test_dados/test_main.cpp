// Testes da tarefa 1.1: ponto de GPS e sessão.

#include <unity.h>

#include "ponto_gps.h"
#include "sessao.h"

using namespace acceleracing;

void setUp() {}
void tearDown() {}

void test_ponto_guarda_os_valores_do_gps() {
    PontoGps ponto;
    ponto.horaUtcMs = 1797355800100;
    ponto.latitude = -23.7012345;
    ponto.longitude = -46.6976543;
    ponto.velocidadeMetrosPorSegundo = 17.5f;
    ponto.precisaoMetros = 2.5f;

    TEST_ASSERT_TRUE(ponto.horaUtcMs == 1797355800100);
    // Comparação exata: garante que latitude e longitude não perdem casas.
    TEST_ASSERT_TRUE(ponto.latitude == -23.7012345);
    TEST_ASSERT_TRUE(ponto.longitude == -46.6976543);
    TEST_ASSERT_EQUAL_FLOAT(17.5f, ponto.velocidadeMetrosPorSegundo.value());
    TEST_ASSERT_EQUAL_FLOAT(2.5f, ponto.precisaoMetros.value());
}

void test_ponto_sem_velocidade_fica_vazio_e_nao_zero() {
    PontoGps semVelocidade;
    TEST_ASSERT_FALSE(semVelocidade.velocidadeMetrosPorSegundo.has_value());
    TEST_ASSERT_FALSE(semVelocidade.precisaoMetros.has_value());

    PontoGps parado;
    parado.velocidadeMetrosPorSegundo = 0.0f;
    TEST_ASSERT_TRUE(parado.velocidadeMetrosPorSegundo.has_value());
}

void test_sessao_guarda_as_escolhas_do_piloto() {
    Sessao sessao;
    sessao.piloto = "Piloto Teste";
    sessao.circuito = "Circuito 1";
    sessao.clima = Clima::PistaMolhada;
    sessao.tipoDeKart = "125 cc";
    sessao.tipoDePneu = "Chuva";

    TEST_ASSERT_EQUAL_STRING("Piloto Teste", sessao.piloto.c_str());
    TEST_ASSERT_EQUAL_STRING("Circuito 1", sessao.circuito.c_str());
    TEST_ASSERT_TRUE(sessao.clima == Clima::PistaMolhada);
    TEST_ASSERT_EQUAL_STRING("125 cc", sessao.tipoDeKart.c_str());
    TEST_ASSERT_EQUAL_STRING("Chuva", sessao.tipoDePneu.c_str());
}

void test_sessao_nova_nao_inventa_clima_nem_pneus() {
    const Sessao sessao;
    TEST_ASSERT_FALSE(sessao.clima.has_value());
    TEST_ASSERT_FALSE(sessao.pneusPorCanto.em(Canto::SuperiorEsquerdo).has_value());
    TEST_ASSERT_FALSE(sessao.pneusPorCanto.em(Canto::SuperiorDireito).has_value());
    TEST_ASSERT_FALSE(sessao.pneusPorCanto.em(Canto::InferiorEsquerdo).has_value());
    TEST_ASSERT_FALSE(sessao.pneusPorCanto.em(Canto::InferiorDireito).has_value());
}

void test_cada_canto_guarda_o_seu_pneu() {
    PneusPorCanto pneus;
    pneus.informar(Canto::SuperiorEsquerdo, "A1");
    pneus.informar(Canto::SuperiorDireito, "A2");
    pneus.informar(Canto::InferiorEsquerdo, "B1");

    TEST_ASSERT_EQUAL_STRING("A1", pneus.em(Canto::SuperiorEsquerdo)->c_str());
    TEST_ASSERT_EQUAL_STRING("A2", pneus.em(Canto::SuperiorDireito)->c_str());
    TEST_ASSERT_EQUAL_STRING("B1", pneus.em(Canto::InferiorEsquerdo)->c_str());
    TEST_ASSERT_FALSE(pneus.em(Canto::InferiorDireito).has_value());
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_ponto_guarda_os_valores_do_gps);
    RUN_TEST(test_ponto_sem_velocidade_fica_vazio_e_nao_zero);
    RUN_TEST(test_sessao_guarda_as_escolhas_do_piloto);
    RUN_TEST(test_sessao_nova_nao_inventa_clima_nem_pneus);
    RUN_TEST(test_cada_canto_guarda_o_seu_pneu);
    return UNITY_END();
}
