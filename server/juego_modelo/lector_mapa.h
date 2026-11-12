#ifndef LECTOR_MAPA_H
#define LECTOR_MAPA_H

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

#include <toml++/toml.hpp>  

#include "mapas/mapa.h"

// En el archivo las coordenadas y medidas estan en tiles; el Mapa trabaja en pixeles, realizamos la conversion aca.
// El nombre del mapa es el nombre del archivo sin la extension 
class LectorMapa {
private:
    float leer_numero(const toml::table& tabla, std::string_view clave) const;
 

    std::vector<TipoTerreno> leer_terreno(const toml::table& config, std::uint16_t& ancho_tiles,
                                          std::uint16_t& alto_tiles) const;
    std::vector<Obstaculo> leer_obstaculos(const toml::table& config) const;
    std::vector<Posicion> leer_apariciones(const toml::table& config) const;
 
    std::vector<SpawnEnemigo> leer_spawns_enemigos(const toml::table& config) const;
    TipoEnemigo leer_tipo_enemigo(const std::string& nombre) const;
    TipoLlama leer_tipo_llama(const std::string& nombre) const;

public:
    Mapa leer(const std::string& ruta) const;
};
 
#endif