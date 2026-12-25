// Testes do circuito novo: nome automático (tarefa 1.5, T14) e contorno
// suavizado do minimapa (tarefa 1.6, T13).

#include <unity.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>

#include "caminho_fechado.h"
#include "contorno.h"
#include "nome_de_circuito.h"
#include "sessao_ao_vivo.h"
#include "simulador_de_gps.h"

using namespace acceleracing;
using namespace simulador;

void setUp() {}
void tearDown() {}

// ---------- Ajudantes ----------

constexpr double GRAUS_POR_RADIANO = 180.0 / 3.14159265358979323846;

template <typename Ponto>
Caminho emMetros(const std::vector<Ponto>& pontos, const PlanoLocal& plano) {
    Caminho caminho;
    for (const Ponto& ponto : pontos) {
        caminho.push_back(plano.paraMetros(ponto.latitude, ponto.longitude));
    }
    return caminho;
}

// O bico mais fechado do desenho, em graus. Num desenho redondo é pequeno.
double maiorBico(const Caminho& pontos) {
    const std::size_t total = pontos.size();
    double maior = 0.0;
    for (std::size_t i = 0; i < total; ++i) {
        const PosicaoMetros chegando = pontos[i] - pontos[(i + total - 1) % total];
        const PosicaoMetros saindo = pontos[(i + 1) % total] - pontos[i];
        const double cosseno = produtoEscalar(chegando, saindo) /
                               (comprimento(chegando) * comprimento(saindo));
        maior = std::max(maior, std::acos(std::clamp(cosseno, -1.0, 1.0)) * GRAUS_POR_RADIANO);
    }
    return maior;
}

// Distância até a linha que liga os pontos, e não só até os pontos.
double distanciaAte(const CaminhoFechado& caminho, PosicaoMetros alvo) {
    return comprimento(caminho.em(caminho.metrosAte(alvo)) - alvo);
}

SessaoAoVivo correr(const Caminho& volta, const AjustesDoGps& ajustes = {}) {
    SessaoAoVivo sessao;
    for (const PontoGps& ponto : gravar(repetir(volta, 3), ajustes)) sessao.adicionar(ponto);
    return sessao;
}

// ---------- Nome (1.5) ----------

void test_primeiro_circuito_e_o_1() {
    TEST_ASSERT_EQUAL_STRING("Circuito 1", nomeDeCircuitoNovo({}).c_str());
}

void test_com_5_circuitos_vem_o_6_mesmo_renomeados() {
    const std::vector<std::string> cadastrados = {"Pista A", "Pista B", "Circuito 3", "Pista D",
                                                  "Pista E"};
    TEST_ASSERT_EQUAL_STRING("Circuito 6", nomeDeCircuitoNovo(cadastrados).c_str());
}

void test_nunca_repete_um_nome_que_ja_existe() {
    TEST_ASSERT_EQUAL_STRING("Circuito 4",
                             nomeDeCircuitoNovo({"Circuito 2", "Circuito 3"}).c_str());
}

// ---------- Contorno (1.6) ----------

void test_contorno_arredonda_os_cantos() {
    const SessaoAoVivo sessao = correr(quarteirao(100, 80));
    const PlanoLocal plano(sessao.tracado().front().latitude, sessao.tracado().front().longitude);

    TEST_ASSERT_TRUE(maiorBico(emMetros(sessao.tracado(), plano)) > 40.0);
    TEST_ASSERT_TRUE(maiorBico(emMetros(sessao.contorno(), plano)) < 25.0);
}

void test_contorno_fica_em_cima_do_tracado_e_fecha() {
    for (const Caminho& volta : {quarteirao(100, 80), kartodromo(), oito(80)}) {
        const SessaoAoVivo sessao = correr(volta);
        const PlanoLocal plano(sessao.tracado().front().latitude,
                               sessao.tracado().front().longitude);
        const Caminho real = emMetros(sessao.tracado(), plano);
        const Caminho contorno = emMetros(sessao.contorno(), plano);

        for (const PosicaoMetros ponto : contorno) {
            TEST_ASSERT_TRUE(distanciaAte(CaminhoFechado(real), ponto) < 3.0);
        }
        for (const PosicaoMetros ponto : real) {
            TEST_ASSERT_TRUE(distanciaAte(CaminhoFechado(contorno), ponto) < 3.0);
        }
        TEST_ASSERT_TRUE(comprimento(contorno.front() - contorno.back()) < 3.0);
    }
}

// Com o erro do GPS do celular, o fim da volta pode passar do começo dela.
void test_contorno_nao_dobra_na_emenda_com_gps_de_celular() {
    int corridas = 0;
    for (const Caminho& volta : {quarteirao(100, 80), kartodromo(), oito(80)}) {
        for (std::uint32_t semente = 1; semente <= 100; ++semente) {
            const SessaoAoVivo sessao = correr(volta, {1.0, 10.0, 3.0, 0.7, semente});
            if (sessao.contorno().empty()) continue;
            ++corridas;
            const PlanoLocal plano(sessao.tracado().front().latitude,
                                   sessao.tracado().front().longitude);
            TEST_ASSERT_TRUE(maiorBico(emMetros(sessao.contorno(), plano)) < 60.0);
        }
    }
    TEST_ASSERT_TRUE(corridas > 250);
}

void test_suavizar_nao_mexe_nos_pontos_reais() {  // T13
    const std::vector<PontoGps> gravados = gravar(repetir(kartodromo(), 3), {});
    SessaoAoVivo sessao;
    for (const PontoGps& ponto : gravados) sessao.adicionar(ponto);

    // Cada ponto do traçado é igualzinho a um que saiu do GPS, na mesma ordem.
    const std::vector<PontoGps>& tracado = sessao.tracado();
    TEST_ASSERT_FALSE(tracado.empty());
    auto gravado = std::find_if(gravados.begin(), gravados.end(), [&](const PontoGps& ponto) {
        return ponto.horaUtcMs == tracado.front().horaUtcMs;
    });
    for (const PontoGps& ponto : tracado) {
        TEST_ASSERT_TRUE(gravado != gravados.end());
        TEST_ASSERT_TRUE(ponto.horaUtcMs == gravado->horaUtcMs);
        TEST_ASSERT_TRUE(ponto.latitude == gravado->latitude);
        TEST_ASSERT_TRUE(ponto.longitude == gravado->longitude);
        ++gravado;
    }
}

void test_sem_volta_fechada_nao_ha_contorno() {
    TEST_ASSERT_TRUE(contornoSuavizado({}).empty());

    SessaoAoVivo sessao;
    for (const PontoGps& ponto : gravar({{0, 0}, {300, 0}}, {})) sessao.adicionar(ponto);
    TEST_ASSERT_TRUE(sessao.contorno().empty());
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_primeiro_circuito_e_o_1);
    RUN_TEST(test_com_5_circuitos_vem_o_6_mesmo_renomeados);
    RUN_TEST(test_nunca_repete_um_nome_que_ja_existe);
    RUN_TEST(test_contorno_arredonda_os_cantos);
    RUN_TEST(test_contorno_fica_em_cima_do_tracado_e_fecha);
    RUN_TEST(test_contorno_nao_dobra_na_emenda_com_gps_de_celular);
    RUN_TEST(test_suavizar_nao_mexe_nos_pontos_reais);
    RUN_TEST(test_sem_volta_fechada_nao_ha_contorno);
    return UNITY_END();
}
