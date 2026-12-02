#ifndef LECTOR_MAPA_H
#define LECTOR_MAPA_H

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

#include <toml++/toml.hpp>

#include "common/catalogo_tiles.h"
#include "common/common_constantes.h"
#include "common/parser_toml.h"

#include "mapa.h"

// En el archivo las coordenadas y medidas estan en tiles; el Mapa trabaja en pixeles, realizamos la
// conversion aca.

class LectorMapa {
private:
    const CatalogoTiles& catalogo;
    ParserToml parser;

    Posicion leer_posicion_tiles(const toml::table& tabla) const;

    std::vector<uint32_t> leer_capa(const toml::table& config, std::string_view clave,
                                    uint16_t ancho, uint16_t alto) const;

    void aplicar_info_suelo(Tile& tile, uint32_t id) const;
    void aplicar_colision_decoracion(std::vector<Tile>& tiles,
                                     std::vector<Hitbox>& colisiones_decoracion, uint16_t x,
                                     uint16_t y, uint32_t id_decoracion, uint16_t ancho,
                                     uint16_t alto) const;
    std::vector<Tile> armar_tiles(const std::vector<uint32_t>& suelo,
                                  const std::vector<uint32_t>& suelo_detalles,
                                  const std::vector<uint32_t>& decoracion,
                                  const std::vector<uint32_t>& techo,
                                  std::vector<Hitbox>& colisiones_decoracion, uint16_t ancho,
                                  uint16_t alto) const;
    std::vector<Portal> leer_portales(const toml::table& config) const;
    std::vector<Posicion> leer_apariciones(const toml::table& config) const;

    std::vector<SpawnEnemigo> leer_spawns_enemigos(const toml::table& config) const;
    std::vector<SpawnTrampa> leer_spawns_trampas(const toml::table& config) const;
    std::vector<SpawnCofre> leer_spawns_cofres(const toml::table& config) const;
    std::vector<SpawnNpc> leer_spawns_npcs(const toml::table& config) const;
    std::vector<SpawnMineral> leer_spawns_minerales(const toml::table& config) const;
    std::vector<SpawnSetComunitario> leer_spawns_sets(const toml::table& config) const;
    std::vector<SpawnCama> leer_spawns_camas(const toml::table& config) const;
    IdSet leer_id_set(const std::string& nombre) const;

    TipoObjeto leer_tipo_trampa(const std::string& nombre) const;
    TipoEnemigo leer_tipo_enemigo(const std::string& nombre) const;
    TipoLlama leer_tipo_llama(const std::string& nombre) const;
    TipoObjeto leer_tipo_npc(const std::string& nombre) const;
    TipoObjeto leer_tipo_mineral(const std::string& nombre) const;

public:
    explicit LectorMapa(const CatalogoTiles& catalogo);
    Mapa leer(const std::string& ruta) const;
};

#endif
