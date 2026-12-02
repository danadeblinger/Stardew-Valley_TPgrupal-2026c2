#include "seguimiento_pelea.h"

#include <algorithm>
#include <optional>
#include <utility>

#include "common/common_constantes.h"

SeguimientoPelea::SeguimientoPelea():
        racha_esqueletos(0),
        ultima_sala_esqueleto(SIN_SALA_ESQUELETO),
        sala_con_calavera(false),
        danio_recibido_en_sala(false) {}

void SeguimientoPelea::al_cargar_nivel(bool hay_calavera) {
    sala_con_calavera = hay_calavera;
    danio_recibido_en_sala = false;
    orcos_caidos_por_grupo.clear();
}

void SeguimientoPelea::al_reiniciar_caverna() {
    racha_esqueletos = 0;
    ultima_sala_esqueleto = SIN_SALA_ESQUELETO;
    orcos_caidos_por_grupo.clear();
    vampiros_caidos_por_pareja.clear();
}

void SeguimientoPelea::al_subir_nivel() {
    if (sala_con_calavera && !danio_recibido_en_sala) {
        avances_pendientes.push_back(
                AvancePelea{INDICE_REQ_PELEA_CALAVERAS, PELEA_CALAVERAS_REQUERIDAS});
    }
}

void SeguimientoPelea::registrar_danio_recibido() { danio_recibido_en_sala = true; }

void SeguimientoPelea::registrar_baja(const Enemigo& enemigo, uint32_t nivel_actual) {
    switch (enemigo.get_tipo()) {
        case TipoEnemigo::ESQUELETO:
            registrar_esqueleto(nivel_actual);
            break;
        case TipoEnemigo::VAMPIRO:
            registrar_vampiro(enemigo);
            break;
        case TipoEnemigo::ORCO:
            registrar_orco(enemigo);
            break;
        default:
            break;
    }
}

void SeguimientoPelea::registrar_esqueleto(uint32_t nivel_actual) {
    if (nivel_actual == ultima_sala_esqueleto) {
        return;
    }
    const bool es_consecutiva = ultima_sala_esqueleto != SIN_SALA_ESQUELETO &&
                                nivel_actual == ultima_sala_esqueleto + 1;
    racha_esqueletos = es_consecutiva ? racha_esqueletos + 1 : 1;
    ultima_sala_esqueleto = nivel_actual;
    avances_pendientes.push_back(AvancePelea{INDICE_REQ_PELEA_ESQUELETOS, racha_esqueletos});
}

void SeguimientoPelea::registrar_vampiro(const Enemigo& vampiro) {
    const std::optional<uint32_t> id_pareja = vampiro.get_id_pareja();
    if (!id_pareja) {
        return;
    }
    std::set<uint32_t>& caidos = vampiros_caidos_por_pareja[std::min(vampiro.get_id(), *id_pareja)];
    caidos.insert(vampiro.get_id());
    avances_pendientes.push_back(
            AvancePelea{INDICE_REQ_PELEA_VAMPIROS, static_cast<uint32_t>(caidos.size())});
}

void SeguimientoPelea::registrar_orco(const Enemigo& orco) {
    const std::optional<uint32_t> grupo = orco.get_id_grupo();
    if (!grupo) {
        return;
    }
    avances_pendientes.push_back(
            AvancePelea{INDICE_REQ_PELEA_ORCOS, ++orcos_caidos_por_grupo[*grupo]});
}

std::vector<AvancePelea> SeguimientoPelea::recoger_avances() {
    std::vector<AvancePelea> pendientes = std::move(avances_pendientes);
    avances_pendientes.clear();
    return pendientes;
}
