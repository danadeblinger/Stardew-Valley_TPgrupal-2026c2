#ifndef OBJETO_H
#define OBJETO_H

#include "common/common_constantes.h"

class Objeto {
protected:
    TipoObjeto tipo;
    uint16_t precio_compra;
    uint16_t precio_venta;

public:
    Objeto(TipoObjeto tipo, uint16_t precio_compra, uint16_t precio_venta);

    virtual bool puede_venderse() const = 0;
    virtual bool puede_regalarse() const = 0;

    TipoObjeto get_tipo() const;

    virtual ~Objeto();
};
#endif
