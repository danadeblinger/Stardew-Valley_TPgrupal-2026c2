#ifndef NIVEL_GENERADO_H
#define NIVEL_GENERADO_H

#include <vector>

#include "server/juego_modelo/mapas/estructura/spawns.h"

// Todo lo que hay que crear al empezar un nivel de la caverna
struct NivelGenerado {
    std::vector<SpawnEnemigo> enemigos;
    std::vector<SpawnTrampa> trampas;
    std::vector<SpawnCofre> cofres;
    std::vector<SpawnMineral> minerales;
};

#endif
