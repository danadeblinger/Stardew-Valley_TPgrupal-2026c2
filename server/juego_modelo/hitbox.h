#ifndef HITBOX_H
#define HITBOX_H

#include "common/posicion.h"

class Hitbox {
private:
    Posicion posicion;
    float ancho;
    float alto;

    Posicion posicion_mas_cercano_a(const Posicion& posicion) const;

public:
    Hitbox(Posicion posicion, float ancho, float alto);

    float get_ancho() const;
    float get_alto() const;
    const Posicion& get_posicion() const;
    Posicion get_centro() const;

    bool colisiona_con(const Hitbox& otra_hitbox) const;
    float distancia_a(const Hitbox& otra) const;
    void actualizar_posicion(const Posicion& nueva_posicion);
    bool contiene(const Posicion& punto) const;
};

#endif
