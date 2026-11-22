#ifndef MUEBLE_SET_H
#define MUEBLE_SET_H

#include <cstdint>
#include <optional>

#include "interactuable.h"

// Mueble de una habitacion del centro comunitario. 
// Al clickearlo el jugador queda hablando con el para usar /agregar
class MuebleSet: public Interactuable {
private:
    IdSet id_set;

public:
    MuebleSet(uint32_t id, IdSet id_set, const Hitbox& hitbox);
    void interactuar(Jugador& jugador, ResultadoAccionCliente& resultado) override;
    std::optional<IdSet> get_set() const override;
};

#endif
