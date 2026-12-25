// Testes da tarefa 1.2: hora em UTC virando hora local (T28).
// Os valores em milissegundos foram calculados fora do projeto, com Python.

#include <unity.h>

#include "horario.h"

using namespace acceleracing;

void setUp() {}
void tearDown() {}

static void conferir(const DataHora& esperada, const DataHora& obtida) {
    TEST_ASSERT_EQUAL_INT_MESSAGE(esperada.ano, obtida.ano, "ano");
    TEST_ASSERT_EQUAL_INT_MESSAGE(esperada.mes, obtida.mes, "mes");
    TEST_ASSERT_EQUAL_INT_MESSAGE(esperada.dia, obtida.dia, "dia");
    TEST_ASSERT_EQUAL_INT_MESSAGE(esperada.hora, obtida.hora, "hora");
    TEST_ASSERT_EQUAL_INT_MESSAGE(esperada.minuto, obtida.minuto, "minuto");
    TEST_ASSERT_EQUAL_INT_MESSAGE(esperada.segundo, obtida.segundo, "segundo");
    TEST_ASSERT_EQUAL_INT_MESSAGE(esperada.milissegundo, obtida.milissegundo, "ms");
}

// 15/12/2026 17:30:05.123 em UTC
constexpr std::int64_t TARDE_UTC = 1797355805123;

void test_padrao_e_brasilia() {
    conferir({2026, 12, 15, 14, 30, 5, 123}, converterUtcParaLocal(TARDE_UTC));
}

void test_fuso_de_manaus() {
    const Fuso manaus{-4 * 60};
    conferir({2026, 12, 15, 13, 30, 5, 123}, converterUtcParaLocal(TARDE_UTC, manaus));
}

void test_fuso_zero_devolve_o_proprio_utc() {
    conferir({2026, 12, 15, 17, 30, 5, 123}, converterUtcParaLocal(TARDE_UTC, Fuso{0}));
}

void test_virada_do_ano() {
    // 01/01/2027 02:00 em UTC ainda é 31/12/2026 em Brasília.
    conferir({2026, 12, 31, 23, 0, 0, 0}, converterUtcParaLocal(1798768800000));
}

void test_29_de_fevereiro_em_ano_bissexto() {
    // 01/03/2028 02:59:59 em UTC ainda é 29/02/2028 em Brasília.
    conferir({2028, 2, 29, 23, 59, 59, 0}, converterUtcParaLocal(1835492399000));
}

void test_fuso_quebrado_passando_da_meia_noite() {
    // 15/12/2026 20:00 em UTC, na Índia (+5h30), já é dia 16.
    const Fuso india{5 * 60 + 30};
    conferir({2026, 12, 16, 1, 30, 0, 0}, converterUtcParaLocal(1797364800000, india));
}

void test_hora_antes_de_1970() {
    // O instante zero, em Brasília, é 31/12/1969 21:00.
    conferir({1969, 12, 31, 21, 0, 0, 0}, converterUtcParaLocal(0));
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_padrao_e_brasilia);
    RUN_TEST(test_fuso_de_manaus);
    RUN_TEST(test_fuso_zero_devolve_o_proprio_utc);
    RUN_TEST(test_virada_do_ano);
    RUN_TEST(test_29_de_fevereiro_em_ano_bissexto);
    RUN_TEST(test_fuso_quebrado_passando_da_meia_noite);
    RUN_TEST(test_hora_antes_de_1970);
    return UNITY_END();
}
