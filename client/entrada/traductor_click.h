#ifndef TRADUCTOR_CLICK_H
#define TRADUCTOR_CLICK_H

#include <cstdint>
#include <optional>

#include <SDL2/SDL.h>

#include "common/common_mensajes.h"

// Traduce un evento de SDL a una accion para el servidor
// Las teclas 1 a 9 eligen el casillero y el click izquierdo usa el objeto elegido
class TraductorClick {
private:
    std::uint8_t casillero_seleccionado;

public:
    TraductorClick();
    std::optional<AccionCliente> traducir(const SDL_Event& evento);
    std::optional<std::uint8_t> casillero_elegido(const SDL_Event& evento) const;
    std::uint8_t get_casillero() const;
};

#endif
