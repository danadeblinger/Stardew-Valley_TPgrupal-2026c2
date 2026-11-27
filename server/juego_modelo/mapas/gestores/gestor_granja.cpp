#include "gestor_granja.h"

#include <cmath>
#include <utility>

#include "server/juego_modelo/jugador.h"
#include "server/juego_modelo/mapas/mundo_mapa.h"
#include "server/juego_modelo/interactuables/animal.h"
#include "server/juego_modelo/interactuables/cultivo.h"

GestorGranja::GestorGranja(MundoMapa& mundo, const Interactuables& interactuables):
        mundo(mundo),
        interactuables(interactuables),
        id_cultivo(INICIO_ID_CULTIVO),
        id_animal(INICIO_ID_ANIMAL) {}

bool GestorGranja::cavar_en(const Hitbox& zona, Jugador& jugador,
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

    if (mundo.interactuable_en_tile(tile_x, tile_y) != nullptr) {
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

std::optional<DatosCultivo> GestorGranja::datos_cultivo(TipoObjeto semilla) const {
    switch (semilla) {
        case TipoObjeto::SEMILLA_FRUTILLA:
            return DatosCultivo{TipoObjeto::FRUTILLA, FRUTILLA_DIAS, FRUTILLA_RIEGOS, false, true,
                                FRUTILLA_DIAS_RECOSECHA};
        case TipoObjeto::SEMILLA_CEBOLLA_VERDEO:
            return DatosCultivo{TipoObjeto::CEBOLLA_VERDEO, CEBOLLA_DIAS, CEBOLLA_RIEGOS, false,
                                false, 0};
        case TipoObjeto::SEMILLA_PAPA:
            return DatosCultivo{TipoObjeto::PAPA, PAPA_DIAS, PAPA_RIEGOS, true, false, 0};
        case TipoObjeto::SEMILLA_CALABAZA:
            return DatosCultivo{TipoObjeto::CALABAZA, CALABAZA_DIAS, CALABAZA_RIEGOS, false, false,
                                0};
        default:
            return std::nullopt;
    }
}

bool GestorGranja::crear_cultivo(Jugador& jugador, uint8_t casillero, const Hitbox& zona,
                                 const DatosCultivo& datos, ResultadoAccionCliente& resultado) {
    auto cultivo = std::make_unique<Cultivo>(
            id_cultivo, zona, datos.fruto, datos.dias_crecimiento, datos.riegos_requeridos,
            datos.tolera_riego, datos.recosechable, datos.dias_recosecha);
    if (!jugador.retirar_objeto(casillero, 1)) {
        return false;
    }
    mundo.agregar_interactuable(std::move(cultivo));
    resultado.a_jugador(jugador.get_id(),
                        InventarioActualizadoMensaje{jugador.get_inventario_dto()});
    resultado.a_mapa(mundo.get_nombre(),
                     ObjetoAgregadoMensaje{id_cultivo, datos.fruto, zona.get_posicion().get_x(),
                                           zona.get_posicion().get_y(), EstadoObjeto::ETAPA_0});
    ++id_cultivo;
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
    if (mundo.interactuable_en_tile(tile_x, tile_y) != nullptr) {
        resultado.a_jugador(jugador.get_id(), MensajeChat{TipoChat::ERROR, "ERROR",
                                                          "Ya hay algo plantado en este lugar."});
        return false;
    }
    const std::optional<DatosCultivo> datos = datos_cultivo(semilla);
    if (!datos.has_value()) {
        return false;
    }
    return crear_cultivo(jugador, casillero, zona, *datos, resultado);
}

bool GestorGranja::regar_en(const Hitbox& zona, Jugador& jugador,
                            ResultadoAccionCliente& resultado) {
    for (const auto& [id, interactuable]: interactuables) {
        if (interactuable->get_hitbox().colisiona_con(zona)) {
            return interactuable->regar(jugador, resultado);
        }
    }
    return false;
}

uint8_t GestorGranja::contar_animales(TipoObjeto especie) const {
    uint8_t cantidad = 0;
    for (const auto& [id, interactuable]: interactuables) {
        if (interactuable->get_tipo() == TipoInteractuable::ANIMAL &&
            interactuable->get_subtipo() == especie) {
            ++cantidad;
        }
    }
    return cantidad;
}


bool GestorGranja::puede_agregar_animales(TipoObjeto especie, uint8_t cantidad) const {
    if (especie == TipoObjeto::VACA) {
        return contar_animales(especie) + cantidad <= MAX_VACAS_POR_GRANJA;
    }
    if (especie == TipoObjeto::GALLINA) {
        return contar_animales(especie) + cantidad <= MAX_GALLINAS_POR_GRANJA;
    }
    return false;
}

bool GestorGranja::animal_puede_ocupar(const Hitbox& hitbox_animal,
                                       uint32_t id_animal_actual) const {
    if (!mundo.get_mapa().puede_ocupar(hitbox_animal)) {
        return false;
    }
    for (const auto& [id, interactuable]: interactuables) {
        if (id != id_animal_actual && interactuable->bloquea() &&
            hitbox_animal.colisiona_con(interactuable->get_hitbox())) {
            return false;
        }
    }
    return true;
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
                mundo.eliminar_interactuable(id);
            }
            return false;
        }
        const float tamanio = static_cast<float>(TAMANIO_TILE);
        const Hitbox hitbox(posicion.value(), tamanio, tamanio);
        mundo.agregar_interactuable(std::make_unique<Animal>(id_animal, especie, hitbox));
        ids_creados.push_back(id_animal);
        ++id_animal;
    }
    return true;
}

