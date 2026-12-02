#ifndef MINERAL_H
#define MINERAL_H

#include "common/common_constantes.h"
#include "server/juego_modelo/utiles/configuracion_juego.h"

class Mineral {
private:
    ConfigMineral config;
    uint8_t golpes_actuales;

public:
    explicit Mineral(const ConfigMineral& config);

    void picar();
    bool esta_roto() const;
    TipoObjeto get_recurso() const;
    TipoObjeto get_tipo_roca() const;
    EstadoObjeto get_estado() const;
};

#endif
