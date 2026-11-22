#ifndef PANEL_FELICITACIONES_H
#define PANEL_FELICITACIONES_H

#include <SDL2/SDL.h>
#include <SDL2pp/SDL2pp.hh>

class PanelFelicitaciones {
private:
    SDL2pp::Renderer& renderizador;
    SDL2pp::Font fuente_titulo;
    SDL2pp::Font fuente_texto;
    SDL2pp::Texture texto_titulo;
    SDL2pp::Texture texto_fin;
    SDL2pp::Texture texto_boton;

    bool visible;

    SDL2pp::Rect rect_boton() const;
    
    void dibujar_centrado(SDL2pp::Texture& textura, int centro_x, int centro_y);

public:
    explicit PanelFelicitaciones(SDL2pp::Renderer& renderizador);
    
    PanelFelicitaciones(const PanelFelicitaciones&) = delete;
    PanelFelicitaciones& operator=(const PanelFelicitaciones&) = delete;

    void mostrar();
    bool esta_visible() const;
    // true si el usuario pidio volver al inicio (Enter o click en el boton)
    bool procesar_evento(const SDL_Event& evento);
    void dibujar();
};

#endif
