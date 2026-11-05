#ifndef RESULTADO_UNION_H
#define RESULTADO_UNION_H

#include <cstdint>

#include "sala.h"

// Resultado de crear o unirse a una partida
struct ResultadoUnion {
    Sala& sala;
    std::uint32_t id_jugador;
};

#endif
