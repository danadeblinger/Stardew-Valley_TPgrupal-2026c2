#ifndef DECORACION_H
#define DECORACION_H

#include "objeto.h"

class Decoracion: public Objeto {
private:
    bool colocada;

public:
    Decoracion(TipoObjeto tipo, uint16_t precio_compra);

    bool puede_venderse() const override;
    bool puede_regalarse() const override;

    bool esta_colocada() const;
    void colocar();
    void descolocar();

    ~Decoracion() override;
};

#endif
