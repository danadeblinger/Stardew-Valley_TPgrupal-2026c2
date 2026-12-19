#ifndef MUNDO_H
#define MUNDO_H

#include <array>
#include <string>

#include "definiciones_de_mapa.h"

// Un mundo es lo que el jugador elige al crear una partida: la granja, el interior de la cabaña,
// el pueblo, el centro comunitario y la caverna. Se guarda como una carpeta con un .toml por mapa
struct Mundo {
    std::string nombre;
    std::array<Mapa, CANTIDAD_MAPAS_MUNDO> mapas;
};

#endif
