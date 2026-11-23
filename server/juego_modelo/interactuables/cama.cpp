#include "cama.h"

#include "server/juego_modelo/jugador.h"

Cama::Cama(uint32_t id, const Hitbox& hitbox):
    Interactuable(id, TipoInteractuable::CAMA, TipoObjeto::CAMA, true, hitbox) {}

void Cama::interactuar(Jugador& jugador, ResultadoAccionCliente& resultado) {
    resultado.a_jugador(jugador.get_id(), OfrecerDormirMensaje{});
}
