#ifndef MAPA_H
#define MAPA_H

#include <cstdint>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "common/common_constantes.h"
#include "common/common_dtos.h"
#include "server/juego_modelo/entidades/hitbox.h"
#include "server/juego_modelo/mapas/estructura/spawns.h"
#include "server/juego_modelo/mapas/estructura/tile.h"
#include "server/persistencia/datos_persistencia.h"

enum class TipoMapa : uint8_t { GRANJA, PUEBLO, CAVERNA, INTERIOR_CABANA, INTERIOR_PUEBLO_CASA };

class Mapa {
private:
    std::string nombre;
    TipoMapa tipo;
    uint16_t ancho_tiles;
    uint16_t alto_tiles;
    std::vector<Tile> tiles;
    std::vector<Posicion> apariciones;
    std::vector<SpawnEnemigo> spawns_enemigos;
    std::vector<Portal> portales;
    std::vector<SpawnTrampa> spawns_trampas;
    std::vector<SpawnCofre> spawns_cofres;
    std::vector<SpawnNpc> spawns_npcs;
    std::vector<SpawnMineral> spawns_minerales;
    std::vector<SpawnSetComunitario> spawns_sets;
    std::vector<SpawnCama> spawns_camas;
    std::vector<Hitbox> colisiones_decoracion;

    std::set<std::pair<uint16_t, uint16_t>> tiles_modificados;  // Sirve para la persistencia

    bool es_posicion_valida(const Posicion& posicion, float ancho, float alto) const;
    bool tiles_son_transitables(const Hitbox& hitbox) const;
    std::size_t indice(uint16_t tile_x, uint16_t tile_y) const;

public:
    Mapa(std::string nombre, TipoMapa tipo, uint16_t ancho_tiles, uint16_t alto_tiles,
         std::vector<Tile> tiles, std::vector<Posicion> apariciones,
         std::vector<SpawnEnemigo> spawns_enemigos, std::vector<Portal> portales,
         std::vector<SpawnTrampa> spawns_trampas, std::vector<SpawnCofre> spawns_cofres,
         std::vector<SpawnNpc> spawns_npcs, std::vector<SpawnMineral> spawns_minerales,
         std::vector<SpawnSetComunitario> spawns_sets, std::vector<SpawnCama> spawns_camas,
         std::vector<Hitbox> colisiones_decoracion);

    const std::string& get_nombre() const;
    const std::vector<SpawnEnemigo>& get_spawns_enemigos() const;
    const std::vector<SpawnTrampa>& get_spawns_trampas() const;
    const std::vector<SpawnCofre>& get_spawns_cofres() const;
    const std::vector<SpawnNpc>& get_spawns_npcs() const;
    const std::vector<SpawnMineral>& get_spawns_minerales() const;
    const std::vector<SpawnSetComunitario>& get_spawns_sets() const;
    const std::vector<SpawnCama>& get_spawns_camas() const;
    const std::vector<Portal>& get_portales() const;

    bool es_granja() const;
    uint16_t get_ancho_tiles() const;
    uint16_t get_alto_tiles() const;

    bool esta_dentro_de_los_limites(const Hitbox& hitbox) const;
    bool tile_esta_dentro_de_los_limites(uint16_t tile_x, uint16_t tile_y) const;

    // true si la hitbox entra en el mapa y pisa solo tiles transitables
    bool puede_ocupar(const Hitbox& hitbox) const;

    // Devuelve un portal si hay un portal en ese tile sino devuelve nullptr
    const Portal* portal_en(const Hitbox& hitbox) const;

    const Tile& get_tile(uint16_t tile_x, uint16_t tile_y) const;
    void establecer_suelo(uint16_t tile_x, uint16_t tile_y, uint32_t nuevo_id_suelo,
                          bool es_plantable);

    MapaDatosDTO get_dto() const;

    bool es_caverna() const;

    bool es_interior_cabana() const;

    bool permite_decorar() const;

    std::size_t cantidad_de_apariciones() const;
    Posicion get_aparicion(std::size_t indice) const;
    bool es_persistente() const;

    std::optional<Hitbox> get_zona_escalera() const;
    std::vector<DataTileModificado> obtener_tiles_modificados() const;
};

#endif
