#include "posicion.h"

#include <cmath>
#include <stdexcept>

Posicion::Posicion(float x, float y): x(x), y(y) {}

Posicion Posicion::trasladar(Direccion direccion, float distancia) const {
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
            throw std::invalid_argument("Direccion desconocida");
    }
}

float Posicion::get_x() const { return x; }

float Posicion::get_y() const { return y; }

Posicion Posicion::avanzar_hacia(const Posicion& destino, float paso) const {
    float dx = destino.x - x;
    float dy = destino.y - y;
    float distancia_total = std::hypot(dx, dy);

    if (distancia_total <= paso || distancia_total == 0) {
        return destino;  // Si estamos muy cerca, saltamos directo al destino
    }

    float nuevo_x = x + (dx / distancia_total) * paso;
    float nuevo_y = y + (dy / distancia_total) * paso;
    return Posicion(nuevo_x, nuevo_y);
}

Direccion Posicion::calcular_direccion_hacia(const Posicion& destino) const {
    float dx = destino.x - x;
    float dy = destino.y - y;

    if (std::abs(dx) > std::abs(dy)) {
        return (dx > 0) ? Direccion::DERECHA : Direccion::IZQUIERDA;
    } else {
        return (dy > 0) ? Direccion::ABAJO : Direccion::ARRIBA;
    }
}

float Posicion::distancia_hasta(const Posicion& otra_pos) const {
    return std::hypot(otra_pos.x - x, otra_pos.y - y);
}

Vector2D Posicion::vector_hacia(const Posicion& destino) const {
    float dx = destino.x - x;
    float dy = destino.y - y;
    float largo = std::hypot(dx, dy);
    if (largo == 0)
        return Vector2D{0, 0};

    return Vector2D{dx / largo, dy / largo};
}
