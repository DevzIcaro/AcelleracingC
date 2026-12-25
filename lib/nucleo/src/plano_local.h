// Transforma latitude e longitude em metros, num plano em volta de um ponto.
// Num circuito (poucos km) a Terra pode ser tratada como plana, e a conta em
// metros fica bem mais simples que em graus.

#pragma once

#include <cmath>

namespace acceleracing {

struct PosicaoMetros {
    double leste = 0.0;
    double norte = 0.0;
};

inline PosicaoMetros operator-(PosicaoMetros a, PosicaoMetros b) {
    return {a.leste - b.leste, a.norte - b.norte};
}

inline double produtoEscalar(PosicaoMetros a, PosicaoMetros b) {
    return a.leste * b.leste + a.norte * b.norte;
}

inline double comprimento(PosicaoMetros v) {
    return std::hypot(v.leste, v.norte);
}

class PlanoLocal {
public:
    PlanoLocal(double latitudeOrigem, double longitudeOrigem)
        : latitudeOrigem_(latitudeOrigem),
          longitudeOrigem_(longitudeOrigem),
          // Um grau de longitude encolhe conforme se afasta do equador.
          metrosPorGrauDeLongitude_(METROS_POR_GRAU *
                                    std::cos(latitudeOrigem * RADIANOS_POR_GRAU)) {}

    PosicaoMetros paraMetros(double latitude, double longitude) const {
        return {(longitude - longitudeOrigem_) * metrosPorGrauDeLongitude_,
                (latitude - latitudeOrigem_) * METROS_POR_GRAU};
    }

    // Caminho de volta: de metros pra latitude e longitude.
    double latitudeDe(PosicaoMetros posicao) const {
        return latitudeOrigem_ + posicao.norte / METROS_POR_GRAU;
    }
    double longitudeDe(PosicaoMetros posicao) const {
        return longitudeOrigem_ + posicao.leste / metrosPorGrauDeLongitude_;
    }

private:
    static constexpr double RADIANOS_POR_GRAU = 3.14159265358979323846 / 180.0;
    static constexpr double RAIO_DA_TERRA_METROS = 6371008.8;
    static constexpr double METROS_POR_GRAU = RAIO_DA_TERRA_METROS * RADIANOS_POR_GRAU;

    double latitudeOrigem_;
    double longitudeOrigem_;
    double metrosPorGrauDeLongitude_;
};

}  // namespace acceleracing
