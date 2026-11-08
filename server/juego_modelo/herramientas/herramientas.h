#ifndef HERRAMIENTAS_H
#define HERRAMIENTAS_H

#include "herramienta.h"

class Espada: public Herramienta {
public:
    bool usar(Jugador& jugador, const Hitbox& zona, MundoMapa& mundo,
              ResultadoAccionCliente& resultado) const override;
    AccionAnimada accion() const override;
};

class Regadera: public Herramienta {
public:
    bool usar(Jugador& jugador, const Hitbox& zona, MundoMapa& mundo,
              ResultadoAccionCliente& resultado) const override;
    AccionAnimada accion() const override;
};

class Pico: public Herramienta {
public:
    bool usar(Jugador& jugador, const Hitbox& zona, MundoMapa& mundo,
              ResultadoAccionCliente& resultado) const override;
    AccionAnimada accion() const override;
};

class Pala: public Herramienta {
public:
    bool usar(Jugador& jugador, const Hitbox& zona, MundoMapa& mundo,
              ResultadoAccionCliente& resultado) const override;

    AccionAnimada accion() const override;
};

#endif
