#include "gestor_granja.h"

#include "server/juego_modelo/entidades/jugador.h"
#include "server/juego_modelo/mapas/gestores/colisiones_mapa.h"
#include "server/juego_modelo/mapas/gestores/gestor_items_suelo.h"

GestorGranja::GestorGranja(Mapa& mapa, const std::string& nombre_mapa, ObjetosMundo& objetos,
             const ColisionesMapa& colisiones, GestorItemsSuelo& items_suelo,
             const ConfiguracionJuego& config, const RegistroObjetos& registro):
        mapa(mapa),
        nombre_mapa(nombre_mapa),
        objetos(objetos),
        colisiones(colisiones),
        config(config),
        cultivos(nombre_mapa, objetos, registro),
        animales(objetos, colisiones, items_suelo, config) {}

bool GestorGranja::cavar_en(const Hitbox& zona, const Jugador& jugador,
                            ResultadoAccionCliente& resultado) {
    if (!mapa.es_granja()) {
        resultado.envio_error_a(jugador.get_id(), MSG_SOLO_CAVAR_EN_GRANJA);
        return false;
    }

    const Posicion& posicion = zona.get_posicion();
    const uint16_t tile_x = static_cast<uint16_t>(posicion.get_x()) / TAMANIO_TILE;
    const uint16_t tile_y = static_cast<uint16_t>(posicion.get_y()) / TAMANIO_TILE;

    if (!mapa.tile_esta_dentro_de_los_limites(tile_x, tile_y)) {
        return false;
    }

    const Tile& tile = mapa.get_tile(tile_x, tile_y);
    if (tile.tile_al_cavar == 0) {
        resultado.envio_error_a(jugador.get_id(), MSG_SUELO_NO_CAVABLE);
        return false;
    }

    if (objetos.hay_en_zona(zona)) {
        resultado.envio_error_a(jugador.get_id(), MSG_NO_SE_PUEDE_CAVAR);
        return false;
    }

    const uint32_t nuevo_id_suelo = tile.tile_al_cavar;
    mapa.establecer_suelo(tile_x, tile_y, nuevo_id_suelo, true);

    resultado.a_mapa(nombre_mapa, TerrenoActualizadoMensaje{nuevo_id_suelo, tile_x, tile_y});
    return true;
}

bool GestorGranja::crear_cultivo(Jugador& jugador, uint8_t casillero, const Hitbox& zona,
                                 const ConfigCultivo& datos, ResultadoAccionCliente& resultado) {
    if (!jugador.retirar_objeto(casillero, 1)) {
        return false;
    }
    Cultivo cultivo(datos.fruto, datos.dias_crecimiento, datos.riegos_requeridos,
                    datos.tolera_riego, datos.recosechable, datos.dias_recosecha);
    const uint32_t id = cultivos.agregar(zona, cultivo);
    resultado.a_jugador(jugador.get_id(),
                        InventarioActualizadoMensaje{jugador.get_inventario_dto()});
    resultado.a_mapa(nombre_mapa,
                     ObjetoAgregadoMensaje{id, datos.fruto, zona.get_posicion().get_x(),
                                           zona.get_posicion().get_y(), EstadoObjeto::ETAPA_0});
    return true;
}

bool GestorGranja::plantar_en(Jugador& jugador, uint8_t casillero, TipoObjeto semilla,
                              uint16_t tile_x, uint16_t tile_y,
                              ResultadoAccionCliente& resultado) {
    if (!mapa.es_granja()) {
        resultado.envio_error_a(jugador.get_id(), MSG_SOLO_PLANTAR_EN_GRANJA);
        return false;
    }
    if (!mapa.tile_esta_dentro_de_los_limites(tile_x, tile_y)) {
        return false;
    }
    const Tile& tile = mapa.get_tile(tile_x, tile_y);
    if (!tile.plantable) {
        resultado.envio_error_a(jugador.get_id(), MSG_PREPARAR_TERRENO);
        return false;
    }
    const Hitbox zona(Posicion(tile_x * TAMANIO_TILE, tile_y * TAMANIO_TILE), TAMANIO_TILE,
                      TAMANIO_TILE);
    if (!jugador.esta_al_alcance(zona)) {
        resultado.envio_error_a(jugador.get_id(), MSG_LEJOS_PARA_PLANTAR);
        return false;
    }
    if (objetos.hay_en_zona(zona)) {
        resultado.envio_error_a(jugador.get_id(), MSG_YA_PLANTADO);
        return false;
    }
    const ConfigCultivo* datos = config.get_cultivo(semilla);
    if (datos == nullptr) {
        return false;
    }
    return crear_cultivo(jugador, casillero, zona, *datos, resultado);
}

