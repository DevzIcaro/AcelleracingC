#include "contorno.h"

#include <cmath>
#include <cstddef>

#include "caminho_fechado.h"
#include "plano_local.h"

namespace acceleracing {
namespace {

constexpr double DISTANCIA_ENTRE_PONTOS_METROS = 2.0;
// Quanto mais passadas, mais redondo. Com 8, uma esquina de 90 graus é cortada
// em menos de 3 metros, o que quase não aparece no minimapa.
constexpr int PASSADAS = 8;
// Trecho final da volta em que o desenho é levado até o começo dela.
constexpr double TRECHO_DE_EMENDA_METROS = 40.0;

// Pelo erro do GPS, o fim da volta nunca cai exatamente no começo: pode parar
// antes ou passar um pouco, o que deixaria uma dobra no desenho. O final é
// puxado aos poucos, até os dois se encontrarem.
std::vector<PosicaoMetros> emendarPontas(std::vector<PosicaoMetros> pontos) {
    const PosicaoMetros falta = pontos.front() - pontos.back();
    double ateOFim = 0.0;
    for (std::size_t i = pontos.size() - 1; i > 0 && ateOFim < TRECHO_DE_EMENDA_METROS; --i) {
        const double tamanho = comprimento(pontos[i] - pontos[i - 1]);
        const double parte = 1.0 - ateOFim / TRECHO_DE_EMENDA_METROS;
        pontos[i].leste += falta.leste * parte;
        pontos[i].norte += falta.norte * parte;
        ateOFim += tamanho;
    }
    return pontos;
}

// Pontos na mesma distância um do outro. Sem isso, onde o kart andou devagar
// haveria mais pontos, e a suavização sairia diferente em cada trecho.
std::vector<PosicaoMetros> espacarPorIgual(const CaminhoFechado& caminho) {
    const auto quantidade =
        static_cast<std::size_t>(std::ceil(caminho.total() / DISTANCIA_ENTRE_PONTOS_METROS));
    std::vector<PosicaoMetros> pontos;
    pontos.reserve(quantidade);
    for (std::size_t i = 0; i < quantidade; ++i) {
        pontos.push_back(caminho.em(caminho.total() * static_cast<double>(i) /
                                    static_cast<double>(quantidade)));
    }
    return pontos;
}

// Puxa cada ponto pra perto dos dois vizinhos: isso arredonda os bicos.
std::vector<PosicaoMetros> suavizar(const std::vector<PosicaoMetros>& pontos) {
    const std::size_t total = pontos.size();
    std::vector<PosicaoMetros> suaves(total);
    for (std::size_t i = 0; i < total; ++i) {
        const PosicaoMetros antes = pontos[(i + total - 1) % total];
        const PosicaoMetros depois = pontos[(i + 1) % total];
        suaves[i] = {(antes.leste + 2.0 * pontos[i].leste + depois.leste) / 4.0,
                     (antes.norte + 2.0 * pontos[i].norte + depois.norte) / 4.0};
    }
    return suaves;
}

}  // namespace

std::vector<PosicaoGeografica> contornoSuavizado(const std::vector<PontoGps>& tracado) {
    if (tracado.empty()) return {};

    const PlanoLocal plano(tracado.front().latitude, tracado.front().longitude);
    const CaminhoFechado caminho(emendarPontas(tracadoEmMetros(plano, tracado)));
    std::vector<PosicaoMetros> pontos = espacarPorIgual(caminho);
    for (int i = 0; i < PASSADAS; ++i) pontos = suavizar(pontos);

    std::vector<PosicaoGeografica> contorno;
    contorno.reserve(pontos.size());
    for (const PosicaoMetros ponto : pontos) {
        contorno.push_back({plano.latitudeDe(ponto), plano.longitudeDe(ponto)});
    }
    return contorno;
}

}  // namespace acceleracing
