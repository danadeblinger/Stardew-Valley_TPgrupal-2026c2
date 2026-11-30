#include "gestor_granja.h"

#include "server/juego_modelo/entidades/jugador.h"
#include "server/juego_modelo/mapas/mundo_mapa.h"

GestorGranja::GestorGranja(MundoMapa& mundo, ObjetosMundo& objetos,
                           const ConfiguracionJuego& config):
        mundo(mundo),
        objetos(objetos),
        config(config),
        cultivos(mundo, objetos),
        animales(mundo, objetos, config) {}

bool GestorGranja::cavar_en(const Hitbox& zona, const Jugador& jugador,
                            ResultadoAccionCliente& resultado) {
    if (!mundo.get_mapa().es_granja()) {
        resultado.a_jugador(jugador.get_id(), MensajeChat{TipoChat::ERROR, "ERROR",
                                                          "Solo puedes cavar en la granja."});
        return false;
    }

    const Posicion& posicion = zona.get_posicion();
    const uint16_t tile_x = static_cast<uint16_t>(posicion.get_x()) / TAMANIO_TILE;
    const uint16_t tile_y = static_cast<uint16_t>(posicion.get_y()) / TAMANIO_TILE;

    if (!mundo.get_mapa().tile_esta_dentro_de_los_limites(tile_x, tile_y)) {
        return false;
    }

    const Tile& tile = mundo.get_mapa().get_tile(tile_x, tile_y);
    if (tile.tile_al_cavar == 0) {
        resultado.a_jugador(jugador.get_id(),
                            MensajeChat{TipoChat::ERROR, "ERROR", "Este suelo no se puede cavar."});
        return false;
    }

    if (objetos.hay_en_zona(zona)) {
        resultado.a_jugador(jugador.get_id(),
                            MensajeChat{TipoChat::ERROR, "ERROR", "No se puede cavar."});
        return false;
    }

    const uint32_t nuevo_id_suelo_d = tile.tile_al_cavar;
    mundo.establecer_suelo_tile(tile_x, tile_y, nuevo_id_suelo_d, true);

    resultado.a_mapa(mundo.get_nombre(),
                     TerrenoActualizadoMensaje{nuevo_id_suelo_d, tile_x, tile_y});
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
    resultado.a_mapa(mundo.get_nombre(),
                     ObjetoAgregadoMensaje{id, datos.fruto, zona.get_posicion().get_x(),
                                           zona.get_posicion().get_y(), EstadoObjeto::ETAPA_0});
    return true;
}


bool GestorGranja::plantar_en(Jugador& jugador, uint8_t casillero, TipoObjeto semilla,
                              uint16_t tile_x, uint16_t tile_y, ResultadoAccionCliente& resultado) {
    if (!mundo.get_mapa().es_granja()) {
        resultado.a_jugador(jugador.get_id(), MensajeChat{TipoChat::ERROR, "ERROR",
                                                          "Solo puedes plantar en la granja."});
        return false;
    }
    if (!mundo.get_mapa().tile_esta_dentro_de_los_limites(tile_x, tile_y)) {
        return false;
    }
    const Tile& tile = mundo.get_mapa().get_tile(tile_x, tile_y);
    if (!tile.plantable) {
        resultado.a_jugador(
                jugador.get_id(),
                MensajeChat{TipoChat::ERROR, "ERROR",
                            "Primero tienes que preparar el terreno con la pala."});
        return false;
    }
    const Hitbox zona(Posicion(tile_x * TAMANIO_TILE, tile_y * TAMANIO_TILE), TAMANIO_TILE,
                      TAMANIO_TILE);
    if (!jugador.esta_al_alcance(zona)) {
        resultado.a_jugador(jugador.get_id(), MensajeChat{TipoChat::ERROR, "ERROR",
                                                          "Estas demasiado lejos para plantar."});
        return false;
    }
    if (objetos.hay_en_zona(zona)) {
        resultado.a_jugador(jugador.get_id(), MensajeChat{TipoChat::ERROR, "ERROR",
                                                          "Ya hay algo plantado en este lugar."});
        return false;
    }
    const ConfigCultivo* datos = config.get_cultivo(semilla);
    if (datos == nullptr) {
        return false;
    }
    return crear_cultivo(jugador, casillero, zona, *datos, resultado);
}
   

bool GestorGranja::regar_en(const Hitbox& zona, Jugador& jugador,
                            ResultadoAccionCliente& resultado) {
    ObjetoMundo* obj = objetos.en_zona(zona);
    if (obj != nullptr && obj->trabajable != nullptr) {
        return obj->trabajable->trabajar(obj->id, TipoObjeto::REGADERA, jugador,
                                                         resultado);
    }
    return false;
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
            if (!mundo.es_zona_libre_de_obstaculos(hitbox)) {
                continue;
            }
            return posicion;
        }
    }
    return std::nullopt;
}

bool GestorGranja::agregar_animal(TipoObjeto especie, uint8_t cantidad) {
    if (!mundo.get_mapa().es_granja() || cantidad == 0 ||
        !puede_agregar_animales(especie, cantidad)) {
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
    if (!mundo.get_mapa().es_granja() || cantidad == 0 || animales.contar(especie) < cantidad) {
        return false;
    }
    const std::vector<uint32_t> a_vender = animales.ids_de_especie(especie, cantidad);
    for (uint32_t id: a_vender) {
        resultado.a_mapa(mundo.get_nombre(), ObjetoEliminadoMensaje{id});
        animales.quitar(id);
    }
    return a_vender.size() == cantidad;
}

void GestorGranja::cargar_cultivo(const DataCultivo& data) { cultivos.cargar(data); }

void GestorGranja::cargar_animal(const DataAnimal& data) { animales.cargar(data); }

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