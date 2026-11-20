#ifndef TILE_H
#define TILE_H

#include <cstdint>

struct Tile {
    uint32_t id_suelo = 0;
    uint32_t id_suelo_detalles = 0;
    uint32_t id_decoracion = 0;
    uint32_t id_techos = 0;

    bool colision = false;
    bool plantable = false;
    bool colisiona_animal = false;
    uint32_t tile_al_cavar = 0;
};

#endif