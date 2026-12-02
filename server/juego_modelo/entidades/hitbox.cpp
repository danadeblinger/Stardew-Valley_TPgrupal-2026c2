#include "server/juego_modelo/entidades/hitbox.h"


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


Posicion Hitbox::posicion_mas_cercano_a(const Posicion& punto) const {
    float x = punto.get_x();
    float y = punto.get_y();

    if (x < posicion.get_x()) {
        x = posicion.get_x();
    } else if (x > posicion.get_x() + ancho) {
        x = posicion.get_x() + ancho;
    }

    if (y < posicion.get_y()) {
        y = posicion.get_y();
    } else if (y > posicion.get_y() + alto) {
        y = posicion.get_y() + alto;
    }

    return Posicion(x, y);
}
Posicion Hitbox::get_centro() const {
    return Posicion(posicion.get_x() + ancho / 2, posicion.get_y() + alto / 2);
}

float Hitbox::distancia_a(const Hitbox& otra_hb) const {
    Posicion otra_pos = otra_hb.posicion_mas_cercano_a(get_centro());
    Posicion esta_pos = posicion_mas_cercano_a(otra_pos);
    return esta_pos.distancia_hasta(otra_pos);
}

void Hitbox::actualizar_posicion(const Posicion& nueva_posicion) { posicion = nueva_posicion; }

bool Hitbox::contiene(const Posicion& punto) const {
    return punto.get_x() >= posicion.get_x() && punto.get_x() < posicion.get_x() + ancho &&
           punto.get_y() >= posicion.get_y() && punto.get_y() < posicion.get_y() + alto;
}
