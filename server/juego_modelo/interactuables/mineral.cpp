#include "mineral.h"

Mineral::Mineral(const ConfigMineral& config): config(config), golpes_actuales(0) {}

void Mineral::picar() {
    if (!esta_roto()) {
        ++golpes_actuales;
    }
}

bool Mineral::esta_roto() const { return golpes_actuales >= config.golpes_totales; }

TipoObjeto Mineral::get_recurso() const { return config.recurso; }

TipoObjeto Mineral::get_tipo_roca() const { return config.tipo_roca; }

EstadoObjeto Mineral::get_estado() const {
    const float progreso =
            static_cast<float>(golpes_actuales) / static_cast<float>(config.golpes_totales);
    uint8_t etapa = static_cast<uint8_t>(progreso * ETAPAS_MINERAL);
    if (etapa >= ETAPAS_MINERAL) {
        etapa = ETAPAS_MINERAL - 1;
    }
    return static_cast<EstadoObjeto>(etapa);
}
