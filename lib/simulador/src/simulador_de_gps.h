// Gera pontos de GPS de mentira pros testes. NÃO entra no sistema final.
//
// O caminho é uma lista de cantos, em metros. O simulador anda por ele em
// velocidade constante e pode somar o erro do GPS. O erro real é mais
// bagunçado que este, por isso a gravação real (tarefa 0.5) dá a palavra final.

#pragma once

#include <cstdint>
#include <vector>

#include "plano_local.h"
#include "ponto_gps.h"

namespace simulador {

using Caminho = std::vector<acceleracing::PosicaoMetros>;

struct AjustesDoGps {
    double leiturasPorSegundo = 10.0;
    double velocidadeMetrosPorSegundo = 15.0;
    // Erro que muda devagar: o GPS inteiro "escorrega" pro lado.
    double derivaMetros = 0.0;
    // Tremor de uma leitura pra outra.
    double tremorMetros = 0.0;
    std::uint32_t semente = 1;
};

double comprimentoDoCaminho(const Caminho& caminho);

// Repete um circuito fechado (que termina no primeiro canto) várias vezes.
Caminho repetir(const Caminho& volta, int vezes);
Caminho inverter(Caminho caminho);

// O mesmo circuito fechado, começando em outro lugar dele (fração de 0 a 1).
Caminho comecarEm(const Caminho& volta, double fracao);

// Circuitos prontos. Todos terminam onde começam.
Caminho quarteirao(double largura, double altura);
Caminho oito(double raio);
// Traçado com curvas e uma ida e volta com retas vizinhas.
Caminho kartodromo();

std::vector<acceleracing::PontoGps> gravar(const Caminho& caminho,
                                           const AjustesDoGps& ajustes);
// Uma volta pra cada velocidade da lista (a velocidade dos ajustes é ignorada).
std::vector<acceleracing::PontoGps> gravarVoltas(const Caminho& volta,
                                                 const std::vector<double>& velocidades,
                                                 const AjustesDoGps& ajustes);
std::vector<acceleracing::PontoGps> gravarParado(double segundos,
                                                 const AjustesDoGps& ajustes);

}  // namespace simulador
