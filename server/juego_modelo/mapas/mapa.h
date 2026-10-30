#ifndef MAPA_H
#define MAPA_H

#include <string>
#include <vector>

#include "juego_modelo/hitbox.h"

#include "common/common_constantes.h"
#include "common/common_dtos.h"


struct Obstaculo {
    TipoObstaculo tipo;
    Hitbox hitbox;  // en pixeles.
};
 
// Un Mapa es inmutable una vez construido. Nada que cambie durante el juego (items en el suelo, enemigos, cultivos) vive aca.

class Mapa {
private:
    std::string nombre;
    std::uint16_t ancho_tiles;
    std::uint16_t alto_tiles;
    std::vector<TipoTerreno> terreno;  
    std::vector<Obstaculo> obstaculos;
    std::vector<Posicion> apariciones;  // en pixeles
 
    // TODO portales: struct Portal y std::vector<Portal> y buscar_portal(hitbox)
 
    bool es_transitable(TipoTerreno terreno)const;
 
    bool esta_dentro_de_los_limites(const Hitbox& hitbox) const;
    bool tiles_son_transitables(const Hitbox& hitbox) const;
    bool colisiona_con_obstaculo(const Hitbox& hitbox) const;
    TipoTerreno terreno_en(int tile_x, int tile_y) const;
 
public:
    Mapa(std::string nombre, std::uint16_t ancho_tiles, std::uint16_t alto_tiles,
         std::vector<TipoTerreno> terreno, std::vector<Obstaculo> obstaculos,
         std::vector<Posicion> apariciones);
 
    const std::string& obtener_nombre() const;
 
    // true si la hitbox entra en el mapa, pisa solo terreno transitable y no toca ningun obstaculo
    bool puede_ocupar(const Hitbox& hitbox) const;
 
    // Puntos de aparicion en pixeles. Quien decide cual usar es el Juego
    std::size_t cantidad_de_apariciones() const;
    Posicion obtener_aparicion(std::size_t indice) const;
 
    
    MapaDatosDTO get_dto() const;
};
 
#endif