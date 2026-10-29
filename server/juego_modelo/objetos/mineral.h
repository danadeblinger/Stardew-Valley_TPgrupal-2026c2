#ifndef MINERAL_H
#define MINERAL_H

#include "objeto.h"

class Mineral: public Objeto {
public:
    Mineral(TipoObjeto tipo, uint16_t precio_venta);

    bool puede_venderse() const override;
    bool puede_regalarse() const override;

    ~Mineral() override;
};

#endif
