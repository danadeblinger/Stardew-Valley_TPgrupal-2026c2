#ifndef COMMON_DTOS_H
#define COMMON_DTOS_H

#include <cstdint>
#include <string>
#include <vector>

#include "common_constantes.h"
#include "common_direccion.h"

struct ObjetoMapaDTO {
    TipoObstaculo tipo;
    float x;
    float y;
    float ancho;
    float alto;
};

struct MapaDatosDTO {
    std::string nombre;
    std::uint16_t ancho_tiles = 0;
    std::uint16_t alto_tiles = 0;
    std::vector<TipoTerreno> terreno;  // ancho * alto, fila por fila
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

struct CofreDTO {
    uint32_t id;
    InventarioDTO inventario;
};
struct JugadorDTO {
    uint32_t id;
    float x;
    float y;
    Direccion dir;
    bool esta_moviendose;
    uint16_t vida;
    uint16_t energia;
    uint32_t oro;
};

struct EnemigoDTO {
    uint32_t id;
    TipoEnemigo tipo;
    float x;
    float y;
    Direccion dir;
    bool esta_moviendose;
    bool esta_caido;
};

struct ProyectilDTO {
    uint32_t id;
    TipoLlama tipo;
    float x;
    float y;
};

struct ObjetoCatalogoComercianteDTO {
    TipoObjeto id_item;
    std::string nombre;
    uint16_t precio;
};

#endif
