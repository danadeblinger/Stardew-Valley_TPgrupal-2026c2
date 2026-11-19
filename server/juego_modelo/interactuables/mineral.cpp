#include "mineral.h"

#include <stdexcept>

#include "server/juego_modelo/jugador.h"

Mineral::Mineral(uint32_t id, const Hitbox& hitbox, TipoObjeto tipo_recurso):
    Interactuable(id, TipoInteractuable::MINERAL, tipo_recurso, true, hitbox),
    golpes_actuales(0),
    golpes_totales(golpes_necesarios(tipo_recurso)),
    roto(false) {}

EstadoObjeto Mineral::get_estado() const {
    const float progreso = static_cast<float>(golpes_actuales) / static_cast<float>(golpes_totales);
    uint8_t etapa = static_cast<uint8_t>(progreso * ETAPAS_MINERAL);
    if (etapa >= ETAPAS_MINERAL) {
        etapa = ETAPAS_MINERAL - 1;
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

uint8_t Mineral::golpes_necesarios(TipoObjeto recurso) const {
    switch (recurso) {
        case TipoObjeto::CARBON:
            return GOLPES_CARBON;
        case TipoObjeto::LAPISLAZULI:
            return GOLPES_LAPISLAZULI;
        case TipoObjeto::PLATA:
            return GOLPES_PLATA;
        case TipoObjeto::ORO:
            return GOLPES_ORO;
        default:
            throw std::invalid_argument("Tipo de mineral desconocido");
    }
}

TipoObjeto Mineral::get_tipo_para_cliente() const {
    switch (subtipo) {
    case TipoObjeto::CARBON:
        return TipoObjeto::ROCA_CARBON;
    case TipoObjeto::LAPISLAZULI:
        return TipoObjeto::ROCA_LAPISLAZULI;
    case TipoObjeto::PLATA:
        return TipoObjeto::ROCA_PLATA;
    case TipoObjeto::ORO:
        return TipoObjeto::ROCA_ORO;
    default:
        throw std::invalid_argument("Tipo de mineral desconocido");
    }
}


bool Mineral::debe_ser_eliminado() const { return roto; }

bool Mineral::responde_a_herramienta(TipoObjeto herramienta) const {
    return herramienta == TipoObjeto::PICO;
}
