#ifndef TRADUCTOR_CLICK_H
#define TRADUCTOR_CLICK_H

#include <cstdint>
#include <optional>

#include <SDL2/SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "common/common_mensajes.h"

// Traduce un evento de SDL a una accion para el servidor
// Las teclas 1 a 9 eligen el casillero y el click izquierdo usa el objeto elegido
class TraductorClick {
private:
    std::uint8_t casillero_seleccionado;
    
    SDL2pp::Point ultimo_mouse;

    std::uint16_t a_tile(int pixel_de_mundo) const;

public:
    TraductorClick();
    std::optional<AccionCliente> traducir(const SDL_Event& evento, const SDL2pp::Point& camara);
    std::uint8_t get_casillero() const;
};

#endif
