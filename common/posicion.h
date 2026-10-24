#ifndef POSICION_H
#define POSICION_H
#include "common_comandos.h"

class Posicion {
private:
    float x;
    float y;

    float distancia_diagonal(float distancia) const;

public:
    Posicion(float x, float y);

    Posicion desplazar_a(Direccion direccion, float distancia) const;
    float get_x() const;
    float get_y() const;
};

#endif
