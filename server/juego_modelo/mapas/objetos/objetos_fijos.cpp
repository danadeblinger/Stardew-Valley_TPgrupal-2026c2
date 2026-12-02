#include "objetos_fijos.h"

#include <algorithm>
#include <string>

#include "common/common_dtos.h"
#include "server/juego_modelo/entidades/jugador.h"
#include "server/juego_modelo/mapas/objetos/objetos_fijos.h"

ObjetosFijos::ObjetosFijos(ObjetosMundo& objetos):
        objetos(objetos),
        id_mueble_set(INICIO_ID_MUEBLE_SET),
        id_cama(INICIO_ID_CAMA),
        id_cofre_mazmorra(INICIO_ID_COFRE) {}

void ObjetosFijos::agregar_mueble_set(IdSet id_set, const Hitbox& zona) {
    const uint32_t id = id_mueble_set++;
    muebles_set.push_back(MuebleSet{id, id_set});
    ObjetoMundo obj{id, TipoObjeto::MUEBLE_SET, zona, true};
    obj.clickeable = this;
    objetos.agregar(obj);
}

std::optional<IdSet> ObjetosFijos::obtener_set(uint32_t id) const {
    const auto it = std::find_if(muebles_set.begin(), muebles_set.end(),
                                 [id](const MuebleSet& mueble) { return mueble.id == id; });
    if (it == muebles_set.end()) {
        return std::nullopt;
    }
    return it->id_set;
}

uint32_t ObjetosFijos::agregar_cama(const Hitbox& zona, const std::string& duenio,
                                    const Posicion& punto_aparicion) {
    const uint32_t id = id_cama++;
    camas.push_back(Cama{id, duenio, punto_aparicion});
    ObjetoMundo obj{id, TipoObjeto::CAMA, zona, true};
    obj.clickeable = this;
    objetos.agregar(obj);
    return id;
}

void ObjetosFijos::cargar_cama(const DataCama& data) {
    const Hitbox zona(Posicion(data.x, data.y), data.ancho, data.alto);
    agregar_cama(zona, data.duenio, Posicion(data.despertar_x, data.despertar_y));
}

std::optional<Posicion> ObjetosFijos::punto_aparicion_cama(const std::string& duenio) const {
    const auto it = std::find_if(camas.begin(), camas.end(),
                                 [&duenio](const Cama& cama) { return cama.duenio == duenio; });
    if (it == camas.end()) {
        return std::nullopt;
    }
    return it->punto_aparicion;
}

void ObjetosFijos::limpiar_mazmorra() { cofres_mazmorra.clear(); }

std::vector<DataCama> ObjetosFijos::obtener_datos_camas() const {
    std::vector<DataCama> datos;
    for (const Cama& cama: camas) {
        const ObjetoMundo* obj = objetos.buscar(cama.id);
        if (obj != nullptr) {
            const Posicion pos = obj->hitbox.get_posicion();
            datos.push_back(DataCama{cama.duenio, pos.get_x(), pos.get_y(), obj->hitbox.get_ancho(),
                                     obj->hitbox.get_alto(), cama.punto_aparicion.get_x(),
                                     cama.punto_aparicion.get_y()});
        }
    }
    return datos;
}

void ObjetosFijos::agregar_cofre_mazmorra(const SpawnCofre& spawn, uint32_t oro) {
    const uint32_t id = id_cofre_mazmorra++;
    cofres_mazmorra.push_back(CofreMazmorra{id, oro, false});
    const Hitbox hitbox(spawn.posicion, TAMANIO_TILE, TAMANIO_TILE);
    ObjetoMundo obj{id, TipoObjeto::COFRE_MAZMORRA, hitbox, true};
    obj.clickeable = this;
    objetos.agregar(obj);
}

void ObjetosFijos::cargar_camas(const std::vector<DataCama>& datos) {
    for (const DataCama& data: datos) {
        cargar_cama(data);
    }
}

void ObjetosFijos::interactuar(uint32_t id, Jugador& jugador, ResultadoAccionCliente& resultado) {
    if (obtener_set(id).has_value()) {
        jugador.hablar_con(id);
        resultado.a_jugador(jugador.get_id(),
                            MensajeChat{TipoChat::NPC, EMISOR_CENTRO, MSG_MUEBLE_SET});
        return;
    }
    for (const Cama& cama: camas) {
        if (cama.id == id) {
            if (jugador.get_nombre() != cama.duenio) {
                resultado.envio_error_a(jugador.get_id(), MSG_CAMA_AJENA + cama.duenio + ".");
                return;
            }
            resultado.a_jugador(jugador.get_id(), OfrecerDormirMensaje{});
            return;
        }
    }

    for (CofreMazmorra& cofre: cofres_mazmorra) {
        if (cofre.id == id) {
            if (cofre.abierto) {
                resultado.envio_error_a(jugador.get_id(), MSG_COFRE_CAVERNA_VACIO);
                return;
            }
            cofre.abierto = true;
            jugador.agregar_oro(cofre.oro);
            ObjetoMundo* obj = objetos.buscar(id);
            if (obj != nullptr) {
                obj->estado = EstadoObjeto::ETAPA_1;
            }
            resultado.a_mapa(jugador.get_mapa(),
                             ObjetoActualizadoMensaje{id, EstadoObjeto::ETAPA_1});
            resultado.a_jugador(jugador.get_id(), MensajeChat{TipoChat::SISTEMA, EMISOR_COFRE,
                                                              MSG_COFRE_CAVERNA_ENCONTRASTE +
                                                                      std::to_string(cofre.oro) +
                                                                      SUFIJO_MONEDAS_ORO});
            return;
        }
    }
}
