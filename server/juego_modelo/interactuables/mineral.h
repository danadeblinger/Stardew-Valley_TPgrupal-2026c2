#ifndef MINERAL_H
#define MINERAL_H



#include <cstdint>

#include "common/common_constantes.h"

class Mineral {
private:
    TipoObjeto recurso;
    uint8_t golpes_actuales;
    uint8_t golpes_totales;

    static uint8_t golpes_necesarios(TipoObjeto recurso);

public:
    explicit Mineral(TipoObjeto recurso);

    void picar();
    bool esta_roto() const;
    TipoObjeto get_recurso() const;
    TipoObjeto get_tipo_roca() const;
    EstadoObjeto get_estado() const;
};

#endif