bool GestorGranja::puede_agregar_animales(TipoObjeto especie, uint8_t cantidad) const {
    if (especie == TipoObjeto::VACA) {
        return animales.contar(especie) + cantidad <= config.get_animales().vaca.max_por_granja;
    }
    if (especie == TipoObjeto::GALLINA) {
        return animales.contar(especie) + cantidad <=
               config.get_animales().gallina.max_por_granja;
    }
    return false;
}

Hitbox GestorGranja::hitbox_de_animal(TipoObjeto especie, const Posicion& pos) const {
    if (especie == TipoObjeto::VACA) {
        return Hitbox(pos, ANCHO_HITBOX_VACA, ALTO_HITBOX_VACA);
    }
    return Hitbox(pos, ANCHO_HITBOX_GALLINA, ALTO_HITBOX_GALLINA);
}

std::optional<Posicion> GestorGranja::buscar_posicion_animal(TipoObjeto especie) const {
    const uint16_t x_inicial =
            (especie == TipoObjeto::GALLINA) ? CORRAL_GALLINAS_X_MIN : CORRAL_VACAS_X_MIN;
    const uint16_t x_final =
            (especie == TipoObjeto::GALLINA) ? CORRAL_GALLINAS_X_MAX : CORRAL_VACAS_X_MAX;

    for (uint16_t y = CORRAL_Y_MIN; y < CORRAL_Y_MAX; ++y) {
        for (uint16_t x = x_inicial; x < x_final; ++x) {
            const Posicion posicion(x * TAMANIO_TILE, y * TAMANIO_TILE);
            const Hitbox hitbox = hitbox_de_animal(especie, posicion);
            if (!colisiones.esta_libre_de_obstaculos(hitbox)) {
                continue;
            }
            return posicion;
        }
    }
    return std::nullopt;
}

bool GestorGranja::agregar_animal(TipoObjeto especie, uint8_t cantidad) {
    if (!mapa.es_granja() || cantidad == 0 || !puede_agregar_animales(especie, cantidad)) {
        return false;
    }
    std::vector<uint32_t> ids_creados;
    for (uint8_t i = 0; i < cantidad; ++i) {
        const auto posicion = buscar_posicion_animal(especie);
        if (!posicion.has_value()) {
            for (uint32_t id: ids_creados) {
                animales.quitar(id);
            }
            return false;
        }
        const Hitbox hitbox = hitbox_de_animal(especie, posicion.value());
        ids_creados.push_back(animales.agregar(especie, hitbox));
    }
    return true;
}

bool GestorGranja::vender_animales(TipoObjeto especie, uint8_t cantidad,
                                   ResultadoAccionCliente& resultado) {
    if (!mapa.es_granja() || cantidad == 0 || animales.contar(especie) < cantidad) {
        return false;
    }
    const std::vector<uint32_t> a_vender = animales.ids_de_especie(especie, cantidad);
    for (uint32_t id: a_vender) {
        resultado.a_mapa(nombre_mapa, ObjetoEliminadoMensaje{id});
        animales.quitar(id);
    }
    return a_vender.size() == cantidad;
}

void GestorGranja::cargar_cultivos(const std::vector<DataCultivo>& datos) {
    for (const DataCultivo& data: datos) {
        cultivos.cargar(data);
    }
}

void GestorGranja::cargar_animales(const std::vector<DataAnimal>& datos) {
    for (const DataAnimal& data: datos) {
        animales.cargar(data);
    }
}

void GestorGranja::actualizar(float dt, std::unordered_map<uint32_t, Jugador>& jugadores,
                              ResultadoAccionCliente& resultado) {
    cultivos.actualizar(dt, resultado);
    animales.actualizar(dt, jugadores, resultado);
}

void GestorGranja::al_terminar_dia() {
    cultivos.al_terminar_dia();
    animales.al_terminar_dia();
}

void GestorGranja::cuidar_cultivos(Jugador& jugador, ResultadoAccionCliente& resultado) {
    cultivos.cuidar_todos(jugador, resultado);
}

void GestorGranja::cuidar_animales(Jugador& jugador, ResultadoAccionCliente& resultado) {
    animales.cuidar_todos(jugador, resultado);
}

std::vector<AnimalDTO> GestorGranja::get_animales_dto() const { return animales.get_dtos(); }

std::vector<DataCultivo> GestorGranja::obtener_datos_cultivos() const {
    return cultivos.obtener_datos();
}

std::vector<DataAnimal> GestorGranja::obtener_datos_animales() const {
    return animales.obtener_datos();
}