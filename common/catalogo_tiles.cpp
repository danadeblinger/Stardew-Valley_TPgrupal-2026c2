#include "catalogo_tiles.h"

#include <toml++/toml.hpp>

CatalogoTiles::CatalogoTiles() {
    suelos = cargar_tiles(std::string(RUTA_CONFIG_TILES) + "/tileset.toml", "tile");
    decoraciones = cargar_tiles(std::string(RUTA_CONFIG_TILES) + "/decoraciones_ambiente.toml",
                                "decoracion_ambiente");
}

std::unordered_map<uint32_t, InfoTile> CatalogoTiles::cargar_tiles(const std::string& ruta,
                                                                   const std::string& clave) {
    std::unordered_map<uint32_t, InfoTile> resultado;

    toml::table config = parser.parsear_archivo(ruta);
    if (const toml::array* lista = config[clave].as_array()) {
        for (const auto& nodo: *lista) {
            const auto* tabla = nodo.as_table();
            InfoTile info_tile;
            info_tile.id = parser.leer_uint32(*tabla, "id", 0);
            info_tile.nombre = parser.leer_string(*tabla, "nombre", "");
            info_tile.imagen = parser.leer_string(*tabla, "imagen", "");
            info_tile.colisiona = parser.leer_bool(*tabla, "colisiona", false);
            info_tile.plantable = parser.leer_bool(*tabla, "plantable", false);
            info_tile.al_cavar = parser.leer_uint32(*tabla, "al_cavar", 0);
            info_tile.ancho_tile = parser.leer_uint16(*tabla, "ancho_tile", 1);
            info_tile.alto_tile = parser.leer_uint16(*tabla, "alto_tile", 1);
            info_tile.offset_x = parser.leer_int8(*tabla, "offset_x", 0);
            info_tile.offset_y = parser.leer_int8(*tabla, "offset_y", 0);
            info_tile.hitbox_ancho = parser.leer_uint16(*tabla, "hitbox_ancho", 0);
            info_tile.hitbox_alto = parser.leer_uint16(*tabla, "hitbox_alto", 0);
            info_tile.hitbox_offset_x = parser.leer_int16(*tabla, "hitbox_offset_x", 0);
            info_tile.hitbox_offset_y = parser.leer_int16(*tabla, "hitbox_offset_y", 0);
            resultado.emplace(info_tile.id, info_tile);
        }
    }
    return resultado;
}

const InfoTile& CatalogoTiles::get_suelo(uint32_t id) const { return suelos.at(id); }

const InfoTile& CatalogoTiles::get_decoracion(uint32_t id) const { return decoraciones.at(id); }

std::vector<uint32_t> CatalogoTiles::ids_ordenados(
        const std::unordered_map<uint32_t, InfoTile>& tiles) {
    std::vector<uint32_t> ids;
    ids.reserve(tiles.size());
    std::transform(tiles.begin(), tiles.end(), std::back_inserter(ids),
                   [](const auto& par) { return par.first; });
    std::sort(ids.begin(), ids.end());
    return ids;
}

std::vector<uint32_t> CatalogoTiles::get_ids_suelos() const { return ids_ordenados(suelos); }

std::vector<uint32_t> CatalogoTiles::get_ids_decoraciones() const {
    return ids_ordenados(decoraciones);
}
