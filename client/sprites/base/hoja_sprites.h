#ifndef HOJA_SPRITES_H
#define HOJA_SPRITES_H

#include <optional>
#include <string>

#include <SDL2pp/SDL2pp.hh>

class HojaSprites {
private:
    SDL2pp::Renderer& renderizador;
    SDL2pp::Texture textura;
    int ancho_frame;
    int alto_frame;
    int cantidad_frames;

public:
    HojaSprites(SDL2pp::Renderer& renderizador, const std::string& ruta,
                std::optional<int> frames_explicitos = std::nullopt);
    HojaSprites(SDL2pp::Renderer& renderizador, SDL2pp::Texture&& textura_lista, int frames);

    int get_cantidad_frames() const;
    void dibujar(int frame, const SDL2pp::Point& centro, int escala, bool espejar);
    // Igual, pero tiñe el sprite (255, 255, 255 es el color original) y le da transparencia
    void dibujar(int frame, const SDL2pp::Point& centro, int escala, bool espejar,
                 const SDL_Color& tinte, Uint8 alpha);
};

#endif