bool GestorGranja::vender_animales(TipoObjeto especie, uint8_t cantidad,
                                   ResultadoAccionCliente& resultado) {
    if (!mundo.get_mapa().es_granja() || cantidad == 0 || contar_animales(especie) < cantidad) {
        return false;
    }
    std::vector<uint32_t> a_vender;
    for (const auto& [id, interactuable]: interactuables) {
        if (interactuable->get_tipo() == TipoInteractuable::ANIMAL &&
            interactuable->get_subtipo() == especie) {
            a_vender.push_back(id);
            if (a_vender.size() == cantidad) {
                break;
            }
        }
    }
    for (uint32_t id: a_vender) {
        resultado.a_mapa(mundo.get_nombre(), ObjetoEliminadoMensaje{id});
        mundo.eliminar_interactuable(id);
    }
    return a_vender.size() == cantidad;
}

void GestorGranja::cargar_cultivo(const DataCultivo& data) {
    const Hitbox hitbox(Posicion(data.x, data.y), TAMANIO_TILE, TAMANIO_TILE);
    auto cultivo = std::make_unique<Cultivo>(
            id_cultivo++, hitbox, data.fruto, data.dias_crecimiento, data.riegos_requeridos,
            data.tolera_riego, data.recosechable, data.dias_recosecha);
    cultivo->cargar_data(data);
    mundo.agregar_interactuable(std::move(cultivo));
}

void GestorGranja::cargar_animal(const DataAnimal& data) {
    const Hitbox hitbox(Posicion(data.x, data.y), TAMANIO_TILE, TAMANIO_TILE);
    auto animal = std::make_unique<Animal>(id_animal++, data.tipo, hitbox);
    animal->cargar_data(data);
    mundo.agregar_interactuable(std::move(animal));
}

void GestorGranja::cuidar_todos(TipoInteractuable tipo, Jugador& jugador,
                                ResultadoAccionCliente& resultado) {
    for (const auto& [id, interactuable]: interactuables) {
        if (interactuable->get_tipo() == tipo) {
            interactuable->cuidar(jugador, resultado);
        }
    }
}

bool GestorGranja::esta_en_sector_animal(const Hitbox& hitbox, TipoObjeto especie) const {
    const Posicion& posicion = hitbox.get_posicion();
    float x_min;
    float x_max;

    if (especie == TipoObjeto::GALLINA) {
        x_min = 3 * TAMANIO_TILE;
        x_max = 14 * TAMANIO_TILE;
    } else {
        x_min = 17 * TAMANIO_TILE;
        x_max = 34 * TAMANIO_TILE;
    }

    const float y_min = 32 * TAMANIO_TILE;
    const float y_max = 42 * TAMANIO_TILE;
    return posicion.get_x() >= x_min && posicion.get_y() >= y_min &&
           posicion.get_x() + hitbox.get_ancho() <= x_max &&
           posicion.get_y() + hitbox.get_alto() <= y_max;
}

std::vector<AnimalDTO> GestorGranja::get_animales_dto() const {
    std::vector<AnimalDTO> dtos;
    for (const auto& [id, interactuable]: interactuables) {
        const std::optional<AnimalDTO> animal = interactuable->get_animal_dto();
        if (animal) {
            dtos.push_back(*animal);
        }
    }
    return dtos;
}
