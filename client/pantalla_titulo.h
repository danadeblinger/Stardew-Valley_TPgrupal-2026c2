#ifndef PANTALLA_TITULO_H
#define PANTALLA_TITULO_H

#include <string>
#include <vector>

#include "pantalla.h"

class PantallaTitulo: public Pantalla {
private:

public:
    explicit PantallaTitulo(SDL2pp::Renderer& renderizador);

    TipoPantalla manejar_evento(const SDL_Event& evento) override;
    void dibujar() override;
};

#endif