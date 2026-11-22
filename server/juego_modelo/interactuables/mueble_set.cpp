#include "mueble_set.h"

#include "server/juego_modelo/jugador.h"

MuebleSet::MuebleSet(uint32_t id, IdSet id_set, const Hitbox& hitbox):
    Interactuable(id, TipoInteractuable::SET_COMUNITARIO, TipoObjeto::MUEBLE_SET, true, hitbox),
        id_set(id_set) {}

void MuebleSet::interactuar(Jugador& jugador, ResultadoAccionCliente& resultado) {
    jugador.hablar_con(id);
    resultado.a_jugador(jugador.get_id(),
        MensajeChat{TipoChat::NPC, EMISOR_CENTRO, MSG_MUEBLE_SET});
}

std::optional<IdSet> MuebleSet::get_set() const { return id_set; }
