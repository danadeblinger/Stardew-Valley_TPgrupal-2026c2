

#include "client_evento.h"

Movimiento procesar_evento(const SDL_Event& evento) {
    if (evento.type == SDL_QUIT) {
        return Movimiento::SALIR;
    }

    if (evento.type != SDL_KEYDOWN || evento.key.repeat) {
        return Movimiento::NINGUNO;
    }

    switch (evento.key.keysym.sym) {
    case SDLK_w:
        return Movimiento::ARRIBA;

    case SDLK_s:
        return Movimiento::ABAJO;

    case SDLK_a:
        return Movimiento::IZQUIERDA;

    case SDLK_d:
        return Movimiento::DERECHA;

    case SDLK_ESCAPE:
        return Movimiento::SALIR;

    default:
        return Movimiento::NINGUNO;
    }
}
