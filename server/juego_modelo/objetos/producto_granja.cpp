#include "producto_granja.h"


ProductoGranja::ProductoGranja(TipoObjeto tipo, uint16_t precio_base, CalidadProducto calidad):
        Objeto(tipo, 0, 0), calidad(calidad) {

    // Los productos de granja no se compran en el mercado (precio_compra = 0).
    this->precio_venta = calcular_precio_venta(precio_base, calidad);
}

uint16_t ProductoGranja::calcular_precio_venta(uint16_t precio_base, CalidadProducto calidad) {
    switch (calidad) {
        case CalidadProducto::BASE:
            return precio_base;
        case CalidadProducto::BUENO:
            return static_cast<uint16_t>(precio_base * 1.25);
        case CalidadProducto::EXCELENTE:
            return precio_base * 2;
        case CalidadProducto::INCREIBLE:
            return precio_base * 4;
        case CalidadProducto::PERFECTA:
            return precio_base * 8;
    }
    return precio_base;
}

bool ProductoGranja::puede_venderse() const { return true; }

bool ProductoGranja::puede_regalarse() const { return true; }

CalidadProducto ProductoGranja::get_calidad() const { return calidad; }

ProductoGranja::~ProductoGranja() {}
