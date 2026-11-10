#include "lector_mapa.h"

#include <filesystem>
#include <utility>

#include "common/common_constantes.h"

float LectorMapa::leer_numero(const toml::table& tabla, std::string_view clave) const {
    return static_cast<float>(tabla[clave].value_or(0.0));
}

std::vector<TipoTerreno> LectorMapa::leer_terreno(const toml::table& config,
                                                  std::uint16_t& ancho_tiles,
                                                  std::uint16_t& alto_tiles) const {
    const toml::array* filas = config["tilemap"]["data"].as_array();
    const std::size_t ancho = filas->front().as_array()->size();

    std::vector<TipoTerreno> terreno;
    terreno.reserve(ancho * filas->size());

    for (const toml::node& fila_nodo: *filas) {
        for (const toml::node& celda: *fila_nodo.as_array()) {
            terreno.push_back(static_cast<TipoTerreno>(celda.value_or(std::int64_t{0})));
        }
    }

    ancho_tiles = static_cast<std::uint16_t>(ancho);
    alto_tiles = static_cast<std::uint16_t>(filas->size());
    return terreno;
}

std::vector<Obstaculo> LectorMapa::leer_obstaculos(const toml::table& config) const {
    std::vector<Obstaculo> obstaculos;

    const toml::array* lista = config["obstaculo"].as_array();
    if (lista == nullptr) {
        return obstaculos;  // un mapa sin obstaculos es valido
    }

    for (const toml::node& nodo: *lista) {
        const toml::table& tabla = *nodo.as_table();

        const int tipo = static_cast<int>(leer_numero(tabla, "tipo"));
        const float x = leer_numero(tabla, "x");
        const float y = leer_numero(tabla, "y");
        const float ancho = leer_numero(tabla, "ancho");
        const float alto = leer_numero(tabla, "alto");

        const Posicion posicion(x * TAMANIO_TILE, y * TAMANIO_TILE);
        const Hitbox hitbox{posicion, ancho * TAMANIO_TILE, alto * TAMANIO_TILE};
        obstaculos.push_back(Obstaculo{static_cast<TipoObstaculo>(tipo), hitbox});
    }
    return obstaculos;
}

std::vector<Posicion> LectorMapa::leer_apariciones(const toml::table& config) const {
    std::vector<Posicion> apariciones;

    for (const toml::node& nodo: *config["aparicion"].as_array()) {
        const toml::table& tabla = *nodo.as_table();
        const float x = leer_numero(tabla, "x");
        const float y = leer_numero(tabla, "y");
        apariciones.emplace_back(x * TAMANIO_TILE, y * TAMANIO_TILE);
    }
    return apariciones;
}

Mapa LectorMapa::leer(const std::string& ruta) const {
    const toml::table config = toml::parse_file(ruta);

    std::uint16_t ancho_tiles = 0;
    std::uint16_t alto_tiles = 0;
    std::vector<TipoTerreno> terreno = leer_terreno(config, ancho_tiles, alto_tiles);
    std::vector<Obstaculo> obstaculos = leer_obstaculos(config);
    std::vector<Posicion> apariciones = leer_apariciones(config);
    const std::string nombre = std::filesystem::path(ruta).stem().string();

    return Mapa(nombre, TipoMapa::PUEBLO, ancho_tiles, alto_tiles, std::move(terreno),
                std::move(obstaculos), std::move(apariciones));
}
