#ifndef RESULTADO_UNION_H
#define RESULTADO_UNION_H

#include <cstdint>
#include <functional>

#include "sala.h"

// Resultado de crear o unirse a una partida
struct ResultadoUnion {
    std::reference_wrapper<Sala> sala;
    std::uint32_t id_jugador;
};

#endif
