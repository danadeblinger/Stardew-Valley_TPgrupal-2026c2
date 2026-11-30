#ifndef PROYECTIL_H
#define PROYECTIL_H

#include <cstdint>

#include "common/common_constantes.h"
#include "common/posicion.h"
#include "server/juego_modelo/entidades/hitbox.h"

struct Proyectil {
    uint32_t id;
    TipoLlama tipo;      // azul o verde
    Vector2D direccion;  // hacia dónde va
    float velocidad;
    uint16_t danio;
    float tiempo_vida;  // segundos que le quedan antes de desaparecer
    Hitbox hitbox;      // dónde está ahora
};

#endif
