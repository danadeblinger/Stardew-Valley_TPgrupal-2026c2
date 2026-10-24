#include "hitbox.h"

#include <stdexcept>

Hitbox::Hitbox(Posicion posicion, float ancho_hitbox, float alto_hitbox):
        posicion(posicion), ancho(ancho_hitbox), alto(alto_hitbox) {}

bool Hitbox::colisiona_con(const Hitbox& otra_hitbox) const {
    return posicion.get_x() < otra_hitbox.posicion.get_x() + otra_hitbox.ancho &&
           posicion.get_x() + ancho > otra_hitbox.posicion.get_x() &&
           posicion.get_y() < otra_hitbox.posicion.get_y() + otra_hitbox.alto &&
           posicion.get_y() + alto > otra_hitbox.posicion.get_y();
}

const Posicion& Hitbox::get_posicion() const { return posicion; }

float Hitbox::get_ancho() const { return ancho; }
float Hitbox::get_alto() const { return alto; }

void Hitbox::actualizar_posicion(const Posicion& nueva_posicion) { posicion = nueva_posicion; }
