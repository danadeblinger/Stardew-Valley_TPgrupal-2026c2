#include "jugador.h"

Jugador::Jugador(uint32_t id, Posicion posicion, float velocidad,  const std::string& nombre):
        Personaje(id, posicion, 20, 20, velocidad), nombre(nombre),oro(0), inventario(9,50){
    inventario.guardar(TipoObjeto::PICO, Calidad::BASE, 1);
    inventario.guardar(TipoObjeto::REGADERA, Calidad::BASE, 1);
    inventario.guardar(TipoObjeto::PALA, Calidad::BASE, 1);
    inventario.guardar(TipoObjeto::ESPADA, Calidad::BASE, 1);
}

const std::string& Jugador::get_nombre() const { return nombre; }

uint32_t Jugador::get_oro() const { return oro; }


Posicion Jugador::mover(float delta_time) {
    Posicion posicion_actual = hitbox.get_posicion();

    float distancia = velocidad * delta_time;

    return posicion_actual.desplazar_a(direccion, distancia);
}

bool Jugador::retirar_objeto(uint8_t casillero, uint8_t cantidad, Casillero& casillero_a_retirar) {
    return inventario.retirar(casillero, cantidad, casillero_a_retirar);
}

bool Jugador::guardar_objeto(TipoObjeto objeto, Calidad calidad, uint8_t cantidad) {
    return inventario.guardar(objeto, calidad, cantidad);
}

bool Jugador::tiene_lugar_para_objeto(TipoObjeto objeto, Calidad calidad, uint8_t cantidad) const {
    return inventario.hay_lugar_para(objeto, calidad, cantidad);
}

JugadorDTO Jugador::get_jugador_dto() const {
    Posicion pos = hitbox.get_posicion();
    return JugadorDTO{id, pos.get_x(), pos.get_y(), direccion, esta_moviendo};
}

InventarioDTO Jugador::get_inventario_dto() const { return inventario.get_dto(); }

