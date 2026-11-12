#include "traductor_click.h"

#include <iostream>

#include "common/common_constantes.h"

TraductorClick::TraductorClick(): casillero_seleccionado(CASILLERO_INICIAL_ESPADA) {}

std::optional<AccionCliente> TraductorClick::traducir(const SDL_Event& evento) {
    if (evento.type == SDL_KEYDOWN && evento.key.keysym.sym >= SDLK_1 &&
        evento.key.keysym.sym <= SDLK_9) {
        casillero_seleccionado = static_cast<std::uint8_t>(evento.key.keysym.sym - SDLK_1);
        return std::nullopt;
    }
    if (evento.type != SDL_MOUSEBUTTONDOWN || evento.button.button != SDL_BUTTON_LEFT) {
        return std::nullopt;
    }
    const int lado_tile = TAMANIO_TILE * ESCALA_MUNDO;
    UsarObjetoMensaje mensaje;
    mensaje.casillero = casillero_seleccionado;
    mensaje.x_tile = static_cast<std::uint16_t>(evento.button.x / lado_tile);
    mensaje.y_tile = static_cast<std::uint16_t>(evento.button.y / lado_tile);
    std::cerr << "click tile (" << mensaje.x_tile << "," << mensaje.y_tile
        << ") casillero " << static_cast<int>(mensaje.casillero) << '\n';
    return mensaje;
}
