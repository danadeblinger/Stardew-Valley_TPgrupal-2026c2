#include "gestor_items_suelo.h"

GestorItemsSuelo::GestorItemsSuelo(const std::string& nombre_mapa):
        nombre_mapa(nombre_mapa), siguiente_id(INICIO_ID_ITEM) {}

EstadoObjeto GestorItemsSuelo::estado_de(TipoObjeto tipo) const {
    return (tipo == TipoObjeto::MONEDA_ORO) ? EstadoObjeto::ETAPA_0 : EstadoObjeto::ETAPA_3;
}

uint32_t GestorItemsSuelo::agregar(TipoObjeto tipo, uint8_t cantidad, const Posicion& pos) {
    const Hitbox hitbox(pos, LADO_HITBOX_ITEM, LADO_HITBOX_ITEM);
    const uint32_t id = siguiente_id++;
    items.emplace(id, ItemSuelo{id, tipo, cantidad, hitbox});
    return id;
}

void GestorItemsSuelo::soltar(TipoObjeto tipo, uint8_t cantidad, const Posicion& pos,
                              ResultadoAccionCliente& resultado) {
    const uint32_t id = agregar(tipo, cantidad, pos);
    resultado.a_mapa(nombre_mapa, ObjetoAgregadoMensaje{id, tipo, pos.get_x(), pos.get_y(),
                                                        estado_de(tipo)});
}

void GestorItemsSuelo::procesar_recoleccion(std::unordered_map<uint32_t, Jugador>& jugadores,
                                            ResultadoAccionCliente& resultado) {
    for (auto it = items.begin(); it != items.end();) {
        const ItemSuelo& item = it->second;
        bool recolectado = false;

        for (auto& [id_jugador, jugador]: jugadores) {
            if (jugador.get_mapa() != nombre_mapa || jugador.esta_inconsciente() ||
                !jugador.get_hitbox().colisiona_con(item.hitbox)) {
                continue;
            }

            if (item.tipo == TipoObjeto::MONEDA_ORO) {
                jugador.agregar_oro(item.cantidad);
                recolectado = true;
            } else if (jugador.guardar_objeto(item.tipo, Calidad::BASE, item.cantidad)) {
                resultado.a_jugador(jugador.get_id(),
                                    InventarioActualizadoMensaje{jugador.get_inventario_dto()});
                recolectado = true;
            }

            if (recolectado) {
                break;
            }
        }

        if (recolectado) {
            resultado.a_mapa(nombre_mapa, ObjetoEliminadoMensaje{item.id});
            it = items.erase(it);
        } else {
            ++it;
        }
    }
}

bool GestorItemsSuelo::hay_en_zona(const Hitbox& zona) const {
    for (const auto& [id, item]: items) {
        if (item.hitbox.colisiona_con(zona)) {
            return true;
        }
    }
    return false;
}

void GestorItemsSuelo::limpiar() { items.clear(); }

void GestorItemsSuelo::cargar_items(const std::vector<DataItemSuelo>& items) {
    for (const DataItemSuelo& item: items) { agregar(item.tipo, item.cantidad, Posicion(item.x, item.y)); }
}

std::vector<DataItemSuelo> GestorItemsSuelo::obtener_datos() const {
    std::vector<DataItemSuelo> datos;
    for (const auto& [id, item]: items) {
        const Posicion pos = item.hitbox.get_posicion();
        datos.push_back(DataItemSuelo{item.tipo, item.cantidad, pos.get_x(), pos.get_y()});
    }
    return datos;
}

void GestorItemsSuelo::agregar_a_snapshot(std::vector<ObjetoAgregadoMensaje>& salida) const {
    for (const auto& [id, item]: items) {
        const Posicion& pos = item.hitbox.get_posicion();
        salida.push_back(ObjetoAgregadoMensaje{id, item.tipo, pos.get_x(), pos.get_y(),
                                               estado_de(item.tipo)});
    }
}
