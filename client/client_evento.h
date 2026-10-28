
#ifndef CLIENT_EVENTO_H
#define CLIENT_EVENTO_H

#include <SDL2/SDL.h>

enum class Movimiento {
    NINGUNO,
    ARRIBA,
    ABAJO,
    IZQUIERDA,
    DERECHA,
    SALIR
};

Movimiento procesar_evento(const SDL_Event& evento);

#endif
