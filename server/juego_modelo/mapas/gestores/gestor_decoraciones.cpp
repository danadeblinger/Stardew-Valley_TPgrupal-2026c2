#include "gestor_decoraciones.h"

#include "colisiones_mapa.h"

GestorDecoraciones::GestorDecoraciones(const Mapa& mapa, const RegistroObjetos& registro,
                                       Cofres& cofres):
        mapa(mapa), registro(registro), cofres(cofres), siguiente_id(INICIO_ID_DECORACION) {}

bool GestorDecoraciones::es_cuadro(TipoObjeto tipo) const {
    return tipo == TipoObjeto::DECO_CUADRO_1 || tipo == TipoObjeto::DECO_CUADRO_2 ||
           tipo == TipoObjeto::DECO_CUADRO_3 || tipo == TipoObjeto::DECO_CUADRO_CALAMAR;
}

Hitbox GestorDecoraciones::hitbox_de(TipoObjeto tipo, uint16_t x_tile, uint16_t y_tile) const {
    uint16_t ancho_px = TAMANIO_TILE;
    uint16_t alto_px = TAMANIO_TILE;

    if (registro.existe(tipo)) {
        const InfoObjeto& info = registro[tipo];
        ancho_px = info.ancho_px;
        alto_px = info.alto_px;
    }
    //En cliente se dibuja centrado en x y sobre en el borde inferior de y_tile hacia arriba
    const float pos_x = static_cast<float>(x_tile * TAMANIO_TILE) +
                        static_cast<float>(TAMANIO_TILE - static_cast<int>(ancho_px)) / 2.0F;
    const float pos_y =
            static_cast<float>((y_tile + 1) * TAMANIO_TILE) - static_cast<float>(alto_px);
    return Hitbox(Posicion(pos_x, pos_y), ancho_px, alto_px);
}

uint32_t GestorDecoraciones::agregar(TipoObjeto tipo, const Posicion& pos, const Hitbox& zona) {
    const uint32_t id = siguiente_id++;
    decoraciones.emplace(id, ItemDecoracion{id, tipo, pos, zona});
    return id;
}

void GestorDecoraciones::cargar(const DataDecoracion& data) {
    const uint16_t tile_x = static_cast<uint16_t>(data.x) / TAMANIO_TILE;
    const uint16_t tile_y = static_cast<uint16_t>(data.y) / TAMANIO_TILE;
    const Posicion posicion(data.x, data.y);
    agregar(data.tipo, posicion, hitbox_de(data.tipo, tile_x, tile_y));
}

bool GestorDecoraciones::ubicacion_valida(TipoObjeto tipo, const Hitbox& zona,
                                          const ColisionesMapa& colisiones) const {
    const Posicion pos = zona.get_posicion();
 
    const uint16_t x_ini = static_cast<uint16_t>(pos.get_x()) / TAMANIO_TILE;
    const uint16_t y_ini = static_cast<uint16_t>(pos.get_y()) / TAMANIO_TILE;
    const uint16_t x_fin =
            static_cast<uint16_t>(pos.get_x() + zona.get_ancho() - 1.0F) / TAMANIO_TILE;
    const uint16_t y_fin =
            static_cast<uint16_t>(pos.get_y() + zona.get_alto() - 1.0F) / TAMANIO_TILE;
    const bool cuadro = es_cuadro(tipo);

    for (uint16_t ty = y_ini; ty <= y_fin; ++ty) {
        for (uint16_t tx = x_ini; tx <= x_fin; ++tx) {
            if (!mapa.tile_esta_dentro_de_los_limites(tx, ty)) {
                return false;
            }
            const Tile& tile = mapa.get_tile(tx, ty);
            const bool pared = tile.id_suelo >= ID_SUELO_PARED_MIN && tile.id_suelo <= ID_SUELO_PARED_MAX;
            if (cuadro) {
                if (!pared) {
                    return false;
                }
            } else if (tile.colision || pared || tile.plantable) {
                return false;
            }
        }
    }

    if (cuadro) {
        return true;
    }
    return !colisiones.hay_objetos_en(zona) && !colisiones.es_zona_reservada_cama(zona);
}

