#ifndef HERRAMIENTA_H
#define HERRAMIENTA_H

#include "server/juego_modelo/resultado_accion_cliente.h"

class Jugador;
class MundoMapa;
class Hitbox;

class Herramienta {
public:
    // true si tuvo efecto (recién ahí se gasta energía y se reinicia el cooldown)
    virtual bool usar(Jugador& jugador, const Hitbox& zona, MundoMapa& mundo,
                      ResultadoAccionCliente& resultado) const = 0;

    virtual AccionAnimada accion() const = 0;
    virtual ~Herramienta() = default;
};

#endif
