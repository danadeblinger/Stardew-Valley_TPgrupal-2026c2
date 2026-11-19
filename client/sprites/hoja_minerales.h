#ifndef HOJA_MINERALES_H
#define HOJA_MINERALES_H

#include <optional>

#include <SDL2pp/SDL2pp.hh>

#include "common/common_constantes.h"

class HojaMinerales {
private:
    SDL2pp::Renderer& renderizador;
    SDL2pp::Texture textura;

    std::optional<SDL2pp::Rect> recorte(TipoObjeto mineral) const;

public:
    explicit HojaMinerales(SDL2pp::Renderer& renderizador);
    HojaMinerales(const HojaMinerales&) = delete;
    HojaMinerales& operator=(const HojaMinerales&) = delete;

    bool tiene_sprite(TipoObjeto objeto) const;
    void dibujar(TipoObjeto mineral, const SDL2pp::Rect& destino);
};

#endif
