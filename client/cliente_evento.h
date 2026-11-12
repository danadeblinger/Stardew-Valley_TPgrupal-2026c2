#ifndef CLIENTE_EVENTO_H
#define CLIENTE_EVENTO_H

#include <SDL2/SDL.h>

enum class Movimiento {
    NINGUNO,
    ARRIBA,
    ABAJO,
    IZQUIERDA,
    DERECHA,
    SALIR
};

struct EventoMovimiento {
    Movimiento movimiento;
    bool tecla_presionada;
    int slot_seleccionado;
};

EventoMovimiento procesar_evento(const SDL_Event& evento);

#endif
