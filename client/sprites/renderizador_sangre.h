#ifndef RENDERIZADOR_SANGRE_H
#define RENDERIZADOR_SANGRE_H

#include <vector>

#include <SDL2pp/SDL2pp.hh>

#include "common/common_dtos.h"

// Dibuja un charco de sangre debajo de los jugadores muertos o muy heridos
class RenderizadorSangre {
private:
    SDL2pp::Renderer& renderizador;
    SDL2pp::Texture mancha;
    SDL2pp::Texture crear_mancha();
    bool sangra(const JugadorDTO& jugador) const;

public:
    explicit RenderizadorSangre(SDL2pp::Renderer& renderizador);
    
    RenderizadorSangre(const RenderizadorSangre&) = delete;
    RenderizadorSangre& operator=(const RenderizadorSangre&) = delete;

    void dibujar(const std::vector<JugadorDTO>& jugadores, const SDL2pp::Point& camara);
};

#endif
