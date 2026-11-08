#ifndef MINERAL_H
#define MINERAL_H

#include "common/common_constantes.h"

#include "interactuable.h"

class Mineral: public Interactuable {
private:
    TipoObjeto tipo_recurso;
    uint8_t golpes_actuales;
    uint8_t golpes_totales;
    bool recolectado;
    bool listo_para_recolectar;

public:
    Mineral(uint32_t id, const Hitbox& hitbox, TipoObjeto tipo_recurso, uint8_t golpes_totales);

    void interactuar(Jugador& jugador, ResultadoAccionCliente& resultado) override;

    bool picar(Jugador& jugador, ResultadoAccionCliente& resultado);

    void al_terminar_dia(ResultadoAccionCliente&) override { return; }

    void actualizar(float, MundoMapa&, ResultadoAccionCliente&) override { return; }

    bool debe_ser_eliminado() const override { return recolectado; }

    EstadoObjeto get_estado() const;
};

#endif
