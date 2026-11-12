#include "cliente_evento.h"

EventoMovimiento procesar_evento(const SDL_Event& evento) {
    if (evento.type == SDL_QUIT) {
        return {Movimiento::SALIR, false, -1};
    }

    if (evento.type == SDL_KEYDOWN && evento.key.repeat) {
        return {Movimiento::NINGUNO, false, -1};
    }

    if (evento.type != SDL_KEYDOWN && evento.type != SDL_KEYUP) {
        return {Movimiento::NINGUNO, false, -1};
    }

    bool presionada = (evento.type == SDL_KEYDOWN);

    if (presionada && evento.key.keysym.sym >= SDLK_1 && evento.key.keysym.sym <= SDLK_9) { 
        int slot = evento.key.keysym.sym - SDLK_1;
        return {Movimiento::NINGUNO, false, slot};
    }


    switch (evento.key.keysym.sym) {
    case SDLK_w:
        return {Movimiento::ARRIBA, presionada, -1};

    case SDLK_s:
        return {Movimiento::ABAJO, presionada, -1};

    case SDLK_a:
        return {Movimiento::IZQUIERDA, presionada, -1};

    case SDLK_d:
        return {Movimiento::DERECHA, presionada, -1};

    case SDLK_ESCAPE:
        if (presionada) {
            return {Movimiento::SALIR, false, -1};
        }
        return {Movimiento::NINGUNO, false, -1};

    default:
        return {Movimiento::NINGUNO, false, -1};
    }
}
