#include "pantalla_titulo.h"

#include <SDL2pp/SDL2pp.hh>
#include <SDL2/SDL.h>

PantallaTitulo::PantallaTitulo(SDL2pp::Renderer& renderizador):
    Pantalla(renderizador),
    fondo(renderizador,
        SDL2pp::Surface("client/Assets/PantallaLobby/fondo_pantalla_principal.png"))
{}

TipoPantalla PantallaTitulo::manejar_evento(const SDL_Event&) {
    return TipoPantalla::NINGUNA;
}

/*
sufijo "d_" indica "dimensiones de ..."
*/

void PantallaTitulo::dibujar() {
    SDL2pp::Point d_ventana = this->renderizador.GetOutputSize();
    SDL2pp::Point d_fondo = fondo.GetSize();

    SDL2pp::Rect recorte_fondo(0, 0, d_fondo.x, d_fondo.y);

    if (d_ventana.x*d_fondo.y > d_fondo.x*d_ventana.y) {
        recorte_fondo.h =
            d_fondo.x * d_ventana.y / d_ventana.x;
        recorte_fondo.y =
            (d_fondo.y - recorte_fondo.h) / 2;
    } else {
        recorte_fondo.w =
            d_fondo.y * d_ventana.x / d_ventana.y;
        recorte_fondo.x =
            (d_fondo.x - recorte_fondo.w) / 2;
    }

    this->renderizador.Copy(
        this->fondo, recorte_fondo, SDL2pp::Rect(0, 0, d_ventana.x, d_ventana.y));
}