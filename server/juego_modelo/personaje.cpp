#include "personaje.h"

Personaje::Personaje(uint32_t id, Posicion posicion, float ancho_hitbox, float alto_hitbox,
                 float velocidad):
        id(id),
        hitbox(posicion, ancho_hitbox, alto_hitbox),
        velocidad(velocidad),
        direccion(Direccion::ABAJO),
        esta_moviendo(false) {}

uint32_t Personaje::get_id() const { return id; }


const Hitbox& Personaje::get_hitbox() const { return hitbox; }

bool Personaje::esta_moviendose() const { return esta_moviendo; }

void Personaje::iniciar_movimiento(Direccion direccion) {
    this->direccion = direccion;
    esta_moviendo = true;
}

const std::string& Personaje::get_mapa() const { return mapa_actual; }

void Personaje::set_mapa(const std::string& nombre_mapa) { mapa_actual = nombre_mapa; }

void Personaje::detener_movimiento() { esta_moviendo = false; }

void Personaje::actualizar_posicion(const Posicion& nueva_posicion) {
    hitbox.actualizar_posicion(nueva_posicion);
}
