#include "teclas_movimiento.h"

#include <algorithm>

TeclasMovimiento::TeclasMovimiento():
        teclas{{SDLK_w, Direccion::ARRIBA},
               {SDLK_s, Direccion::ABAJO},
               {SDLK_a, Direccion::IZQUIERDA},
               {SDLK_d, Direccion::DERECHA}} {}

void TeclasMovimiento::quitar(Direccion direccion) {
    presionadas.erase(std::remove(presionadas.begin(), presionadas.end(), direccion),
                      presionadas.end());
}

std::optional<AccionCliente> TeclasMovimiento::traducir(const SDL_Event& evento) {
    if (evento.type != SDL_KEYDOWN && evento.type != SDL_KEYUP) {
        return std::nullopt;
    }
    const auto it = teclas.find(evento.key.keysym.sym);
    if (it == teclas.end()) {
        return std::nullopt;
    }
    const Direccion direccion = it->second;
    if (evento.type == SDL_KEYDOWN) {
        if (evento.key.repeat) {
            return std::nullopt;
        }
        quitar(direccion);
        presionadas.push_back(direccion);
        return IniciarMovimientoMensaje{direccion};
    }
    const bool era_la_activa = !presionadas.empty() && presionadas.back() == direccion;
    quitar(direccion);
    if (presionadas.empty()) {
        return DetenerMovimientoMensaje{};
    }
    // si soltas una tecla pero tenías mantenida otra antes
    if (era_la_activa) {
        return IniciarMovimientoMensaje{presionadas.back()};
    }
    return std::nullopt;  // si se soltó una que no mandaba que siga igual
}

void TeclasMovimiento::reiniciar() { presionadas.clear(); }
