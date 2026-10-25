#include "jugador.h"

Jugador::Jugador(uint32_t id, Posicion posicion, float velocidad):
        Entidad(id, posicion, 20, 20, velocidad) {}


Posicion Jugador::mover(float delta_time) {
    Posicion posicion_actual = hitbox.get_posicion();

    float distancia = velocidad * delta_time;

    return posicion_actual.desplazar_a(direccion, distancia);
}

JugadorDTO Jugador::get_jugador_dto() const {
    Posicion pos = hitbox.get_posicion();
    return JugadorDTO{id, pos.get_x(), pos.get_y()};
}
