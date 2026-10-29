#ifndef HERRAMIENTA_H
#define HERRAMIENTA_H

#include "objeto.h"

class Herramienta: public Objeto {
public:
    Herramienta(TipoObjeto tipo, uint16_t precio_compra, uint16_t precio_venta);

    bool puede_venderse() const override;
    bool puede_regalarse() const override;

    ~Herramienta() override;
};

#endif;
