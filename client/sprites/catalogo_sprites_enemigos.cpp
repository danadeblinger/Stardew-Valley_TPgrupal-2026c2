#include "catalogo_sprites_enemigos.h"

#include <stdexcept>

CatalogoSpritesEnemigos::CatalogoSpritesEnemigos(SDL2pp::Renderer& renderizador) {
    const TipoEnemigo tipos[] = {TipoEnemigo::ESQUELETO, TipoEnemigo::ORCO, TipoEnemigo::VAMPIRO,
                                 TipoEnemigo::CALAVERA};
    const EstadoVisual estados[] = {EstadoVisual::QUIETO, EstadoVisual::CAMINANDO,
                                    EstadoVisual::ATACANDO, EstadoVisual::HERIDO,
                                    EstadoVisual::MURIENDO};
    for (const TipoEnemigo tipo: tipos) {
        for (const EstadoVisual estado: estados) {
            hojas.try_emplace(std::make_pair(tipo, estado), renderizador, ruta(tipo, estado));
        }
    }
}

HojaSprites& CatalogoSpritesEnemigos::get_hoja(TipoEnemigo tipo, EstadoVisual estado) {
    return hojas.at(std::make_pair(tipo, estado));
}

std::string CatalogoSpritesEnemigos::ruta(TipoEnemigo tipo, EstadoVisual estado) const {
    const std::string base = RUTA_ENEMIGOS;
    const int i = static_cast<int>(estado);
    switch (tipo) {
        case TipoEnemigo::ORCO: {
            const char* nombres[] = {"Orc_Idle", "Orc_Walk", "Orc_Attack01", "Orc_Hurt",
                                     "Orc_Death"};
            return base + "Orcs/" + nombres[i] + ".png";
        }
        case TipoEnemigo::ESQUELETO: {
            const char* sufijos[] = {"idle", "movement", "attack", "take_damage", "death"};
            return base + "Skeleton/V1/enemies-skeleton1_" + sufijos[i] + ".png";
        }
        case TipoEnemigo::VAMPIRO: {
            const char* sufijos[] = {"idle", "movement", "attack", "take_damage", "death"};
            return base + "Vampire/enemies-vampire_" + sufijos[i] + ".png";
        }
        case TipoEnemigo::CALAVERA:
            return base + "Skull/Idle/v1/skull_v1_1.png";
        default:
            throw std::invalid_argument("Tipo de enemigo sin sprites");
    }
}
