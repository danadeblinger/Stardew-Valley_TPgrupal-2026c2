#ifndef PANEL_DORMIR_H
#define PANEL_DORMIR_H

#include <optional>

#include <SDL2/SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "common/common_mensajes.h"

// Pregunta si el jugador quiere dormir, con dos botones y las teclas Y o N.
class PanelDormir {
private:
    SDL2pp::Renderer& renderizador;
    SDL2pp::Font fuente;
    SDL2pp::Texture texto_titulo;
    SDL2pp::Texture icono_aceptar;
    SDL2pp::Texture icono_rechazar;

    bool visible;
    
    SDL2pp::Rect rect_panel() const;
    SDL2pp::Rect rect_aceptar() const;
    SDL2pp::Rect rect_rechazar() const;
    
    std::optional<AccionCliente> aceptar();

public:
    explicit PanelDormir(SDL2pp::Renderer& renderizador);
    
    PanelDormir(const PanelDormir&) = delete;
    PanelDormir& operator=(const PanelDormir&) = delete;
    
    void mostrar();
    void ocultar();
    bool esta_visible() const;
    std::optional<AccionCliente> procesar_evento(const SDL_Event& evento);
    void dibujar();
};

#endif
