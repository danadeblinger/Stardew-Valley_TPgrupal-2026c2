#include "lector_mapa.h"

#include <stdexcept>
#include <string>
#include <utility>

#include "common/common_constantes.h"

LectorMapa::LectorMapa(const CatalogoTiles& catalogo): catalogo(catalogo), parser() {}

Posicion LectorMapa::leer_posicion_tiles(const toml::table& tabla) const {
    const float x = parser.leer_float(tabla, "x", 0.0f);
    const float y = parser.leer_float(tabla, "y", 0.0f);
    return Posicion(x * TAMANIO_TILE, y * TAMANIO_TILE);
}

std::vector<Posicion> LectorMapa::leer_apariciones(const toml::table& config) const {
    std::vector<Posicion> apariciones;
    for (const toml::table* tabla: parser.leer_tablas(config, "aparicion")) {
        // cppcheck-suppress useStlAlgorithm
        apariciones.push_back(leer_posicion_tiles(*tabla));
    }
    return apariciones;
}

std::vector<Portal> LectorMapa::leer_portales(const toml::table& config) const {
    std::vector<Portal> portales;
    for (const toml::table* tabla: parser.leer_tablas(config, "portal")) {
        const Posicion pos_portal = leer_posicion_tiles(*tabla);
        const uint8_t ancho = parser.leer_uint8(*tabla, "ancho", 0);
        const uint8_t alto = parser.leer_uint8(*tabla, "alto", 0);

        const std::string mapa_destino = parser.leer_string(*tabla, "destino", "");
        const float destino_x = parser.leer_float(*tabla, "destino_x", 0.0f);
        const float destino_y = parser.leer_float(*tabla, "destino_y", 0.0f);
        const Posicion posicion_llegada(destino_x * TAMANIO_TILE, destino_y * TAMANIO_TILE);
        const bool es_escalera = parser.leer_bool(*tabla, "escalera", false);

        Hitbox zona_portal(pos_portal, ancho * TAMANIO_TILE, alto * TAMANIO_TILE);
        portales.push_back(Portal{zona_portal, mapa_destino, posicion_llegada, es_escalera});
    }
    return portales;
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

TipoObjeto LectorMapa::leer_tipo_npc(const std::string& nombre) const {
    if (nombre == "marnie") {
        return TipoObjeto::NPC_MARNIE;
    }
    if (nombre == "clint") {
        return TipoObjeto::NPC_CLINT;
    }
    if (nombre == "pierre") {
        return TipoObjeto::NPC_PIERRE;
    }
    if (nombre == "robin") {
        return TipoObjeto::NPC_ROBIN;
    }
    throw std::invalid_argument("Tipo de npc desconocido en el mapa: " + nombre);
}

std::vector<SpawnNpc> LectorMapa::leer_spawns_npcs(const toml::table& config) const {
    std::vector<SpawnNpc> spawns;
    for (const toml::table* tabla: parser.leer_tablas(config, "npc")) {
        const std::string tipo = parser.leer_string(*tabla, "tipo", "");
        spawns.push_back(SpawnNpc{leer_tipo_npc(tipo), leer_posicion_tiles(*tabla)});
    }
    return spawns;
}

std::vector<SpawnEnemigo> LectorMapa::leer_spawns_enemigos(const toml::table& config) const {
    std::vector<SpawnEnemigo> spawns;
    for (const toml::table* tabla: parser.leer_tablas(config, "enemigo")) {
        const std::string tipo = parser.leer_string(*tabla, "tipo", "");
        const std::string llama = parser.leer_string(*tabla, "llama", "azul");
        const Posicion pos = leer_posicion_tiles(*tabla);
        const TipoEnemigo tipo_enemigo = leer_tipo_enemigo(tipo);

        std::optional<Posicion> pareja = std::nullopt;
        if (tipo_enemigo == TipoEnemigo::VAMPIRO) {
            const float pareja_x = parser.leer_float(*tabla, "pareja_x", 0.0f);
            const float pareja_y = parser.leer_float(*tabla, "pareja_y", 0.0f);
            pareja = Posicion(pareja_x * TAMANIO_TILE, pareja_y * TAMANIO_TILE);
        }
        spawns.push_back(SpawnEnemigo{tipo_enemigo, leer_tipo_llama(llama), pos, pareja});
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
    for (const toml::table* tabla: parser.leer_tablas(config, "trampa")) {
        const std::string tipo = parser.leer_string(*tabla, "tipo", "");
        spawns.push_back(SpawnTrampa{leer_tipo_trampa(tipo), leer_posicion_tiles(*tabla),
                                     Direccion::ARRIBA});
    }
    return spawns;
}

std::vector<SpawnCofre> LectorMapa::leer_spawns_cofres(const toml::table& config) const {
    std::vector<SpawnCofre> spawns;
    for (const toml::table* tabla: parser.leer_tablas(config, "cofre_oro")) {
        // cppcheck-suppress useStlAlgorithm
        spawns.push_back(SpawnCofre{leer_posicion_tiles(*tabla)});
    }
    return spawns;
}

TipoObjeto LectorMapa::leer_tipo_mineral(const std::string& nombre) const {
    if (nombre == "carbon") {
        return TipoObjeto::CARBON;
    }
    if (nombre == "lapislazuli") {
        return TipoObjeto::LAPISLAZULI;
    }
    if (nombre == "plata") {
        return TipoObjeto::PLATA;
    }
    if (nombre == "oro") {
        return TipoObjeto::ORO;
    }
    throw std::invalid_argument("Tipo de mineral desconocido en el mapa: " + nombre);
}

std::vector<SpawnMineral> LectorMapa::leer_spawns_minerales(const toml::table& config) const {
    std::vector<SpawnMineral> spawns;
    for (const toml::table* tabla: parser.leer_tablas(config, "mineral")) {
        const std::string tipo = parser.leer_string(*tabla, "tipo", "");
        spawns.push_back(SpawnMineral{leer_tipo_mineral(tipo), leer_posicion_tiles(*tabla)});
    }
    return spawns;
}

std::vector<SpawnCama> LectorMapa::leer_spawns_camas(const toml::table& config) const {
    std::vector<SpawnCama> spawns;
    for (const toml::table* tabla: parser.leer_tablas(config, "cama")) {
        const float ancho = parser.leer_float(*tabla, "ancho", 1.0f);
        const float alto = parser.leer_float(*tabla, "alto", 1.0f);
        const Posicion posicion = leer_posicion_tiles(*tabla);

        spawns.push_back(SpawnCama{Hitbox(posicion, ancho * TAMANIO_TILE, alto * TAMANIO_TILE)});
    }
    return spawns;
}

IdSet LectorMapa::leer_id_set(const std::string& nombre) const {
    if (nombre == ARCHIVO_SET_CULTIVOS) {
        return IdSet::CULTIVOS;
    }
    if (nombre == ARCHIVO_SET_METALES) {
        return IdSet::METALES;
    }
    if (nombre == ARCHIVO_SET_ANIMALES) {
        return IdSet::ANIMALES;
    }
    if (nombre == ARCHIVO_SET_PELEA) {
        return IdSet::PELEA;
    }
    if (nombre == ARCHIVO_SET_DINERO) {
        return IdSet::DINERO;
    }
    throw std::invalid_argument("Set comunitario desconocido en el mapa: " + nombre);
}


std::vector<SpawnSetComunitario> LectorMapa::leer_spawns_sets(const toml::table& config) const {
    std::vector<SpawnSetComunitario> spawns;
    for (const toml::table* tabla: parser.leer_tablas(config, "set_comunitario")) {
        const std::string set = parser.leer_string(*tabla, "set", "");
        const float ancho = parser.leer_float(*tabla, "ancho", 1.0f);
        const float alto = parser.leer_float(*tabla, "alto", 1.0f);
        const Posicion posicion = leer_posicion_tiles(*tabla);

        spawns.push_back(SpawnSetComunitario{
                leer_id_set(set), Hitbox(posicion, ancho * TAMANIO_TILE, alto * TAMANIO_TILE)});
    }
    return spawns;
}

std::vector<std::uint32_t> LectorMapa::leer_capa(const toml::table& config, std::string_view clave,
                                                 std::uint16_t ancho, std::uint16_t alto) const {
    std::vector<std::uint32_t> ids(static_cast<size_t>(ancho) * alto, 0);

    const toml::table* tabla_capas = config["capas"].as_table();
    if (tabla_capas == nullptr) {
        return ids;
    }

    const toml::array* filas = (*tabla_capas)[clave].as_array();
    if (filas == nullptr) {
        return ids;  // Capa ausente: todo en 0
    }

    if (filas->size() != alto) {
        throw std::runtime_error("Error del Servidor: Capa " + std::string(clave) +
                                 " cantidad de filas incorrecta");
    }

    for (size_t y = 0; y < alto; ++y) {
        const toml::array* fila = (*filas)[y].as_array();
        if (fila == nullptr || fila->size() != ancho) {
            throw std::runtime_error("Error del Servidor: Capa " + std::string(clave) + ", fila " +
                                     std::to_string(y) + " cantidad de columnas incorrecta");
        }
        for (size_t x = 0; x < ancho; ++x) {
            ids[y * ancho + x] =
                    static_cast<std::uint32_t>((*fila)[x].value_or(static_cast<std::int64_t>(0)));
        }
    }
    return ids;
}

void LectorMapa::aplicar_info_suelo(Tile& tile, uint32_t id) const {
    if (id == 0) {
        return;
    }
    const auto& info_suelo = catalogo.get_suelo(id);
    tile.colision = info_suelo.colisiona;
    tile.plantable = info_suelo.plantable;
    tile.tile_al_cavar = info_suelo.al_cavar;
}

void LectorMapa::aplicar_colision_decoracion(std::vector<Tile>& tiles,
                                             std::vector<Hitbox>& colisiones_decoracion, uint16_t x,
                                             uint16_t y, uint32_t id_decoracion, uint16_t ancho,
                                             uint16_t alto) const {
    if (id_decoracion == 0) {
        return;
    }
    const auto& info_dec = catalogo.get_decoracion(id_decoracion);
    const int col_inicio = static_cast<int>(x) + info_dec.offset_x;
    const int fila_inicio = static_cast<int>(y) + info_dec.offset_y;

    for (int desplaz_fila = 0; desplaz_fila < info_dec.alto_tile; ++desplaz_fila) {
        for (int desplaz_col = 0; desplaz_col < info_dec.ancho_tile; ++desplaz_col) {
            const int objetivo_x = col_inicio + desplaz_col;
            const int objetivo_y = fila_inicio + desplaz_fila;

            if (objetivo_x >= 0 && objetivo_x < ancho && objetivo_y >= 0 && objetivo_y < alto) {
                const std::size_t idx_objetivo =
                        static_cast<std::size_t>(objetivo_y) * ancho + objetivo_x;
                tiles[idx_objetivo].plantable = info_dec.plantable;
            }
        }
    }

    if (!info_dec.colisiona) {
        return;
    }

    const float ancho_hb = (info_dec.hitbox_ancho > 0) ?
                                   static_cast<float>(info_dec.hitbox_ancho) :
                                   static_cast<float>(info_dec.ancho_tile * TAMANIO_TILE);
    const float alto_hb = (info_dec.hitbox_alto > 0) ?
                                  static_cast<float>(info_dec.hitbox_alto) :
                                  static_cast<float>(info_dec.alto_tile * TAMANIO_TILE);

    const float hx = static_cast<float>(col_inicio * TAMANIO_TILE + info_dec.hitbox_offset_x);
    const float hy = static_cast<float>(fila_inicio * TAMANIO_TILE + info_dec.hitbox_offset_y);
    colisiones_decoracion.emplace_back(Posicion(hx, hy), ancho_hb, alto_hb);
}

std::vector<Tile> LectorMapa::armar_tiles(const std::vector<uint32_t>& suelo,
                                          const std::vector<uint32_t>& suelo_detalles,
                                          const std::vector<uint32_t>& decoracion,
                                          const std::vector<uint32_t>& techo,
                                          std::vector<Hitbox>& colisiones_decoracion,
                                          uint16_t ancho, uint16_t alto) const {
    std::vector<Tile> tiles(suelo.size());

    // Primero el suelo de todos los tiles
    for (std::size_t i = 0; i < tiles.size(); ++i) {
        tiles[i].id_suelo = suelo[i];
        tiles[i].id_suelo_detalles = suelo_detalles[i];
        tiles[i].id_decoracion = decoracion[i];
        tiles[i].id_techos = techo[i];

        aplicar_info_suelo(tiles[i], suelo[i]);
        aplicar_info_suelo(tiles[i], suelo_detalles[i]);
    }

    // Despues las decoraciones, que modifican tiles vecinos
    for (std::size_t i = 0; i < tiles.size(); ++i) {
        const uint16_t x = static_cast<std::uint16_t>(i % ancho);
        const uint16_t y = static_cast<std::uint16_t>(i / ancho);
        aplicar_colision_decoracion(tiles, colisiones_decoracion, x, y, decoracion[i], ancho, alto);
    }

    return tiles;
}
Mapa LectorMapa::leer(const std::string& ruta) const {
    const toml::table config = parser.parsear_archivo(ruta);
    const toml::table* tabla_mapa = config["mapa"].as_table();
    if (tabla_mapa == nullptr) {
        throw std::runtime_error("El archivo " + ruta + " no tiene la seccion [mapa]");
    }

    const std::string nombre = parser.leer_string(*tabla_mapa, "nombre", "");
    uint16_t ancho = parser.leer_uint16(*tabla_mapa, "ancho", 0);
    uint16_t alto = parser.leer_uint16(*tabla_mapa, "alto", 0);
    if (ancho == 0 || alto == 0) {
        throw std::runtime_error("Error del Servidor: Mapa '" + nombre +
                                 "' ancho y alto son requeridos");
    }

    const TipoMapa tipo_mapa = static_cast<TipoMapa>(parser.leer_uint32(*tabla_mapa, "tipo", 0));

    auto suelo = leer_capa(config, "suelo", ancho, alto);
    auto suelo_detalles = leer_capa(config, "suelo_detalles", ancho, alto);
    auto decoracion = leer_capa(config, "decoracion_ambiente", ancho, alto);
    auto techo = leer_capa(config, "techo", ancho, alto);

    std::vector<Hitbox> colisiones_decoracion;
    std::vector<Tile> tiles = armar_tiles(suelo, suelo_detalles, decoracion, techo,
                                          colisiones_decoracion, ancho, alto);
    std::vector<Posicion> apariciones = leer_apariciones(config);
    std::vector<SpawnEnemigo> spawns = leer_spawns_enemigos(config);
    std::vector<Portal> portales = leer_portales(config);
    std::vector<SpawnTrampa> spawns_trampas = leer_spawns_trampas(config);
    std::vector<SpawnCofre> spawns_cofres = leer_spawns_cofres(config);
    std::vector<SpawnNpc> spawns_npcs = leer_spawns_npcs(config);
    std::vector<SpawnMineral> spawns_minerales = leer_spawns_minerales(config);
    std::vector<SpawnSetComunitario> spawns_sets = leer_spawns_sets(config);
    std::vector<SpawnCama> spawns_camas = leer_spawns_camas(config);

    return Mapa(nombre, tipo_mapa, ancho, alto, std::move(tiles), std::move(apariciones),
                std::move(spawns), std::move(portales), std::move(spawns_trampas),
                std::move(spawns_cofres), std::move(spawns_npcs), std::move(spawns_minerales),
                std::move(spawns_sets), std::move(spawns_camas), std::move(colisiones_decoracion));
}
