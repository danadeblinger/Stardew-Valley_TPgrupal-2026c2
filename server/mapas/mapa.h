#ifndef MAPA_H
#define MAPA_H

#include <string>
#include <vector>

#include <toml++/toml.hpp>

#include "../juego_modelo/hitbox.h"

#include "tile.h"

enum TipoObjetoEstatico {
    OBSTACULO_FISICO,  // Rocas, arboles, paredes, paredes, limites
    CAMA,
    COFRE,
    MUEBLE_DECORATIVO,
    PIEDRA_MINERAL,
    PUERTA_MAZMORRA
};

struct ObjetoEstatico {
    std::string nombre;  // Para identificar cofres o muebles de cada personaje
    Hitbox hitbox;
    TipoObjetoEstatico tipo;
    bool es_interactivo;
};

class Mapa {
private:
    int ancho_en_tiles;
    int alto_en_tiles;
    int tamano_tile;

    std::string nombre;
    std::vector<Tile> terreno;

    std::vector<ObjetoEstatico> objetos_estaticos;


    void cargar_mapa(const std::string& ruta_archivo);
    void cargar_tiles(const toml::table& config);
    void cargar_objetos_estaticos(const toml::table& config);

    const Tile& get_tile(int tile_x, int tile_y) const;

    bool esta_dentro_de_los_limites(const Hitbox& hitbox) const;
    bool tiles_son_transitables(const Hitbox& hitbox) const;

public:
    explicit Mapa(const std::string& ruta_archivo);
    bool hay_colision(const Hitbox& hitbox) const;
    bool puede_transitar(const Hitbox& hitbox) const;
};

#endif
