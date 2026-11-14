#include "catalogo_tiles.h"

#include <filesystem>
#include <stdexcept>

#include <toml++/toml.hpp>

CatalogoTiles::CatalogoTiles() {
    suelos = cargar_tiles(std::string(RUTA_CONFIG_TILES) + "/tileset.toml", "tile");
    decoraciones = cargar_tiles(std::string(RUTA_CONFIG_TILES) + "/decoraciones_ambiente.toml",
                                "decoracion_ambiente");
}

std::unordered_map<uint32_t, InfoTile> CatalogoTiles::cargar_tiles(const std::string& ruta,
                                                                   const std::string& clave) {
    std::unordered_map<uint32_t, InfoTile> resultado;



    toml::table config = toml::parse_file(ruta);
    if (const toml::array* lista = config[clave].as_array()) {
        for (const auto& nodo: *lista) {
            const auto& t = *nodo.as_table();
            InfoTile info_tile;

            info_tile.id = static_cast<uint32_t>(t["id"].value_or(0));
            info_tile.nombre = t["nombre"].value_or("");
            info_tile.imagen = t["imagen"].value_or("");
            info_tile.colisiona = t["colisiona"].value_or(false);
            info_tile.plantable = t["plantable"].value_or(false);
            info_tile.al_cavar = static_cast<uint32_t>(t["al_cavar"].value_or(0));
            info_tile.ancho_tile = static_cast<uint16_t>(t["ancho_tile"].value_or(1));
            info_tile.alto_tile = static_cast<uint16_t>(t["alto_tile"].value_or(1));
            info_tile.offset_x = static_cast<int8_t>(t["offset_x"].value_or(0));
            info_tile.offset_y = static_cast<int8_t>(t["offset_y"].value_or(0));
            
            resultado.emplace(info_tile.id, info_tile);
        }
    }
    return resultado;
}

const InfoTile& CatalogoTiles::get_suelo(uint32_t id) const {
    auto it = suelos.find(id);
    return it->second;
}

const InfoTile& CatalogoTiles::get_decoracion(uint32_t id) const {
    auto it = decoraciones.find(id);
    return it->second;
}