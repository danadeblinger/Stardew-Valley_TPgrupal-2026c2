#ifndef POSICION_H
#define POSICION_H
#include "common_direccion.h"

class Posicion {
private:
    float x;
    float y;

public:
    Posicion(float x, float y);

    Posicion desplazar_a(Direccion direccion, float distancia) const;
    float get_x() const;
    float get_y() const;

    float distancia_a(const Posicion& otra_pos) const;

    ~Posicion();
};

#endif
