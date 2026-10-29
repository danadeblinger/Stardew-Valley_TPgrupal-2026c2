#include "mineral.h"

Mineral::Mineral(TipoObjeto tipo, uint16_t precio_venta): Objeto(tipo, 0, precio_venta) {}

bool Mineral::puede_venderse() const { return true; }

bool Mineral::puede_regalarse() const { return true; }

Mineral::~Mineral() {}
