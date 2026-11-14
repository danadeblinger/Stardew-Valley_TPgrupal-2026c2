#ifndef HUD_ORO_H
#define HUD_ORO_H

#include <cstdint>

#include <SDL2pp/SDL2pp.hh>

class HudOro {
private:
    SDL2pp::Renderer& renderizador;
    SDL2pp::Texture icono;

    void dibujar_digito(int digito, int x, int y);

public:
    explicit HudOro(SDL2pp::Renderer& renderizador);

    void dibujar(std::uint32_t oro);
};

#endif
