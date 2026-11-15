#include "interactuable.h"

Interactuable::Interactuable(uint32_t id, TipoInteractuable tipo, TipoObjeto subtipo,
                             bool bloquea_paso, Hitbox hitbox):
        id(id), tipo(tipo), subtipo(subtipo), bloquea_paso(bloquea_paso), hitbox(hitbox) {}

uint32_t Interactuable::get_id() const { return id; }

TipoInteractuable Interactuable::get_tipo() const { return tipo; }

TipoObjeto Interactuable::get_subtipo() const { return subtipo; }

bool Interactuable::bloquea() const { return bloquea_paso; }

const Hitbox& Interactuable::get_hitbox() const { return hitbox; }

EstadoObjeto Interactuable::get_estado() const { return EstadoObjeto::ETAPA_0; }

void Interactuable::actualizar(float, MundoMapa&, ResultadoAccionCliente&) {}

void Interactuable::al_terminar_dia(ResultadoAccionCliente&) {}

bool Interactuable::debe_ser_eliminado() const { return false; }

bool Interactuable::regar(Jugador&, ResultadoAccionCliente&) { return false; }

bool Interactuable::picar(Jugador&, ResultadoAccionCliente&) { return false; }
