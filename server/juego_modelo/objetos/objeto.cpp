#include "objeto.h"

Objeto::Objeto(TipoObjeto tipo, uint16_t precio_compra, uint16_t precio_venta):
        tipo(tipo), precio_compra(precio_compra), precio_venta(precio_venta) {}

TipoObjeto Objeto::get_tipo() const { return tipo; }
