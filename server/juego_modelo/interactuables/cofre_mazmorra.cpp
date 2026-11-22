#include "cofre_mazmorra.h"

#include <string>

#include "server/juego_modelo/jugador.h"

CofreMazmorra::CofreMazmorra(uint32_t id, const Hitbox& hitbox, uint32_t oro):
        Interactuable(id, TipoInteractuable::COFRE_MAZMORRA, TipoObjeto::COFRE_MAZMORRA, true,
                      hitbox),
        oro(oro),
        abierto(false) {}

void CofreMazmorra::interactuar(Jugador& jugador, ResultadoAccionCliente& resultado) {
    if (abierto) {
        resultado.a_jugador(jugador.get_id(),
                            MensajeChat{TipoChat::ERROR, "ERROR", "Este cofre ya esta vacio."});
        return;
    }
    abierto = true;
    jugador.agregar_oro(oro);
    resultado.a_mapa(jugador.get_mapa(), ObjetoActualizadoMensaje{id, get_estado()});
    resultado.a_jugador(jugador.get_id(),
                        MensajeChat{TipoChat::SISTEMA, "Cofre",
                                    "Encontraste " + std::to_string(oro) + " monedas de oro."});
}

EstadoObjeto CofreMazmorra::get_estado() const {
    return abierto ? EstadoObjeto::ETAPA_1 : EstadoObjeto::ETAPA_0;
}
