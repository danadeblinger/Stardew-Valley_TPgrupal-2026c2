#include "herramienta.h"

Herramienta::Herramienta(TipoObjeto tipo, uint16_t precio_compra, uint16_t precio_venta):
        Objeto(tipo, precio_compra, precio_venta) {}

bool Herramienta::puede_venderse() const { return false; }

bool Herramienta::puede_regalarse() const { return false; }

Herramienta::~Herramienta() {}
