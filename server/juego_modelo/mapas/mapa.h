#ifndef MAPA_H
#define MAPA_H

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "common/common_constantes.h"
#include "common/common_dtos.h"
#include "server/juego_modelo/hitbox.h"
#include "server/juego_modelo/mapas/tile.h"

enum class TipoMapa : uint8_t { GRANJA, PUEBLO, CAVERNA, INTERIOR_CABANA };


// Donde aparece un enemigo al crearse el mundo de este mapa
struct SpawnEnemigo {
    TipoEnemigo tipo;
    TipoLlama llama;  // solo importa para la calavera
    Posicion posicion;
    std::optional<Posicion> posicion_pareja;  // donde nace el vampiro (la vampira nace en posicion)
};

struct SpawnTrampa {
    TipoObjeto tipo;
    Posicion posicion;
};

struct SpawnCofre {
    Posicion posicion;
};

struct SpawnNpc {
    TipoObjeto tipo;
    Posicion posicion;
};

struct Portal {
    Hitbox zona;                
    std::string mapa_destino;   
    Posicion llegada;  
};


class Mapa {
private:
    std::string nombre;
    TipoMapa tipo;
    uint16_t ancho_tiles;
    uint16_t alto_tiles;
    std::vector<Tile> tiles;
    std::vector<Posicion> apariciones;  // en pixeles
    std::vector<SpawnEnemigo> spawns_enemigos;
    std::vector<Portal> portales;
    std::vector<SpawnTrampa> spawns_trampas;
    std::vector<SpawnCofre> spawns_cofres;
    std::vector<SpawnNpc> spawns_npcs;

    bool es_posicion_valida(const Posicion& posicion, float ancho, float alto) const;
    bool tiles_son_transitables(const Hitbox& hitbox) const;

public:
    Mapa(std::string nombre, TipoMapa tipo, uint16_t ancho_tiles, uint16_t alto_tiles,
         std::vector<Tile> tiles, std::vector<Posicion> apariciones,
         std::vector<SpawnEnemigo> spawns_enemigos, std::vector<Portal> portales, std::vector<SpawnTrampa> spawns_trampas,
         std::vector<SpawnCofre> spawns_cofres, std::vector<SpawnNpc> spawns_npcs);

    const std::string& get_nombre() const;
    const std::vector<SpawnEnemigo>& get_spawns_enemigos() const;
    const std::vector<SpawnTrampa>& get_spawns_trampas() const;
    const std::vector<SpawnCofre>& get_spawns_cofres() const;
    const std::vector<SpawnNpc>& get_spawns_npcs() const;

    bool es_granja() const;
    uint16_t get_ancho_tiles() const;
    uint16_t get_alto_tiles() const;

    // Si es un mapa que es distinto por jugador (granja e interior de la cabaña) da true
    bool es_por_jugador() const;

    bool esta_dentro_de_los_limites(const Hitbox& hitbox) const;
    bool tile_esta_dentro_de_los_limites(uint16_t tile_x, uint16_t tile_y) const;

    // true si la hitbox entra en el mapa y pisa solo tiles transitables
    bool puede_ocupar(const Hitbox& hitbox) const;
    
    //Devuelve un portal si hay un portal en ese tile sino devuelve nullptr

    const Portal* portal_en(const Hitbox& hitbox) const;
    
    const Tile& get_tile(uint16_t tile_x, uint16_t tile_y) const;
    void establecer_suelo(uint16_t tile_x, uint16_t tile_y, uint32_t nuevo_id_suelo,
                          bool es_plantable);

    std::size_t cantidad_de_apariciones() const;
    Posicion get_aparicion(std::size_t indice) const;

    MapaDatosDTO get_dto() const;
};

#endif
