#include "hud_oro.h"

#include <string>

#include "common/common_constantes.h"

HudOro::HudOro(SDL2pp::Renderer& renderizador):
        renderizador(renderizador),
        icono(renderizador, std::string(RUTA_ITEMS) + "coin/coin_1.png"),
        fuente(RUTA_FUENTE, HUD_ORO_TAMANIO_FUENTE) {}

void HudOro::actualizar_texto(std::uint32_t oro) {
    const SDL2pp::Color dorado = COLOR_DORADO;
    texto.emplace(renderizador, fuente.RenderText_Blended(std::to_string(oro), dorado));
    oro_renderizado = oro;
}

void HudOro::dibujar(std::uint32_t oro) {
    if (!oro_renderizado || *oro_renderizado != oro) {
        actualizar_texto(oro);
    }
    renderizador.Copy(icono, SDL2pp::NullOpt,
                      SDL2pp::Rect(HUD_ORO_POSICION_X, HUD_ORO_POSICION_Y, HUD_ORO_LADO_ICONO,
                                   HUD_ORO_LADO_ICONO));
    const SDL2pp::Point tamanio = texto->GetSize();
    renderizador.Copy(*texto, SDL2pp::NullOpt,
                      SDL2pp::Rect(HUD_ORO_POSICION_X + HUD_ORO_LADO_ICONO + HUD_ORO_SEPARACION,
                                   HUD_ORO_POSICION_Y, tamanio.x, tamanio.y));
}
