#ifndef POSICION_H
#define POSICION_H

#include "common_direccion.h"

struct Vector2D {
    float x;
    float y;
};
class Posicion {
private:
    float x;
    float y;

public:
    Posicion(float x, float y);

    float get_x() const;
    float get_y() const;

    Posicion trasladar(Direccion direccion, float distancia) const;

    Posicion avanzar_hacia(const Posicion& destino, float paso) const;
    Direccion calcular_direccion_hacia(const Posicion& destino) const;
    float distancia_hasta(const Posicion& otra_pos) const;
    Vector2D vector_hacia(const Posicion& destino) const;
    ~Posicion();
};

#endif
