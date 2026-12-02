#ifndef ACCION_DE_JUGADOR_H
#define ACCION_DE_JUGADOR_H

#include <cstdint>

#include "common/common_mensajes.h"

// Lo que viaja por la cola de acciones
struct AccionDeJugador {
    std::uint32_t id_jugador = 0;
    AccionCliente accion;
};

#endif
