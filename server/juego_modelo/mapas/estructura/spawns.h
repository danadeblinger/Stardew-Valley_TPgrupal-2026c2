#ifndef SPAWNS_H
#define SPAWNS_H

#include <optional>
#include <string>

#include "common/common_constantes.h"
#include "common/posicion.h"
#include "server/juego_modelo/entidades/hitbox.h"

// Donde aparece un enemigo al crearse el mundo de este mapa
struct SpawnEnemigo {
    TipoEnemigo tipo;
    TipoLlama llama;
    Posicion posicion;
    std::optional<Posicion> posicion_pareja;  // donde nace el vampiro
    uint32_t grupo = SIN_GRUPO;
};

struct SpawnTrampa {
    TipoObjeto tipo;
    Posicion posicion;
    Direccion orientacion;
};

struct SpawnCofre {
    Posicion posicion;
};

struct SpawnNpc {
    TipoObjeto tipo;
    Posicion posicion;
};

struct SpawnMineral {
    TipoObjeto tipo;
    Posicion posicion;
};

struct SpawnSetComunitario {
    IdSet id_set;
    Hitbox zona;
};

struct SpawnCama {
    Hitbox zona;
};

struct Portal {
    Hitbox zona;
    std::string mapa_destino;
    Posicion llegada;
    bool es_escalera = false;
};

#endif
