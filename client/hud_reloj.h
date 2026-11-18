#ifndef HUD_RELOJ_H
#define HUD_RELOJ_H

#include <cstdint>
#include <optional>
#include <string>

#include <SDL2pp/SDL2pp.hh>

// Muestra el dia y la hora arriba a la derecha
class HudReloj {
private:
    SDL2pp::Renderer& renderizador;
    SDL2pp::Font fuente;
    std::string texto_renderizado;
    std::optional<SDL2pp::Texture> textura;
    std::string formatear(std::uint32_t dia, std::uint8_t hora, std::uint8_t minuto) const;

public:
    explicit HudReloj(SDL2pp::Renderer& renderizador);
    void dibujar(std::uint32_t dia, std::uint8_t hora, std::uint8_t minuto);
};

#endif
