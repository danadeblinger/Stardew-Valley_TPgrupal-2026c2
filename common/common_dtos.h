#ifndef COMMON_DTOS_H
#define COMMON_DTOS_H

#include <cstdint>
#include <vector>

#include "common_constantes.h"
struct JugadorDTO {
    uint32_t id;
    float x;
    float y;
};

struct EnemigoDTO {
    uint32_t id;
    float x;
    float y;
};

struct ItemDTO {
    uint32_t id;
    Objeto tipo;
    float x;
    float y;
};

struct JuegoSnapshot {
    std::vector<JugadorDTO> jugadores;
    std::vector<EnemigoDTO> enemigos;
    std::vector<ItemDTO> items;
};

#endif
