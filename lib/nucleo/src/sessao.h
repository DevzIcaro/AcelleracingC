// Os dados que o piloto escolhe antes de correr (tarefa 1.1).
// A ordem das escolhas (T11) entra na tarefa 1.8.

#pragma once

#include <array>
#include <cstddef>
#include <optional>
#include <string>

namespace acceleracing {

// Opções de clima (T19). O piloto escolhe uma só.
enum class Clima {
    Ensolarado,
    Nublado,
    Chuva,
    PistaSeca,
    PistaMolhada,
};

// Cantos do kart, com ID fixo (T17).
enum class Canto : std::size_t {
    SuperiorEsquerdo = 0,
    SuperiorDireito = 1,
    InferiorEsquerdo = 2,
    InferiorDireito = 3,
};

constexpr std::size_t QUANTIDADE_DE_CANTOS = 4;

// Guarda o código do pneu que está em cada canto.
// É opcional (T17): canto sem pneu informado fica vazio.
class PneusPorCanto {
public:
    void informar(Canto canto, const std::string& codigoDoPneu) {
        codigos_[indice(canto)] = codigoDoPneu;
    }

    const std::optional<std::string>& em(Canto canto) const {
        return codigos_[indice(canto)];
    }

private:
    static std::size_t indice(Canto canto) {
        return static_cast<std::size_t>(canto);
    }

    std::array<std::optional<std::string>, QUANTIDADE_DE_CANTOS> codigos_;
};

struct Sessao {
    std::string piloto;
    std::string circuito;

    // Vazio até o piloto escolher, pra nunca gravar um clima que ele não informou.
    std::optional<Clima> clima;

    std::string tipoDeKart;
    std::string tipoDePneu;
    PneusPorCanto pneusPorCanto;
};

}  // namespace acceleracing
