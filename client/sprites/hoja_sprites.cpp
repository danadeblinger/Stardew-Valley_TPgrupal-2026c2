#include "hoja_sprites.h"

#include <algorithm>

#include <SDL2/SDL.h>

HojaSprites::HojaSprites(SDL2pp::Renderer& renderizador, const std::string& ruta):
    renderizador(renderizador),
    textura(renderizador, ruta),
    ancho_frame(0),
    alto_frame(0),
    cantidad_frames(1) {
    const SDL2pp::Point tamanio = textura.GetSize();
    alto_frame = tamanio.y;
    cantidad_frames = std::max(1, tamanio.x / tamanio.y);
    ancho_frame = tamanio.x / cantidad_frames;
}

int HojaSprites::get_cantidad_frames() const { return cantidad_frames; }

void HojaSprites::dibujar(int frame, const SDL2pp::Point& centro, int escala, bool espejar) {
    const SDL2pp::Rect origen(frame * ancho_frame, 0, ancho_frame, alto_frame);
    const int ancho = ancho_frame * escala;
    const int alto = alto_frame * escala;
    const SDL2pp::Rect destino(centro.x - ancho / 2, centro.y - alto / 2, ancho, alto);
    renderizador.Copy(textura, origen, destino, 0.0, SDL2pp::NullOpt,
        espejar ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
}
