#ifndef MAPA_H
#define MAPA_H

#include <cstdint>
#include <string>
#include <vector>

#include "common/common_constantes.h"
#include "common/common_dtos.h"
#include "server/juego_modelo/hitbox.h"

enum class TipoMapa : uint8_t { GRANJA = 0, PUEBLO = 1, MINA = 2 };

struct Obstaculo {
    TipoObstaculo tipo;
    Hitbox hitbox;  // en pixeles.
};

// Donde aparece un enemigo al crearse el mundo de este mapa
struct SpawnEnemigo {
    TipoEnemigo tipo;
    TipoLlama llama; // solo importa para la calavera
    Posicion posicion; 
};

class Mapa {
private:
    std::string nombre;
    TipoMapa tipo;
    uint16_t ancho_tiles;
    uint16_t alto_tiles;
    std::vector<TipoTerreno> terreno;
    std::vector<Obstaculo> obstaculos;
    std::vector<Posicion> apariciones;  // en pixeles
    std::vector<SpawnEnemigo> spawns_enemigos;

    bool es_transitable(TipoTerreno terreno) const;
    bool es_posicion_valida(const Posicion& posicion, float ancho, float alto) const;
    bool tiles_son_transitables(const Hitbox& hitbox) const;

public:
    Mapa(std::string nombre, TipoMapa tipo, uint16_t ancho_tiles, uint16_t alto_tiles,
         std::vector<TipoTerreno> terreno, std::vector<Obstaculo> obstaculos,
         std::vector<Posicion> apariciones, std::vector<SpawnEnemigo> spawns_enemigos);

    const std::string& obtener_nombre() const;
    const std::vector<SpawnEnemigo>& get_spawns_enemigos() const;
    bool es_granja() const;
   
    bool esta_dentro_de_los_limites(const Hitbox& hitbox) const;
    bool tile_esta_dentro_de_los_limites(uint16_t tile_x, uint16_t tile_y) const;
    bool colisiona_con_obstaculo(const Hitbox& hitbox) const;
    // true si la hitbox entra en el mapa, pisa solo terreno transitable y no toca ningun obstaculo
    bool puede_ocupar(const Hitbox& hitbox) const;
   
    TipoTerreno terreno_en(uint16_t tile_x, uint16_t tile_y) const;
    void establecer_terreno(uint16_t tile_x, uint16_t tile_y, TipoTerreno nuevo_terreno);
   
    std::size_t cantidad_de_apariciones() const;
    Posicion get_aparicion(std::size_t indice) const;
   
    MapaDatosDTO get_dto() const;
};

#endif