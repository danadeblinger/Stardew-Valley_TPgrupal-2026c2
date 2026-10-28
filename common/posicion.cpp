#include "posicion.h"


Posicion::Posicion(float x, float y): x(x), y(y) {}


Posicion Posicion::desplazar_a(Direccion direccion, float distancia) const {
    switch (direccion) {
        case ARRIBA:
            return Posicion(x, y + distancia);
        case ABAJO:
            return Posicion(x, y - distancia);
        case DERECHA:
            return Posicion(x + distancia, y);
        case IZQUIERDA:
            return Posicion(x - distancia, y);
        default:
            return Posicion(x, y);
    }
}

float Posicion::get_x() const { return x; }

float Posicion::get_y() const { return y; }

Posicion::~Posicion() {}
