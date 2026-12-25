// Teste de exemplo da tarefa 0.3.
// Só prova que o ambiente "native" compila e roda testes com o Unity.
// Os testes de verdade começam na etapa 1 (núcleo).

#include <unity.h>

// O Unity chama estas duas funções antes e depois de cada teste.
// Ficam vazias porque este teste não precisa preparar nada.
void setUp() {}
void tearDown() {}

void test_ambiente_soma_basica() {
    TEST_ASSERT_EQUAL_INT(4, 2 + 2);
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_ambiente_soma_basica);
    return UNITY_END();
}
