#include "cliente_evento.h"

EventoMovimiento procesar_evento(const SDL_Event& evento) {
    if (evento.type == SDL_QUIT) {
        return {Movimiento::SALIR, false};
    }

    if (evento.type == SDL_KEYDOWN && evento.key.repeat) {
        return {Movimiento::NINGUNO, false};
    }

    if (evento.type != SDL_KEYDOWN && evento.type != SDL_KEYUP) {
        return {Movimiento::NINGUNO, false};
    }

    bool presionada = (evento.type == SDL_KEYDOWN);

    switch (evento.key.keysym.sym) {
    case SDLK_w:
        return {Movimiento::ARRIBA, presionada};

    case SDLK_s:
        return {Movimiento::ABAJO, presionada};

    case SDLK_a:
        return {Movimiento::IZQUIERDA, presionada};

    case SDLK_d:
        return {Movimiento::DERECHA, presionada};

    case SDLK_ESCAPE:
        if (presionada) {
            return {Movimiento::SALIR, false};
        }
        return {Movimiento::NINGUNO, false};

    default:
        return {Movimiento::NINGUNO, false};
    }
}
