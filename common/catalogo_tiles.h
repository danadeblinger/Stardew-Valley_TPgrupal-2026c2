#ifndef CATALOGO_TILES_H
#define CATALOGO_TILES_H

#include <algorithm>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

#include "common_constantes.h"
#include "parser_toml.h"

struct InfoTile {
    uint32_t id = 0;
    std::string nombre;
    std::string imagen;  // la usan el cliente y el editor
    bool colisiona = false;
    bool plantable = false;
    uint32_t al_cavar = 0;  // id en que se convierte con la pala (0 = no se puede cavar)

    uint16_t ancho_tile = 1;
    uint16_t alto_tile = 1;
    int8_t offset_x = 0;
    int8_t offset_y = 0;

    uint16_t hitbox_ancho = 0;
    uint16_t hitbox_alto = 0;
    int16_t hitbox_offset_x = 0;
    int16_t hitbox_offset_y = 0;
};


class CatalogoTiles {
private:
    ParserToml parser;
    std::unordered_map<uint32_t, InfoTile> suelos;
    std::unordered_map<uint32_t, InfoTile> decoraciones;

    std::unordered_map<uint32_t, InfoTile> cargar_tiles(const std::string& ruta,
                                                        const std::string& clave);
    static std::vector<uint32_t> ids_ordenados(
            const std::unordered_map<uint32_t, InfoTile>& tiles);

public:
    CatalogoTiles();

    const InfoTile& get_suelo(uint32_t id) const;
    const InfoTile& get_decoracion(uint32_t id) const;

    std::vector<uint32_t> get_ids_suelos() const;
    std::vector<uint32_t> get_ids_decoraciones() const;
};


#endif
