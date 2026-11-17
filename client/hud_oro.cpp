#include "hud_oro.h"

#include <string>

#include "common/common_constantes.h"

HudOro::HudOro(SDL2pp::Renderer& renderizador):
    renderizador(renderizador),
    icono(renderizador, std::string(RUTA_ITEMS) + "coin/coin_1.png"),
    fuente(RUTA_FUENTE, TAMANIO_FUENTE) {}

void HudOro::actualizar_texto(std::uint32_t oro) {
    const SDL2pp::Color dorado(255, 215, 0, 255);
    texto.emplace(renderizador, fuente.RenderText_Blended(std::to_string(oro), dorado));
    oro_renderizado = oro;
}

void HudOro::dibujar(std::uint32_t oro) {
    if (!oro_renderizado || *oro_renderizado != oro) {
        actualizar_texto(oro);
    }
    renderizador.Copy(icono, SDL2pp::NullOpt,
        SDL2pp::Rect(POSICION_X, POSICION_Y, LADO_ICONO, LADO_ICONO));
    const SDL2pp::Point tamanio = texto->GetSize();
    renderizador.Copy(*texto, SDL2pp::NullOpt,
        SDL2pp::Rect(POSICION_X + LADO_ICONO + SEPARACION, POSICION_Y, tamanio.x,
            tamanio.y));
}
