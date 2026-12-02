#include "hoja_minerales.h"

#include <stdexcept>

HojaMinerales::HojaMinerales(SDL2pp::Renderer& renderizador):
        renderizador(renderizador), textura(renderizador, RUTA_MINERALES) {}

std::optional<int> HojaMinerales::fila_de(TipoObjeto mineral) const {
    switch (mineral) {
        case TipoObjeto::PLATA:
            return ORE_FILA_PLATA;
        case TipoObjeto::CARBON:
            return ORE_FILA_CARBON;
        case TipoObjeto::LAPISLAZULI:
            return ORE_FILA_LAPISLAZULI;
        case TipoObjeto::ORO:
            return ORE_FILA_ORO;
        default:
            return std::nullopt;
    }
}

int HojaMinerales::obtener_fila(TipoObjeto mineral) const {
    const std::optional<int> fila = fila_de(mineral);
    if (!fila) {
        throw std::invalid_argument("El objeto no es un mineral");
    }
    return *fila;
}

bool HojaMinerales::tiene_sprite(TipoObjeto objeto) const { return fila_de(objeto).has_value(); }

// dibuja la gema suelta
void HojaMinerales::dibujar(TipoObjeto mineral, const SDL2pp::Rect& destino) {
    const int fila = obtener_fila(mineral);
    renderizador.Copy(textura,
                      SDL2pp::Rect(ORE_GEMA_X, fila * ORE_CELDA + ORE_GEMA_OFFSET_Y, ORE_GEMA_LADO,
                                   ORE_GEMA_LADO),
                      destino);
}

// dibuja la roca entera
void HojaMinerales::dibujar_roca(TipoObjeto mineral, int etapa, const SDL2pp::Rect& destino) {
    const int fila = obtener_fila(mineral);
    renderizador.Copy(textura,
                      SDL2pp::Rect(etapa * ORE_CELDA, fila * ORE_CELDA, ORE_CELDA, ORE_CELDA),
                      destino);
}
