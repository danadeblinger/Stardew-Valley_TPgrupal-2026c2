#include "posicion.h"

#include <cmath>

Posicion::Posicion(float x, float y): x(x), y(y) {}

float Posicion::distancia_diagonal(float distancia) const { return distancia / std::sqrt(2.0f); }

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
        case ARRIBA_DERECHA:
            return Posicion(x + distancia_diagonal(distancia), y + distancia_diagonal(distancia));
        case ARRIBA_IZQUIERDA:
            return Posicion(x - distancia_diagonal(distancia), y + distancia_diagonal(distancia));
        case ABAJO_DERECHA:
            return Posicion(x + distancia_diagonal(distancia), y - distancia_diagonal(distancia));
        case ABAJO_IZQUIERDA:
            return Posicion(x - distancia_diagonal(distancia), y - distancia_diagonal(distancia));
        default:
            return Posicion(x, y);
    }
}

float Posicion::get_x() const { return x; }

float Posicion::get_y() const { return y; }
