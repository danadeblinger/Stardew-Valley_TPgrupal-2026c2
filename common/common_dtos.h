#ifndef COMMON_DTOS_H
#define COMMON_DTOS_H

#include <cstdint>
#include <vector>
#include <string>
#include "common_constantes.h"
#include "common_direccion.h"

struct ObjetoMapaDTO {
    std::uint8_t tipo;  
    float x;
    float y;
};

struct MapaDatosDTO {
    std::string nombre;
    std::uint16_t ancho_tiles = 0;
    std::uint16_t alto_tiles = 0;
    std::vector<TipoTerreno> terreno;   // ancho * alto, fila por fila
    std::vector<ObjetoMapaDTO> objetos;
};

struct CasilleroDTO {
    TipoObjeto objeto;
    uint8_t cantidad;
    Calidad calidad;
    bool esta_vacio;
};

struct InventarioDTO {
    uint8_t capacidad_maxima;
    std::vector<CasilleroDTO> casilleros;
};

struct JugadorDTO {
    uint32_t id;
    float x;
    float y;
    Direccion dir;
    bool esta_moviendose;
};

struct EnemigoDTO {
    uint32_t id;
    float x;
    float y;
};

struct ObjetoDTO {
    uint32_t id;
    TipoObjeto tipo;
    float x;
    float y;
};

struct JuegoSnapshot {
    std::vector<JugadorDTO> jugadores;
    std::vector<EnemigoDTO> enemigos;
    std::vector<ObjetoDTO> items;
};


struct ObjetoCatalogoComercianteDTO {
    TipoObjeto id_item; 
    std::string nombre;
    uint16_t precio;
};

#endif
