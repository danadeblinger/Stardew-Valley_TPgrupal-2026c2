#ifndef OBJETO_MUNDO_H
#define OBJETO_MUNDO_H

#include <cstdint>

#include "common/common_constantes.h"
#include "interfaces/clickeable.h"
#include "interfaces/trabajable.h"
#include "server/juego_modelo/entidades/hitbox.h"
#include "server/juego_modelo/resultado_accion_cliente.h"

struct ObjetoMundo {
    uint32_t id;
    TipoObjeto tipo;
    Hitbox hitbox;
    bool bloquea;
    EstadoObjeto estado = EstadoObjeto::ETAPA_0;
    Direccion orientacion = Direccion::ARRIBA;
    Clickeable* clickeable = nullptr;
    Trabajable* trabajable = nullptr;
    bool enviar_como_objeto = true;
};

#endif
