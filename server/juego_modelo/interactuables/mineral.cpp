#include "mineral.h"

#include "server/juego_modelo/jugador.h"

Mineral::Mineral(uint32_t id, const Hitbox& hitbox, TipoObjeto tipo_recurso,
                 uint8_t golpes_totales):
        Interactuable(id, TipoInteractuable::MINERAL, tipo_recurso, false, hitbox),
        golpes_actuales(0),
        golpes_totales(golpes_totales),
        roto(false) {}

EstadoObjeto Mineral::get_estado() const {
    if (golpes_totales == 0) {
        return EstadoObjeto::ETAPA_0;
    }
    const float progreso = static_cast<float>(golpes_actuales) / static_cast<float>(golpes_totales);
    uint8_t etapa = static_cast<uint8_t>(progreso * 3);
    if (etapa > 2) {
        etapa = 2;
    }
    return static_cast<EstadoObjeto>(etapa);
}

void Mineral::interactuar(Jugador& jugador, ResultadoAccionCliente& resultado) {
    resultado.a_jugador(jugador.get_id(),
                        MensajeChat{TipoChat::ERROR, "ERROR",
                                    "Usá el pico (click izquierdo) para picar este mineral."});
}

bool Mineral::picar(Jugador& jugador, ResultadoAccionCliente& resultado) {
    if (roto) {
        return false;
    }

    golpes_actuales++;

    if (golpes_actuales >= golpes_totales) {
        roto = true;
        return true;
    }

    resultado.a_mapa(jugador.get_mapa(), ObjetoActualizadoMensaje{id, get_estado()});
    return true;
}

bool Mineral::debe_ser_eliminado() const { return roto; }

bool Mineral::responde_a_herramienta(TipoObjeto herramienta) const {
    return herramienta == TipoObjeto::PICO;
}