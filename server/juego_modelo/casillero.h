#ifndef CASILLERO_H
#define CASILLERO_H

#include <cstdint>

#include "common/common_constantes.h"

struct Casillero {
    TipoObjeto objeto = TipoObjeto::NINGUNO;
    Calidad calidad = Calidad::BASE;
    uint8_t cantidad = 0;

    bool esta_vacio() const { return cantidad == 0; }
};

#endif
