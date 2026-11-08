#include "mineral.h"

#include "server/juego_modelo/jugador.h"

Mineral::Mineral(uint32_t id, const Hitbox& hitbox, TipoObjeto tipo_recurso,
                 uint8_t golpes_totales):
        Interactuable(id, TipoInteractuable::MINERAL, tipo_recurso, false, hitbox),
        tipo_recurso(tipo_recurso),
        golpes_actuales(0),
        golpes_totales(golpes_totales),
        recolectado(false),
        listo_para_recolectar(false) {}

EstadoObjeto Mineral::get_estado() const {
    if (golpes_actuales >= golpes_totales) {
        return EstadoObjeto::ETAPA_3;  // Última etapa
    }

    // Mapeamos los golpes actuales a las 3 etapas previas (ETAPA_0, ETAPA_1, ETAPA_2)
    float progreso = static_cast<float>(golpes_actuales) / static_cast<float>(golpes_totales);
    uint8_t etapa_mapeada = static_cast<uint8_t>(progreso * 3.0f);

    if (etapa_mapeada > 2) {
        etapa_mapeada = 2;
    }

    return static_cast<EstadoObjeto>(etapa_mapeada);
}

void Mineral::interactuar(Jugador& jugador, ResultadoAccionCliente& resultado) {
    if (recolectado) {
        return;
    }
    if (!listo_para_recolectar) {
        resultado.a_jugador(
                jugador.get_id(),
                MensajeChat{TipoChat::ERROR, "ERROR",
                            "Debes picar con el pico (click izquierdo) antes de recogerlo"});
        return;
    }
    if (!jugador.tiene_lugar_para_objeto(tipo_recurso, Calidad::BASE, 1)) {
        resultado.a_jugador(
                jugador.get_id(),
                MensajeChat{TipoChat::ERROR, "ERROR",
                            "No tienes espacio en el inventario para guardar este mineral."});
        return;
    }

    jugador.guardar_objeto(tipo_recurso, Calidad::BASE, 1);
    resultado.a_jugador(jugador.get_id(),
                        InventarioActualizadoMensaje{jugador.get_inventario_dto()});

    recolectado = true;
    resultado.a_mapa(jugador.get_mapa(), ObjetoEliminadoMensaje{id});
}

bool Mineral::picar(Jugador& jugador, ResultadoAccionCliente& resultado) {

    if (recolectado || listo_para_recolectar) {
        resultado.a_jugador(
                jugador.get_id(),
                MensajeChat{TipoChat::ERROR, "ERROR",
                            "El mineral ya está roto. Usa click derecho para recogerlo."});
        return false;
    }

    golpes_actuales++;

    if (golpes_actuales >= golpes_totales) {
        listo_para_recolectar = true;
    }

    resultado.a_mapa(jugador.get_mapa(), ObjetoActualizadoMensaje{id, get_estado()});
    return true;
}
