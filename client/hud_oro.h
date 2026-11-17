#ifndef HUD_ORO_H
#define HUD_ORO_H

#include <cstdint>
#include <optional>

#include <SDL2pp/SDL2pp.hh>

// Muestra el oro del jugador con un ícono y el num renderizado con SDL_ttf
// y el texto se vuelve a renderizar solo cuando el oro cambia
class HudOro {
private:
    static constexpr int POSICION_X = 10;
    static constexpr int POSICION_Y = 42;
    static constexpr int LADO_ICONO = 20;
    static constexpr int SEPARACION = 6;
    static constexpr int TAMANIO_FUENTE = 20;

    SDL2pp::Renderer& renderizador;
    SDL2pp::Texture icono;
    SDL2pp::Font fuente;
    std::optional<std::uint32_t> oro_renderizado;
    std::optional<SDL2pp::Texture> texto;

    void actualizar_texto(std::uint32_t oro);

public:
    explicit HudOro(SDL2pp::Renderer& renderizador);
    void dibujar(std::uint32_t oro);
};

#endif
