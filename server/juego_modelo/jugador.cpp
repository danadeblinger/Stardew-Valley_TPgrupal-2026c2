#include "jugador.h"

Jugador::Jugador(uint32_t id, Posicion posicion, float velocidad):
        Personaje(id, posicion, 20, 20, velocidad), inventario(9,50){
    inventario.guardar(TipoObjeto::PICO, Calidad::BASE, 1);
    inventario.guardar(TipoObjeto::REGADERA, Calidad::BASE, 1);
    inventario.guardar(TipoObjeto::PALA, Calidad::BASE, 1);
    inventario.guardar(TipoObjeto::ESPADA, Calidad::BASE, 1);
}


Posicion Jugador::mover(float delta_time) {
    Posicion posicion_actual = hitbox.get_posicion();

    float distancia = velocidad * delta_time;

    return posicion_actual.desplazar_a(direccion, distancia);
}

JugadorDTO Jugador::get_jugador_dto() const {
    Posicion pos = hitbox.get_posicion();
    return JugadorDTO{id, pos.get_x(), pos.get_y(), direccion, esta_moviendo};
}

InventarioDTO Jugador::get_inventario_dto() const { return inventario.get_dto(); }

