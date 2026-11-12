#include "mapa.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

Mapa::Mapa(std::string nombre, TipoMapa tipo, uint16_t ancho_tiles, uint16_t alto_tiles,
    std::vector<TipoTerreno> terreno, std::vector<Obstaculo> obstaculos,
    std::vector<Posicion> apariciones, std::vector<SpawnEnemigo> spawns_enemigos):
        nombre(std::move(nombre)),
        tipo(tipo),
        ancho_tiles(ancho_tiles),
        alto_tiles(alto_tiles),
        terreno(std::move(terreno)),
        obstaculos(std::move(obstaculos)),
        apariciones(std::move(apariciones)),
        spawns_enemigos(std::move(spawns_enemigos)) {
    if (this->terreno.size() != static_cast<std::size_t>(ancho_tiles) * alto_tiles) {
        throw std::invalid_argument("Mapa '" + this->nombre +
                                    "': la cantidad de tiles no coincide con ancho x alto");
    }
    if (this->apariciones.empty()) {
        throw std::invalid_argument("Mapa '" + this->nombre +
                                    "': no tiene posiciones de aparicion");
    }
}

bool Mapa::es_transitable(TipoTerreno terreno) const {
    switch (terreno) {
        case TipoTerreno::AGUA:
        case TipoTerreno::PARED_CABANIA:
        case TipoTerreno::PARED_CAVERNA:
            return false;
        default:
            return true;
    }
}

const std::string& Mapa::obtener_nombre() const { return nombre; }

const std::vector<SpawnEnemigo>& Mapa::get_spawns_enemigos() const { return spawns_enemigos; }

bool Mapa::es_granja() const { return tipo == TipoMapa::GRANJA; }

bool Mapa::es_posicion_valida(const Posicion& posicion, float ancho, float alto) const {
    const float ancho_mapa = static_cast<float>(ancho_tiles * TAMANIO_TILE);
    const float alto_mapa = static_cast<float>(alto_tiles * TAMANIO_TILE);

    return posicion.get_x() >= 0 && posicion.get_y() >= 0 &&
           posicion.get_x() + ancho <= ancho_mapa && posicion.get_y() + alto <= alto_mapa;
}

bool Mapa::esta_dentro_de_los_limites(const Hitbox& hitbox) const {
    return es_posicion_valida(hitbox.get_posicion(), hitbox.get_ancho(), hitbox.get_alto());
}

bool Mapa::tile_esta_dentro_de_los_limites(uint16_t tile_x, uint16_t tile_y) const {
    return tile_x < ancho_tiles && tile_y < alto_tiles;
}
TipoTerreno Mapa::terreno_en(uint16_t tile_x, uint16_t tile_y) const {
    return terreno[static_cast<std::size_t>(tile_y) * ancho_tiles +
                   static_cast<std::size_t>(tile_x)];
}

void Mapa::establecer_terreno(uint16_t tile_x, uint16_t tile_y, TipoTerreno nuevo_terreno) {
    terreno[static_cast<std::size_t>(tile_y) * ancho_tiles + static_cast<std::size_t>(tile_x)] =
            nuevo_terreno;
}

// Comprueba que todos los tiles que ocupa la hitbox sean transitables.
// Hay que llamarla despues de esta_dentro_de_los_limites (asi los indices son validos).
bool Mapa::tiles_son_transitables(const Hitbox& hitbox) const {
    const Posicion& posicion = hitbox.get_posicion();

    const uint16_t tile_x_inicial = static_cast<int>(posicion.get_x() / TAMANIO_TILE);
    const uint16_t tile_y_inicial = static_cast<int>(posicion.get_y() / TAMANIO_TILE);

    // Ultimo tile ocupado. El -1 evita contar el tile siguiente cuando el borde de la hitbox
    // coincide justo con el comienzo de ese tile.
    const uint16_t tile_x_final =
            static_cast<int>(std::ceil((posicion.get_x() + hitbox.get_ancho()) / TAMANIO_TILE)) - 1;
    const uint16_t tile_y_final =
            static_cast<int>(std::ceil((posicion.get_y() + hitbox.get_alto()) / TAMANIO_TILE)) - 1;

    for (uint16_t tile_y = tile_y_inicial; tile_y <= tile_y_final; ++tile_y) {
        for (uint16_t tile_x = tile_x_inicial; tile_x <= tile_x_final; ++tile_x) {
            if (!es_transitable(terreno_en(tile_x, tile_y))) {
                return false;
            }
        }
    }
    return true;
}

bool Mapa::colisiona_con_obstaculo(const Hitbox& hitbox) const {
    return std::any_of(obstaculos.begin(), obstaculos.end(), [&hitbox](const Obstaculo& obstaculo) {
        return hitbox.colisiona_con(obstaculo.hitbox);
    });
}

bool Mapa::puede_ocupar(const Hitbox& hitbox) const {
    return esta_dentro_de_los_limites(hitbox) && tiles_son_transitables(hitbox) &&
           !colisiona_con_obstaculo(hitbox);
}

std::size_t Mapa::cantidad_de_apariciones() const { return apariciones.size(); }

Posicion Mapa::get_aparicion(std::size_t indice) const { return apariciones.at(indice); }

MapaDatosDTO Mapa::get_dto() const {
    MapaDatosDTO dto;
    dto.nombre = nombre;
    dto.ancho_tiles = ancho_tiles;
    dto.alto_tiles = alto_tiles;
    dto.terreno = terreno;
    dto.objetos.reserve(obstaculos.size());
    for (const Obstaculo& obstaculo: obstaculos) {
        const Posicion& posicion = obstaculo.hitbox.get_posicion();
        ObjetoMapaDTO objeto_dto{obstaculo.tipo, posicion.get_x(), posicion.get_y(),
            obstaculo.hitbox.get_ancho(), obstaculo.hitbox.get_alto()};
        dto.objetos.push_back(objeto_dto);
    }
    return dto;
}
