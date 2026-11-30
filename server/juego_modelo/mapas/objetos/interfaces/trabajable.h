#ifndef TRABAJABLE_H
#define TRABAJABLE_H
#include <cstdint>
#include "server/juego_modelo/resultado_accion_cliente.h"

class Jugador; 

class Trabajable {
public:
    virtual bool responde_a(uint32_t id, TipoObjeto herramienta) const = 0;
    virtual bool trabajar(uint32_t id, TipoObjeto herramienta, Jugador& jugador,
                                     ResultadoAccionCliente& resultado) = 0;
    virtual ~Trabajable() = default;
};

#endif