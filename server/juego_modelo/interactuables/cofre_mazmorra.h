#ifndef COFRE_MAZMORRA_H
#define COFRE_MAZMORRA_H

#include <cstdint>

#include "interactuable.h"

// Cofre con oro que se abre una sola vez
class CofreMazmorra: public Interactuable {
private:
    uint32_t oro;
    bool abierto;

public:
    CofreMazmorra(uint32_t id, const Hitbox& hitbox, uint32_t oro);
    void interactuar(Jugador& jugador, ResultadoAccionCliente& resultado) override;
    void actualizar(float delta_time, MundoMapa& mundo,
        ResultadoAccionCliente& resultado) override;
    void al_terminar_dia(ResultadoAccionCliente& resultado) override;
    bool debe_ser_eliminado() const override;
    EstadoObjeto get_estado() const override;
};

#endif
