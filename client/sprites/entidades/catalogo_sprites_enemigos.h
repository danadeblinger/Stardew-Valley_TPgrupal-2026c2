#ifndef CATALOGO_SPRITES_ENEMIGOS_H
#define CATALOGO_SPRITES_ENEMIGOS_H

#include <cstdint>
#include <map>
#include <string>
#include <utility>

#include <SDL2pp/SDL2pp.hh>

#include "common/common_constantes.h"
#include "client/sprites/base/hoja_sprites.h"

enum class EstadoVisual : std::uint8_t { QUIETO, CAMINANDO, ATACANDO, HERIDO, MURIENDO };

class CatalogoSpritesEnemigos {
private:
    std::map<std::pair<TipoEnemigo, EstadoVisual>, HojaSprites> hojas;
    std::string ruta(TipoEnemigo tipo, EstadoVisual estado) const;

public:
    explicit CatalogoSpritesEnemigos(SDL2pp::Renderer& renderizador);
    HojaSprites& get_hoja(TipoEnemigo tipo, EstadoVisual estado);
};

#endif
