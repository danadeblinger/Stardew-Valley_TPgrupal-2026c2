#ifndef CLICKEABLE_H
#define CLICKEABLE_H
#include <cstdint>

#include "server/juego_modelo/resultado_accion_cliente.h"

class Jugador;

class Clickeable {
public:
    virtual void interactuar(uint32_t id, Jugador& jugador, ResultadoAccionCliente& resultado) = 0;
    virtual ~Clickeable() = default;
};

#endif
