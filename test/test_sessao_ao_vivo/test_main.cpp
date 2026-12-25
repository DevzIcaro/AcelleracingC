// Testes da sessão ao vivo (tarefa 2.3, T44), com circuitos simulados.

#include <unity.h>

#include <cmath>
#include <cstdlib>

#include "sessao_ao_vivo.h"
#include "simulador_de_gps.h"

using namespace acceleracing;
using namespace simulador;

void setUp() {}
void tearDown() {}

void test_avisa_o_circuito_uma_vez_e_conta_todas_as_voltas() {
    SessaoAoVivo sessao;
    int avisosDeCircuito = 0;
    int avisosDeVolta = 0;
    for (const PontoGps& ponto : gravar(repetir(quarteirao(100, 80), 5), {})) {
        const EventoDaSessao evento = sessao.adicionar(ponto);
        if (evento == EventoDaSessao::CircuitoFechado) ++avisosDeCircuito;
        if (evento == EventoDaSessao::VoltaCompleta) ++avisosDeVolta;
    }
    TEST_ASSERT_EQUAL_INT(1, avisosDeCircuito);
    TEST_ASSERT_TRUE(avisosDeVolta >= 3);

    // 360 m a 15 m/s = 24 s, contando desde a primeira volta.
    const auto& tempos = sessao.cronometro()->temposMs();
    TEST_ASSERT_EQUAL_INT(4, static_cast<int>(tempos.size()));
    for (const std::int64_t tempo : tempos) TEST_ASSERT_TRUE(std::llabs(tempo - 24000) <= 20);
}

void test_sem_fechar_volta_nao_ha_cronometro() {
    SessaoAoVivo sessao;
    for (const PontoGps& ponto : gravar({{0, 0}, {500, 0}}, {})) {
        TEST_ASSERT_TRUE(sessao.adicionar(ponto) == EventoDaSessao::Nenhum);
    }
    TEST_ASSERT_FALSE(sessao.cronometro().has_value());
}

void test_mover_a_largada_recalcula_as_voltas() {  // T24
    // Uma volta de cada velocidade: 36, 24, 18, 24 e 24 segundos.
    SessaoAoVivo sessao;
    for (const PontoGps& ponto : gravarVoltas(quarteirao(100, 80), {10, 15, 20, 15, 15}, {})) {
        sessao.adicionar(ponto);
    }

    // No meio do circuito, cada tempo junta metade de uma volta com metade da outra.
    TEST_ASSERT_TRUE(sessao.moverLargada(0.5));
    const auto& tempos = sessao.cronometro()->temposMs();
    TEST_ASSERT_EQUAL_INT(4, static_cast<int>(tempos.size()));
    const int esperados[] = {30000, 21000, 21000, 24000};
    for (std::size_t i = 0; i < tempos.size(); ++i) {
        TEST_ASSERT_INT_WITHIN(400, esperados[i], static_cast<int>(tempos[i]));
    }
}

void test_largada_funciona_em_qualquer_lugar_do_circuito() {
    for (const Caminho& volta : {quarteirao(100, 80), kartodromo(), oito(80)}) {
        SessaoAoVivo sessao;
        for (const PontoGps& ponto : gravar(repetir(volta, 5), {})) sessao.adicionar(ponto);
        const double esperadoMs = comprimentoDoCaminho(volta) / 15.0 * 1000.0;

        for (int i = 0; i <= 50; ++i) {
            TEST_ASSERT_TRUE(sessao.moverLargada(i / 50.0));
            const auto& tempos = sessao.cronometro()->temposMs();
            TEST_ASSERT_TRUE(tempos.size() >= 3);
            for (const std::int64_t tempo : tempos) {
                TEST_ASSERT_INT_WITHIN(60, static_cast<int>(esperadoMs), static_cast<int>(tempo));
            }
        }
    }
}

void test_mover_a_largada_sem_circuito_nao_faz_nada() {
    SessaoAoVivo sessao;
    TEST_ASSERT_FALSE(sessao.moverLargada(0.5));
    TEST_ASSERT_FALSE(sessao.cronometro().has_value());
}

void test_mover_no_meio_da_sessao_da_o_mesmo_que_mover_no_fim() {
    SessaoAoVivo moveuNoMeio;
    SessaoAoVivo moveuNoFim;
    for (const PontoGps& ponto : gravarVoltas(kartodromo(), {10, 12, 14, 13, 15}, {})) {
        moveuNoFim.adicionar(ponto);
        if (moveuNoMeio.adicionar(ponto) == EventoDaSessao::CircuitoFechado) {
            TEST_ASSERT_TRUE(moveuNoMeio.moverLargada(0.5));
        }
    }
    TEST_ASSERT_TRUE(moveuNoFim.moverLargada(0.5));

    TEST_ASSERT_TRUE(moveuNoFim.cronometro()->temposMs().size() >= 3);
    TEST_ASSERT_TRUE(moveuNoMeio.cronometro()->temposMs() == moveuNoFim.cronometro()->temposMs());
}

void test_sabe_em_que_parte_do_circuito_a_largada_esta() {
    SessaoAoVivo sessao;
    for (const PontoGps& ponto : gravar(repetir(kartodromo(), 3), {})) sessao.adicionar(ponto);

    // A largada automática fica uns 10 m depois do ponto A.
    const double automatica = 10.0 / comprimentoDoCaminho(kartodromo());
    TEST_ASSERT_TRUE(std::fabs(sessao.fracaoDaLargada() - automatica) < 0.01);

    // Voltar pro mesmo lugar tem que dar a mesma linha (o controle do app faz isso).
    const LinhaDeLargada antes = *sessao.largada();
    TEST_ASSERT_TRUE(sessao.moverLargada(sessao.fracaoDaLargada()));
    const PlanoLocal plano(antes.latitude, antes.longitude);
    TEST_ASSERT_TRUE(comprimento(plano.paraMetros(sessao.largada()->latitude,
                                                  sessao.largada()->longitude)) < 0.1);
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_mover_a_largada_recalcula_as_voltas);
    RUN_TEST(test_largada_funciona_em_qualquer_lugar_do_circuito);
    RUN_TEST(test_mover_a_largada_sem_circuito_nao_faz_nada);
    RUN_TEST(test_mover_no_meio_da_sessao_da_o_mesmo_que_mover_no_fim);
    RUN_TEST(test_avisa_o_circuito_uma_vez_e_conta_todas_as_voltas);
    RUN_TEST(test_sem_fechar_volta_nao_ha_cronometro);
    RUN_TEST(test_sabe_em_que_parte_do_circuito_a_largada_esta);
    return UNITY_END();
}
