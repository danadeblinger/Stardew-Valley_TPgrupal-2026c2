#include "mapa.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

Mapa::Mapa(std::string nombre, TipoMapa tipo, uint16_t ancho_tiles, uint16_t alto_tiles,
           std::vector<Tile> tiles, std::vector<Posicion> apariciones,
           std::vector<SpawnEnemigo> spawns_enemigos, std::vector<Portal> portales,
           std::vector<SpawnTrampa> spawns_trampas, std::vector<SpawnCofre> spawns_cofres,
           std::vector<SpawnNpc> spawns_npcs, std::vector<SpawnMineral> spawns_minerales,
           std::vector<SpawnSetComunitario> spawns_sets, std::vector<SpawnCama> spawns_camas,  std::vector<Hitbox> colisiones_decoracion):
        nombre(std::move(nombre)),
        tipo(tipo),
        ancho_tiles(ancho_tiles),
        alto_tiles(alto_tiles),
        tiles(std::move(tiles)),
        apariciones(std::move(apariciones)),
        spawns_enemigos(std::move(spawns_enemigos)),
        portales(std::move(portales)),
        spawns_trampas(std::move(spawns_trampas)),
        spawns_cofres(std::move(spawns_cofres)),
        spawns_npcs(std::move(spawns_npcs)),
        spawns_minerales(std::move(spawns_minerales)),
        spawns_sets(std::move(spawns_sets)),
        spawns_camas(std::move(spawns_camas)),
        colisiones_decoracion(std::move(colisiones_decoracion)) {
    if (this->tiles.size() != static_cast<std::size_t>(ancho_tiles) * alto_tiles) {
        throw std::invalid_argument("Mapa '" + this->nombre + "': la cantidad de tiles no coincide con ancho x alto");
    }
    
}

const std::string& Mapa::get_nombre() const { return nombre; }

const std::vector<SpawnEnemigo>& Mapa::get_spawns_enemigos() const { return spawns_enemigos; }

const std::vector<SpawnTrampa>& Mapa::get_spawns_trampas() const { return spawns_trampas; }

const std::vector<SpawnCofre>& Mapa::get_spawns_cofres() const { return spawns_cofres; }

const std::vector<SpawnNpc>& Mapa::get_spawns_npcs() const { return spawns_npcs; }

const std::vector<SpawnMineral>& Mapa::get_spawns_minerales() const { return spawns_minerales; }

const std::vector<SpawnSetComunitario>& Mapa::get_spawns_sets() const { return spawns_sets; }

const std::vector<SpawnCama>& Mapa::get_spawns_camas() const { return spawns_camas; }

const std::vector<Portal>& Mapa::get_portales() const { return portales; }

bool Mapa::es_granja() const { return tipo == TipoMapa::GRANJA; }

uint16_t Mapa::get_ancho_tiles() const { return ancho_tiles; }

uint16_t Mapa::get_alto_tiles() const { return alto_tiles; }

std::size_t Mapa::indice(uint16_t tile_x, uint16_t tile_y) const {
    if (!tile_esta_dentro_de_los_limites(tile_x, tile_y)) {
        throw std::out_of_range("Tile fuera de los limites del mapa '" + nombre + "'");
    }
    return static_cast<std::size_t>(tile_y) * ancho_tiles + static_cast<std::size_t>(tile_x);
}

bool Mapa::es_posicion_valida(const Posicion& posicion, float ancho, float alto) const {
    const float ancho_mapa = static_cast<float>(ancho_tiles * TAMANIO_TILE);
    const float alto_mapa = static_cast<float>(alto_tiles * TAMANIO_TILE);

    return posicion.get_x() >= 0 && posicion.get_y() >= 0 &&
           posicion.get_x() + ancho <= ancho_mapa && posicion.get_y() + alto <= alto_mapa;
}

bool Mapa::esta_dentro_de_los_limites(const Hitbox& hitbox) const {
    return es_posicion_valida(hitbox.get_posicion(), hitbox.get_ancho(), hitbox.get_alto());
}

bool Mapa::tile_esta_dentro_de_los_limites(uint16_t tile_x, uint16_t tile_y) const {
    return tile_x < ancho_tiles && tile_y < alto_tiles;
}

const Tile& Mapa::get_tile(uint16_t tile_x, uint16_t tile_y) const {
    return tiles[indice(tile_x, tile_y)];
}

