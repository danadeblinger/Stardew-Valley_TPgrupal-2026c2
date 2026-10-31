#ifndef JUGADOR_H
#define JUGADOR_H

#include "common/common_dtos.h" 
#include "personaje.h"
#include "inventario.h"
class Jugador: public Personaje {
private:
    Inventario inventario;

public:
    Jugador(uint32_t id, Posicion posicion, float velocidad);

    Posicion mover(float delta_time) override;

    JugadorDTO get_jugador_dto() const;
    
    InventarioDTO get_inventario_dto() const;

};

#endif
