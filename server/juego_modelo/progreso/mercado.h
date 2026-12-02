#ifndef MERCADO_H
#define MERCADO_H

#include <cstdint>

#include "common/common_constantes.h"

// Porcentajes que se aplican a los precios de los comerciantes
struct Mercado {
    std::uint32_t porcentaje_compra = PORCENTAJE_PRECIO_NORMAL;
    std::uint32_t porcentaje_venta = PORCENTAJE_PRECIO_NORMAL;
};

#endif
