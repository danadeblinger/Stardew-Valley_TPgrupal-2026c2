#include "entidad.h"

Entidad::Entidad(uint32_t id, Posicion posicion, float ancho_hitbox, float alto_hitbox,
                 float velocidad):
        id(id),
        hitbox(posicion, ancho_hitbox, alto_hitbox),
        velocidad(velocidad),
        direccion(Direccion::ABAJO),
        esta_moviendo(false) {}

uint32_t Entidad::get_id() const { return id; }

Posicion Entidad::get_posicion() const { return hitbox.get_posicion(); }

const Hitbox& Entidad::get_hitbox() const { return hitbox; }

bool Entidad::esta_moviendose() const { return esta_moviendo; }

void Entidad::iniciar_movimiento(Direccion direccion) {
    this->direccion = direccion;
    esta_moviendo = true;
}

void Entidad::detener_movimiento() { esta_moviendo = false; }

void Entidad::actualizar_posicion(const Posicion& nueva_posicion) {
    hitbox.actualizar_posicion(nueva_posicion);
}
