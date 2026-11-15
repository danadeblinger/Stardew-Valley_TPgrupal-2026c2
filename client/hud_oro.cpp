#include "hud_oro.h"

#include <string>

#include "common/common_constantes.h"

HudOro::HudOro(SDL2pp::Renderer& renderizador):
        renderizador(renderizador),
        icono(renderizador, std::string(RUTA_ITEMS) + "coin/coin_1.png") {}

void HudOro::dibujar_digito(int digito, int x, int y) {
    static const bool segmentos[10][7] = {
            {1, 1, 1, 1, 1, 1, 0},  // 0
            {0, 1, 1, 0, 0, 0, 0},  // 1
            {1, 1, 0, 1, 1, 0, 1},  // 2
            {1, 1, 1, 1, 0, 0, 1},  // 3
            {0, 1, 1, 0, 0, 1, 1},  // 4
            {1, 0, 1, 1, 0, 1, 1},  // 5
            {1, 0, 1, 1, 1, 1, 1},  // 6
            {1, 1, 1, 0, 0, 0, 0},  // 7
            {1, 1, 1, 1, 1, 1, 1},  // 8
            {1, 1, 1, 1, 0, 1, 1}   // 9
    };

    const int ancho = 12;
    const int alto = 3;
    const int separacion = 2;

    const SDL2pp::Rect posiciones[7] = {
            {x + separacion, y, ancho, alto},
            {x + ancho + separacion, y + separacion, alto, ancho},
            {x + ancho + separacion, y + ancho + separacion, alto, ancho},
            {x + separacion, y + 2 * ancho, ancho, alto},
            {x, y + ancho + separacion, alto, ancho},
            {x, y + separacion, alto, ancho},
            {x + separacion, y + ancho, ancho, alto}};

    renderizador.SetDrawColor(SDL2pp::Color(255, 215, 0, 255));

    for (int i = 0; i < 7; ++i) {
        if (segmentos[digito][i]) {
            renderizador.FillRect(posiciones[i]);
        }
    }
}

void HudOro::dibujar(std::uint32_t oro) {
    renderizador.Copy(icono, SDL2pp::NullOpt, SDL2pp::Rect(10, 42, 20, 20));

    const std::string cantidad = std::to_string(oro);

    int x = 36;

    for (const char caracter: cantidad) {
        dibujar_digito(caracter - '0', x, 42);
        x += 20;
    }
}
