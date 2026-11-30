#include "mineral.h"

#include <stdexcept>

#include "server/juego_modelo/entidades/jugador.h"
#include "mineral.h"

#include <stdexcept>

#include "server/juego_modelo/entidades/jugador.h"
#include <stdexcept>

Mineral::Mineral(TipoObjeto recurso):
        recurso(recurso), golpes_actuales(0), golpes_totales(golpes_necesarios(recurso)) {}

void Mineral::picar() {
    if (!esta_roto()) {
        ++golpes_actuales;
    }
}

bool Mineral::esta_roto() const { return golpes_actuales >= golpes_totales; }

TipoObjeto Mineral::get_recurso() const { return recurso; }

EstadoObjeto Mineral::get_estado() const {
    const float progreso = static_cast<float>(golpes_actuales) / static_cast<float>(golpes_totales);
    uint8_t etapa = static_cast<uint8_t>(progreso * ETAPAS_MINERAL);
    if (etapa >= ETAPAS_MINERAL) {
        etapa = ETAPAS_MINERAL - 1;
    }
    return static_cast<EstadoObjeto>(etapa);
}

uint8_t Mineral::golpes_necesarios(TipoObjeto recurso) {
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

TipoObjeto Mineral::get_tipo_roca() const {
    switch (recurso) {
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
