#ifndef MINERAL_H
#define MINERAL_H

#include "common/common_constantes.h"

#include "interactuable.h"

class Mineral: public Interactuable {
private:
    uint8_t golpes_actuales;
    uint8_t golpes_totales;
    bool roto;

public:
    Mineral(uint32_t id, const Hitbox& hitbox, TipoObjeto tipo_recurso, uint8_t golpes_totales);

    void interactuar(Jugador& jugador, ResultadoAccionCliente& resultado) override;

    bool picar(Jugador& jugador, ResultadoAccionCliente& resultado) override;

    bool debe_ser_eliminado() const override;

    bool responde_a_herramienta(TipoObjeto herramienta) const override;

    EstadoObjeto get_estado() const override;
};

#endif
