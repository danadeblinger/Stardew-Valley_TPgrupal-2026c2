#ifndef TECLAS_MOVIMIENTO_H
#define TECLAS_MOVIMIENTO_H

#include <map>
#include <optional>
#include <vector>

#include <SDL2/SDL.h>

#include "common/common_mensajes.h"

// Traduce W/A/S/D a acciones de movimiento
class TeclasMovimiento {
private:
    std::map<SDL_Keycode, Direccion> teclas;
    std::vector<Direccion> presionadas;  // la ultima es la que manda
    void quitar(Direccion direccion);

public:
    TeclasMovimiento();
    std::optional<AccionCliente> traducir(const SDL_Event& evento);
    void reiniciar();
};

#endif
