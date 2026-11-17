#include "traductor_click.h"

#include <iostream>

#include "common/common_constantes.h"

TraductorClick::TraductorClick():
        casillero_seleccionado(CASILLERO_INICIAL_ESPADA), ultimo_mouse(0, 0) {}

std::optional<AccionCliente> TraductorClick::traducir(const SDL_Event& evento,
                                                      const SDL2pp::Point& camara) {

    if (evento.type == SDL_MOUSEMOTION) {
        ultimo_mouse = SDL2pp::Point(evento.motion.x, evento.motion.y);
        return std::nullopt;
    }

    if (evento.type == SDL_KEYDOWN && evento.key.keysym.sym == SDLK_e && !evento.key.repeat) {
        return InteractuarMensaje{a_tile(ultimo_mouse.x + camara.x),
                                  a_tile(ultimo_mouse.y + camara.y)};
    }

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

    const int mundo_x = evento.button.x + camara.x;
    const int mundo_y = evento.button.y + camara.y;

    UsarObjetoMensaje mensaje;
    mensaje.casillero = casillero_seleccionado;
    mensaje.x_tile = a_tile(mundo_x);
    mensaje.y_tile = a_tile(mundo_y);

    return mensaje;
}

std::uint16_t TraductorClick::a_tile(int pixel_de_mundo) const {
    return static_cast<std::uint16_t>(pixel_de_mundo / (TAMANIO_TILE * ESCALA_MUNDO));
}

std::uint8_t TraductorClick::get_casillero() const { return casillero_seleccionado; }
