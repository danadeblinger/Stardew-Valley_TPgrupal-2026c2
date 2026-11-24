#ifndef RENDERIZADOR_PROYECTILES_H
#define RENDERIZADOR_PROYECTILES_H

#include <vector>

#include <SDL2pp/SDL2pp.hh>

#include "common/common_dtos.h"

// Dibuja las llamas que lanzan las calaveras. 
// Tenemos la img de la azul y para la verde es la misma textura con modulacion de color
class RenderizadorProyectiles {
private:
    SDL2pp::Renderer& renderizador;
    SDL2pp::Texture llama;
    std::vector<ProyectilDTO> proyectiles;

    void aplicar_color(TipoLlama tipo);

public:
    explicit RenderizadorProyectiles(SDL2pp::Renderer& renderizador);

    RenderizadorProyectiles(const RenderizadorProyectiles&) = delete;
    RenderizadorProyectiles& operator=(const RenderizadorProyectiles&) = delete;

    void sincronizar(const std::vector<ProyectilDTO>& nuevos);
    void limpiar();
    void dibujar(const SDL2pp::Point& camara);
};

#endif
