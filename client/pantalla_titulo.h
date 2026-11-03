#ifndef PANTALLA_TITULO_H
#define PANTALLA_TITULO_H

#include <string>
#include <vector>

#include "pantalla.h"

class PantallaTitulo: public Pantalla {
private:
    SDL2pp::Texture fondo;
    SDL2pp::Texture titulo;
    SDL2pp::Texture boton_cargar;
    SDL2pp::Texture boton_nueva;
    SDL2pp::Texture boton_unirse;
    SDL2pp::Texture boton_salir;
public:
    explicit PantallaTitulo(SDL2pp::Renderer& renderizador);

    TipoPantalla manejar_evento(const SDL_Event& evento) override;
    void dibujar() override;
};

#endif