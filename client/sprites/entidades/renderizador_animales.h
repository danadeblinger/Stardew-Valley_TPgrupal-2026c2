#ifndef RENDERIZADOR_ANIMALES_H
#define RENDERIZADOR_ANIMALES_H

#include <cstdint>
#include <map>
#include <vector>

#include <SDL2pp/SDL2pp.hh>

#include "common/common_dtos.h"

class RenderizadorAnimales {
private:
    struct AnimalVisual {
        TipoObjeto tipo;
        float x;
        float y;
        Direccion direccion;
        bool moviendose;
        float tiempo_animacion;
    };

    SDL2pp::Renderer& renderizador;
    SDL2pp::Texture vaca;
    SDL2pp::Texture gallina;

    std::map<std::uint32_t, AnimalVisual> animales;

    void dibujar_vaca(const AnimalVisual& animal, int frame, int x, int y);
    void dibujar_gallina(const AnimalVisual& animal, int frame, int x, int y);

public:
    explicit RenderizadorAnimales(SDL2pp::Renderer& renderizador);

    void sincronizar(const std::vector<AnimalDTO>& nuevos);
    void avanzar(float segundos);
    void dibujar(const SDL2pp::Point& camara);
    void dibujar_uno(uint32_t id, const SDL2pp::Point& camara);
};

#endif
