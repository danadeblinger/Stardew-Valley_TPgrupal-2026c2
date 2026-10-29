#ifndef PRODUCTO_GRANJA_H
#define PRODUCTO_GRANJA_H

#include "objeto.h"

enum CalidadProducto {
    BASE,       // 1x
    BUENO,      // 1,25x
    EXCELENTE,  // 2x
    INCREIBLE,  // 4x
    PERFECTA    // 8x
};

// Representa las cosechas y los productos animal (leche y huevos)
// En el caso de los productos animal, su calidad de producto es siempre BASE
class ProductoGranja: public Objeto {
private:
    CalidadProducto calidad;

    uint16_t calcular_precio_venta(uint16_t precio_base, CalidadProducto calidad);

public:
    ProductoGranja(TipoObjeto tipo, uint16_t precio_base,
                   CalidadProducto calidad = CalidadProducto::BASE);

    bool puede_venderse() const override;
    bool puede_regalarse() const override;

    CalidadProducto get_calidad() const;

    ~ProductoGranja() override;
};
#endif
