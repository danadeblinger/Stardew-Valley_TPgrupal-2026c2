#ifndef SEMILLA_H
#define SEMILLA_H

#include "objeto.h"


class Semilla: public Objeto {
public:
    // Su TipoObjeto es el cultivo resultante
    Semilla(TipoObjeto tipo_semilla, uint16_t precio_compra);

    bool puede_venderse() const override;
    bool puede_regalarse() const override;

    ~Semilla() override;
};

#endif
