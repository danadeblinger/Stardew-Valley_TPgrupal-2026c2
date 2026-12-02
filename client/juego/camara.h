#ifndef CAMARA_H
#define CAMARA_H

#include <cstdint>
#include <vector>

#include <SDL2pp/SDL2pp.hh>

#include "common/common_dtos.h"

class Camara {
private:
    int calcular_eje(int centro_jugador, int tamanio_ventana, int tamanio_mundo) const;

public:
    Camara() = default;
    SDL2pp::Point calcular_offset(const SDL2pp::Point& tamanio_ventana,
                                  const SDL2pp::Point& tamanio_mundo,
                                  const std::vector<JugadorDTO>& jugadores,
                                  std::uint32_t id_jugador_local) const;
};

#endif
