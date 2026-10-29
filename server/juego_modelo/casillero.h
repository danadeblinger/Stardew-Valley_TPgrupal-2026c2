#ifndef CASILLERO_H
#define CASILLERO_H

#include <memory>

#include "objeto.h"

struct Casillero {
    std::unique_ptr<Objeto> objeto = nullptr;
    uint8_t cantidad = 0;

    bool esta_vacio() const { return objeto == nullptr && cantidad == 0; }
};

#endif
