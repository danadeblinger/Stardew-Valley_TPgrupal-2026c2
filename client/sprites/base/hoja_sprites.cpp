#include "hoja_sprites.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

#include <SDL2/SDL.h>

HojaSprites::HojaSprites(SDL2pp::Renderer& renderizador, const std::string& ruta,
                         std::optional<int> frames_explicitos):
        renderizador(renderizador),
        textura(renderizador, ruta),
        ancho_frame(0),
        alto_frame(0),
        cantidad_frames(1) {

    const SDL2pp::Point tamanio = textura.GetSize();

    alto_frame = tamanio.y;
    cantidad_frames = frames_explicitos.value_or(std::max(1, tamanio.x / tamanio.y));

    if (cantidad_frames <= 0) {
        throw std::invalid_argument("La hoja de sprites necesita al menos un frame");
    }

    ancho_frame = tamanio.x / cantidad_frames;
}

HojaSprites::HojaSprites(SDL2pp::Renderer& renderizador, SDL2pp::Texture&& textura_lista,
                         int frames):
        renderizador(renderizador),
        textura(std::move(textura_lista)),
        ancho_frame(textura.GetWidth() / frames),
        alto_frame(textura.GetHeight()),
        cantidad_frames(frames) {}

void HojaSprites::dibujar(int frame, const SDL2pp::Point& centro, int escala, bool espejar,
                          const SDL_Color& tinte, Uint8 alpha) {
    textura.SetColorMod(tinte.r, tinte.g, tinte.b);
    textura.SetAlphaMod(alpha);
    dibujar(frame, centro, escala, espejar);
    textura.SetColorMod(255, 255, 255);
    textura.SetAlphaMod(255);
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
