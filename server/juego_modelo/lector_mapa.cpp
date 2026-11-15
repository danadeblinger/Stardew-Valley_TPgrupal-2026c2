#include "lector_mapa.h"

#include <filesystem>
#include <stdexcept>
#include <string>
#include <utility>

#include "common/common_constantes.h"

LectorMapa::LectorMapa(const CatalogoTiles& catalogo): catalogo(catalogo) {}

float LectorMapa::leer_numero(const toml::table& tabla, std::string_view clave) const {
    return static_cast<float>(tabla[clave].value_or(0.0));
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


TipoEnemigo LectorMapa::leer_tipo_enemigo(const std::string& nombre) const {
    if (nombre == "esqueleto") {
        return TipoEnemigo::ESQUELETO;
    }
    if (nombre == "orco") {
        return TipoEnemigo::ORCO;
    }
    if (nombre == "calavera") {
        return TipoEnemigo::CALAVERA;
    }
    if (nombre == "vampiro") {
        return TipoEnemigo::VAMPIRO;
    }
    throw std::invalid_argument("Tipo de enemigo desconocido en el mapa: " + nombre);
}

TipoLlama LectorMapa::leer_tipo_llama(const std::string& nombre) const {
    if (nombre == "azul") {
        return TipoLlama::AZUL;
    }
    if (nombre == "verde") {
        return TipoLlama::VERDE;
    }
    throw std::invalid_argument("Tipo de llama desconocido en el mapa: " + nombre);
}

std::vector<SpawnEnemigo> LectorMapa::leer_spawns_enemigos(const toml::table& config) const {
    std::vector<SpawnEnemigo> spawns;
    const toml::array* lista = config["enemigo"].as_array();
    if (lista == nullptr) {
        return spawns;
    }
    for (const toml::node& nodo: *lista) {
        const toml::table& tabla = *nodo.as_table();
        const std::string tipo = tabla["tipo"].value_or(std::string());
        const std::string llama = tabla["llama"].value_or(std::string("azul"));
        const float x = leer_numero(tabla, "x");
        const float y = leer_numero(tabla, "y");
        const TipoEnemigo tipo_enemigo = leer_tipo_enemigo(tipo);

        std::optional<Posicion> pareja = std::nullopt;
        if (tipo_enemigo == TipoEnemigo::VAMPIRO) {
            pareja = Posicion(leer_numero(tabla, "pareja_x") * TAMANIO_TILE,
                              leer_numero(tabla, "pareja_y") * TAMANIO_TILE);
        }
        spawns.push_back(SpawnEnemigo{tipo_enemigo, leer_tipo_llama(llama),
                                      Posicion(x * TAMANIO_TILE, y * TAMANIO_TILE), pareja});
    }
    return spawns;
}

TipoObjeto LectorMapa::leer_tipo_trampa(const std::string& nombre) const {
    if (nombre == "pinches") {
        return TipoObjeto::TRAMPA_PINCHES;
    }
    if (nombre == "lanzallamas") {
        return TipoObjeto::TRAMPA_LANZALLAMAS;
    }
    throw std::invalid_argument("Tipo de trampa desconocido en el mapa: " + nombre);
}

std::vector<SpawnTrampa> LectorMapa::leer_spawns_trampas(const toml::table& config) const {
    std::vector<SpawnTrampa> spawns;
    const toml::array* lista = config["trampa"].as_array();
    if (lista == nullptr) {
        return spawns;
    }
    for (const toml::node& nodo: *lista) {
        const toml::table& tabla = *nodo.as_table();
        const std::string tipo = tabla["tipo"].value_or(std::string());
        spawns.push_back(SpawnTrampa{leer_tipo_trampa(tipo),
                                     Posicion(leer_numero(tabla, "x") * TAMANIO_TILE,
                                              leer_numero(tabla, "y") * TAMANIO_TILE)});
    }
    return spawns;
}

std::vector<SpawnCofre> LectorMapa::leer_spawns_cofres(const toml::table& config) const {
    std::vector<SpawnCofre> spawns;
    const toml::array* lista = config["cofre_oro"].as_array();
    if (lista == nullptr) {
        return spawns;
    }
    for (const toml::node& nodo: *lista) {
        const toml::table& tabla = *nodo.as_table();
        spawns.push_back(SpawnCofre{Posicion(leer_numero(tabla, "x") * TAMANIO_TILE,
                                             leer_numero(tabla, "y") * TAMANIO_TILE)});
    }
    return spawns;
}

std::vector<std::uint32_t> LectorMapa::leer_capa(const toml::table& config, std::string_view clave,
                                                 std::uint16_t ancho, std::uint16_t alto) const {
    std::vector<std::uint32_t> ids(static_cast<size_t>(ancho) * alto, 0);

    const toml::array* filas = config["capas"][clave.data()].as_array();
    if (filas == nullptr) {
        return ids;  // Capa ausente: todo en 0
    }

    if (filas->size() != alto) {
        throw std::runtime_error("Capa " + std::string(clave) + ": cantidad de filas incorrecta");
    }

    for (size_t y = 0; y < alto; ++y) {
        const toml::array* fila = (*filas)[y].as_array();
        if (fila == nullptr || fila->size() != ancho) {
            throw std::runtime_error("Capa " + std::string(clave) + ", fila " + std::to_string(y) +
                                     ": cantidad de columnas incorrecta");
        }
        for (size_t x = 0; x < ancho; ++x) {
            ids[y * ancho + x] = static_cast<std::uint32_t>((*fila)[x].value_or(0));
        }
    }
    return ids;
}

std::vector<Tile> LectorMapa::armar_tiles(const std::vector<uint32_t>& suelo,
                                          const std::vector<uint32_t>& decoracion,
                                          const std::vector<uint32_t>& techo, uint16_t ancho,
                                          uint16_t alto) const {
    std::vector<Tile> tiles(suelo.size());

    for (std::size_t i = 0; i < tiles.size(); ++i) {
        uint16_t x = static_cast<std::uint16_t>(i % ancho);
        uint16_t y = static_cast<std::uint16_t>(i / ancho);

        uint32_t id_s = suelo[i];
        uint32_t id_d = decoracion[i];
        uint32_t id_t = techo[i];

        tiles[i].id_suelo = id_s;
        tiles[i].id_decoracion = id_d;
        tiles[i].id_techos = id_t;


        if (id_s != 0) {
            const auto& info_suelo = catalogo.get_suelo(id_s);
            tiles[i].colision = info_suelo.colisiona;
            tiles[i].plantable = info_suelo.plantable;
            tiles[i].tile_al_cavar = info_suelo.al_cavar;
        }
        // Si este tile tiene una decoracion con colision, marcamos los tiles que ocupa esa
        // decoracion con true colision
        if (id_d != 0) {
            const auto& info_dec = catalogo.get_decoracion(id_d);
            if (info_dec.colisiona) {
                int col_inicio = static_cast<int>(x) + info_dec.offset_x;
                int fila_inicio = static_cast<int>(y) + info_dec.offset_y;

                for (int desplaz_fila = 0; desplaz_fila < info_dec.alto_tile; ++desplaz_fila) {
                    for (int desplaz_col = 0; desplaz_col < info_dec.ancho_tile; ++desplaz_col) {
                        int objetivo_x = col_inicio + desplaz_col;
                        int objetivo_y = fila_inicio + desplaz_fila;

                        // Validamos límites del mapa antes de marcar
                        if (objetivo_x >= 0 && objetivo_x < ancho && objetivo_y >= 0 &&
                            objetivo_y < alto) {
                            std::size_t idx_objetivo =
                                    static_cast<std::size_t>(objetivo_y) * ancho + objetivo_x;

                            tiles[idx_objetivo].colision = true;
                            tiles[idx_objetivo].plantable = false;
                        }
                    }
                }
            }
        }
    }

    return tiles;
}
Mapa LectorMapa::leer(const std::string& ruta) const {
    const toml::table config = toml::parse_file(ruta);

    const toml::table* tabla_mapa = config["mapa"].as_table();
    std::string nombre = tabla_mapa->at("nombre").value_or("");
    auto ancho = static_cast<std::uint16_t>(tabla_mapa->at("ancho").value_or(0));
    auto alto = static_cast<std::uint16_t>(tabla_mapa->at("alto").value_or(0));
    if (ancho == 0 || alto == 0) {
        throw std::runtime_error("Mapa '" + nombre + "': ancho y alto son necesarios");
    }

    TipoMapa tipo_mapa = static_cast<TipoMapa>(tabla_mapa->at("tipo").value_or(0));

    auto suelo = leer_capa(config, "suelo", ancho, alto);
    auto decoracion = leer_capa(config, "decoracion_ambiente", ancho, alto);
    auto techo = leer_capa(config, "techo", ancho, alto);

    std::vector<Tile> tiles = armar_tiles(suelo, decoracion, techo, ancho, alto);
    std::vector<Posicion> apariciones = leer_apariciones(config);
    std::vector<SpawnEnemigo> spawns = leer_spawns_enemigos(config);
    std::vector<SpawnTrampa> spawns_trampas = leer_spawns_trampas(config);
    std::vector<SpawnCofre> spawns_cofres = leer_spawns_cofres(config);

    return Mapa(nombre, tipo_mapa, ancho, alto, std::move(tiles), std::move(apariciones),
                std::move(spawns), std::move(spawns_trampas), std::move(spawns_cofres));
}
