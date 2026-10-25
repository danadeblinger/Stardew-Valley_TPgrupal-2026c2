#ifndef JUGADOR_H
#define JUGADOR_H

#include "common/common_dtos.h"

#include "entidad.h"

class Jugador: public Entidad {
public:
    Jugador(uint32_t id, Posicion posicion, float velocidad);

    Posicion mover(float delta_time) override;

    JugadorDTO get_jugador_dto() const;
};

#endif