bool GestorDecoraciones::colocar(Jugador& jugador, uint8_t casillero, TipoObjeto tipo,
                                 uint16_t tile_x, uint16_t tile_y,
                                 const std::unordered_map<uint32_t, Jugador>& jugadores,
                                 const ColisionesMapa& colisiones,
                                 ResultadoAccionCliente& resultado) {
    if (!mapa.permite_decorar()) {
        return false;
    }
    if (es_cuadro(tipo) && !mapa.es_interior_cabana()) {
        return false;
    }

    const Hitbox zona = hitbox_de(tipo, tile_x, tile_y);
    const Posicion posicion(static_cast<float>(tile_x * TAMANIO_TILE),
                            static_cast<float>(tile_y * TAMANIO_TILE));

    if (!ubicacion_valida(tipo, zona, colisiones)) {
        resultado.envio_error_a(jugador.get_id(), MSG_COLOCAR_INVALIDO);
        return false;
    }
    if (!jugador.esta_al_alcance(zona)) {
        return false;
    }
    if (colisiones.hay_objetos_en(zona)) {
        resultado.envio_error_a(jugador.get_id(), MSG_LUGAR_OCUPADO);
        return false;
    }
    
    if (colisiones.hay_jugadores_en(zona, jugadores)) {
        resultado.envio_error_a(jugador.get_id(), MSG_ENCIMA_TUYO);
        return false;
    }
    if (!jugador.retirar_objeto(casillero, 1)) {
        return false;
    }


    resultado.a_jugador(jugador.get_id(),
                        InventarioActualizadoMensaje{jugador.get_inventario_dto()});

    if (tipo == TipoObjeto::COFRE) {
        const uint32_t id = cofres.agregar(zona, jugador.get_nombre());
        resultado.a_mapa(mapa.get_nombre(),
                         ObjetoAgregadoMensaje{id, TipoObjeto::COFRE, posicion.get_x(),
                                               posicion.get_y(), EstadoObjeto::ETAPA_0});
        return true;
    }

    const uint32_t id = agregar(tipo, posicion, zona);
    resultado.a_mapa(mapa.get_nombre(), ObjetoAgregadoMensaje{id, tipo, posicion.get_x(),
                                                              posicion.get_y(),
                                                              EstadoObjeto::ETAPA_0});
    return true;
}

bool GestorDecoraciones::bloquea_en(const Hitbox& hitbox) const {
    for (const auto& [id, decoracion]: decoraciones) {
        if (!es_cuadro(decoracion.tipo) && hitbox.colisiona_con(decoracion.hitbox)) {
            return true;
        }
    }
    return false;
}

bool GestorDecoraciones::hay_en_zona(const Hitbox& zona) const {
    for (const auto& [id, decoracion]: decoraciones) {
        if (decoracion.hitbox.colisiona_con(zona)) {
            return true;
        }
    }
    return false;
}


void GestorDecoraciones::cargar_decoraciones(const std::vector<DataDecoracion>& datos) {
    for (const DataDecoracion& data: datos) { cargar(data); }
}
std::vector<DataDecoracion> GestorDecoraciones::obtener_datos() const {
    std::vector<DataDecoracion> datos;
    for (const auto& [id, dec]: decoraciones) {
        datos.push_back(DataDecoracion{dec.tipo, dec.posicion.get_x(), dec.posicion.get_y()});
    }
    return datos;
}

void GestorDecoraciones::agregar_a_snapshot(std::vector<ObjetoAgregadoMensaje>& salida) const {
    for (const auto& [id, decoracion]: decoraciones) {
        salida.push_back(ObjetoAgregadoMensaje{id, decoracion.tipo, decoracion.posicion.get_x(),
                                               decoracion.posicion.get_y(),
                                               EstadoObjeto::ETAPA_0});
    }
}
