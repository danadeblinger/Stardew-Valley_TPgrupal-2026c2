#ifndef PANTALLA_JUEGO_H
#define PANTALLA_JUEGO_H

#include "pantalla.h"

class PantallaJuego : public Pantalla {
private:
    SDL2pp::Texture farmhouse;
    SDL2pp::Texture furniture;
    SDL2pp::Texture farmer;
    SDL2pp::Texture townInteriors;

    // Posicion actual del personaje
    int jugadorX = 384;
    int jugadorY = 272;

    // Velocidad de movimiento
    int velocidad = 4;

public:
    explicit PantallaJuego(SDL2pp::Renderer& renderizador);

    TipoPantalla manejar_evento(const SDL_Event& evento) override;
    void dibujar() override;
};

#endif