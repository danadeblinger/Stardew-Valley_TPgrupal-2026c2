#ifndef HITBOX_H
#define HITBOX_H

#include "common/posicion.h"

class Hitbox {
private:
    Posicion posicion;
    float ancho;
    float alto;

public:
    Hitbox(Posicion posicion, float ancho, float alto);

    float get_ancho() const;
    float get_alto() const;

    bool colisiona_con(const Hitbox& otra_hitbox) const;
    const Posicion& get_posicion() const;
    void actualizar_posicion(const Posicion& nueva_posicion);
};

#endif
