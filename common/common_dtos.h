#ifndef COMMON_DTOS_H
#define COMMON_DTOS_H

#include <cstdint>
#include <vector>

#include "common_constantes.h"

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

#endif
