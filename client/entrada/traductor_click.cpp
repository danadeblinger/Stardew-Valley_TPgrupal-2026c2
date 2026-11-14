#include "traductor_click.h"

#include <iostream>

#include "common/common_constantes.h"

TraductorClick::TraductorClick(): casillero_seleccionado(CASILLERO_INICIAL_ESPADA) {}

std::optional<AccionCliente> TraductorClick::traducir(const SDL_Event& evento, const SDL2pp::Point& camara) {
    if (evento.type == SDL_KEYDOWN && evento.key.keysym.sym >= SDLK_1 &&
        evento.key.keysym.sym <= SDLK_9) {
        casillero_seleccionado = static_cast<std::uint8_t>(evento.key.keysym.sym - SDLK_1);
        return std::nullopt;
    }

    if (evento.type == SDL_MOUSEBUTTONDOWN && evento.button.button == SDL_BUTTON_RIGHT) {
        return IniciarDefensaMensaje{casillero_seleccionado};
    }

    if (evento.type == SDL_MOUSEBUTTONUP && evento.button.button == SDL_BUTTON_RIGHT) {
        return DetenerDefensaMensaje{};
    }

    if (evento.type != SDL_MOUSEBUTTONDOWN || evento.button.button != SDL_BUTTON_LEFT) {
        return std::nullopt;
    }

    const int lado_tile = TAMANIO_TILE * ESCALA_MUNDO;
    const int mundo_x = evento.button.x + camara.x;
    const int mundo_y = evento.button.y + camara.y;

    UsarObjetoMensaje mensaje;
    mensaje.casillero = casillero_seleccionado;
    mensaje.x_tile = static_cast<std::uint16_t>(mundo_x / lado_tile);
    mensaje.y_tile = static_cast<std::uint16_t>(mundo_y / lado_tile);
    return mensaje;
}

std::uint8_t TraductorClick::get_casillero() const { return casillero_seleccionado; }
