#include "hoja_minerales.h"

#include <stdexcept>

HojaMinerales::HojaMinerales(SDL2pp::Renderer& renderizador):
    renderizador(renderizador), textura(renderizador, RUTA_MINERALES) {}

std::optional<SDL2pp::Rect> HojaMinerales::recorte(TipoObjeto mineral) const {
    switch (mineral) {
        case TipoObjeto::PLATA:
            return SDL2pp::Rect(GEMA_X, GEMA_Y_PLATA, GEMA_LADO, GEMA_LADO);
        case TipoObjeto::CARBON:
            return SDL2pp::Rect(GEMA_X, GEMA_Y_CARBON, GEMA_LADO, GEMA_LADO);
        case TipoObjeto::LAPISLAZULI:
            return SDL2pp::Rect(GEMA_X, GEMA_Y_LAPISLAZULI, GEMA_LADO, GEMA_LADO);
        case TipoObjeto::ORO:
            return SDL2pp::Rect(GEMA_X, GEMA_Y_ORO, GEMA_LADO, GEMA_LADO);
        default:
            return std::nullopt;
    }
}

bool HojaMinerales::tiene_sprite(TipoObjeto objeto) const {
    return recorte(objeto).has_value();
}

void HojaMinerales::dibujar(TipoObjeto mineral, const SDL2pp::Rect& destino) {
    const std::optional<SDL2pp::Rect> origen = recorte(mineral);
    if (!origen) {
        throw std::invalid_argument("El objeto no es un mineral");
    }
    renderizador.Copy(textura, *origen, destino);
}