void Mapa::establecer_suelo(uint16_t tile_x, uint16_t tile_y, uint32_t nuevo_id_suelo,
                            bool es_plantable) {
    Tile& tile = tiles[indice(tile_x, tile_y)];
    tile.id_suelo_detalles = nuevo_id_suelo;
    tile.plantable = es_plantable;
    tiles_modificados.insert({tile_x, tile_y});
}
// Comprueba que todos los tiles que ocupa la hitbox no tengan colisión.
bool Mapa::tiles_son_transitables(const Hitbox& hitbox) const {
    const Posicion& posicion = hitbox.get_posicion();

    const uint16_t tile_x_inicial = static_cast<uint16_t>(posicion.get_x() / TAMANIO_TILE);
    const uint16_t tile_y_inicial = static_cast<uint16_t>(posicion.get_y() / TAMANIO_TILE);

    const uint16_t tile_x_final = static_cast<uint16_t>(std::ceil(
                                          (posicion.get_x() + hitbox.get_ancho()) / TAMANIO_TILE)) -
                                  1;
    const uint16_t tile_y_final = static_cast<uint16_t>(std::ceil(
                                          (posicion.get_y() + hitbox.get_alto()) / TAMANIO_TILE)) -
                                  1;

    for (uint16_t tile_y = tile_y_inicial; tile_y <= tile_y_final; ++tile_y) {
        for (uint16_t tile_x = tile_x_inicial; tile_x <= tile_x_final; ++tile_x) {
            if (get_tile(tile_x, tile_y).colision) {
                return false;
            }
        }
    }
    return true;
}

bool Mapa::puede_ocupar(const Hitbox& hitbox) const {
    return esta_dentro_de_los_limites(hitbox) && tiles_son_transitables(hitbox) &&
           std::none_of(colisiones_decoracion.begin(), colisiones_decoracion.end(),
                        [&hitbox](const Hitbox& obstaculo) {
                            return hitbox.colisiona_con(obstaculo);
                        });
}

const Portal* Mapa::portal_en(const Hitbox& hitbox) const {
    const auto it = std::find_if(portales.begin(), portales.end(),
                                 [&hitbox](const Portal& portal) {
                                     return hitbox.colisiona_con(portal.zona);
                                 });
    return it == portales.end() ? nullptr : &(*it);
}

bool Mapa::es_persistente() const { return permite_decorar(); }

MapaDatosDTO Mapa::get_dto() const {
    MapaDatosDTO dto;
    dto.nombre = nombre;
    dto.ancho_tiles = ancho_tiles;
    dto.alto_tiles = alto_tiles;

    dto.suelo.reserve(tiles.size());
    dto.suelo_detalles.reserve(tiles.size());
    dto.decoracion.reserve(tiles.size());
    dto.techo.reserve(tiles.size());

    for (const auto& tile: tiles) {
        dto.suelo.push_back(tile.id_suelo);
        dto.suelo_detalles.push_back(tile.id_suelo_detalles);
        dto.decoracion.push_back(tile.id_decoracion);
        dto.techo.push_back(tile.id_techos);
    }

    return dto;
}
bool Mapa::es_caverna() const { return tipo == TipoMapa::CAVERNA; }

bool Mapa::es_interior_cabana() const { return tipo == TipoMapa::INTERIOR_CABANA; }

bool Mapa::permite_decorar() const { return es_granja() || es_interior_cabana(); }

std::optional<Hitbox> Mapa::get_zona_escalera() const {
    const auto it = std::find_if(portales.begin(), portales.end(),
    [](const Portal& portal) { 
        return portal.es_escalera; 
    });
    if (it == portales.end()) {
    return std::nullopt;
    }
    return it->zona;
}

std::size_t Mapa::cantidad_de_apariciones() const { return apariciones.size(); }

Posicion Mapa::get_aparicion(std::size_t indice) const { return apariciones.at(indice); }


std::vector<DataTileModificado> Mapa::obtener_tiles_modificados() const {
    std::vector<DataTileModificado> resultado;
    resultado.reserve(tiles_modificados.size());

    for (const auto& [x, y] : tiles_modificados) {
        const Tile& tile = get_tile(x, y);
        resultado.push_back(DataTileModificado{x, y, tile.id_suelo_detalles, tile.plantable});
    }
    return resultado;
}