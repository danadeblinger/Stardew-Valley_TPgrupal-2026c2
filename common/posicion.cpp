#include "posicion.h"
#include <cmath>

Posicion::Posicion(float x, float y): x(x), y(y) {}


Posicion Posicion::desplazar_a(Direccion direccion, float distancia) const {
    switch (direccion) {
        case Direccion::ARRIBA:
            return Posicion(x, y - distancia);
        case Direccion::ABAJO:
            return Posicion(x, y + distancia);
        case Direccion::DERECHA:
            return Posicion(x + distancia, y);
        case Direccion::IZQUIERDA:
            return Posicion(x - distancia, y);
        default:
            return Posicion(x, y);
    }
}

float Posicion::get_x() const { return x; }

float Posicion::get_y() const { return y; }

float Posicion::distancia_a(const Posicion& otra_pos) const {
    return std::max(std::abs(x - otra_pos.x), std::abs(y - otra_pos.y));
}


Posicion::~Posicion() {}
