#ifndef ICONOS_OBJETOS_H
#define ICONOS_OBJETOS_H

#include <SDL2pp/SDL2pp.hh>

#include "common/common_constantes.h"
#include "hoja_minerales.h"

// Dibuja el icono de un objeto del inventario
class IconosObjetos {
private:
    SDL2pp::Renderer& renderizador;
    HojaMinerales& minerales;
    SDL2pp::Texture pico;
    SDL2pp::Texture espada;
    SDL2pp::Texture pala;
    SDL2pp::Texture misc;
    SDL2pp::Texture cultivos;
    SDL2pp::Texture leche;
    SDL2pp::Texture huevo;

    void dibujar_semilla(int fila_y, const SDL2pp::Rect& destino);

public:
    IconosObjetos(SDL2pp::Renderer& renderizador, HojaMinerales& minerales);
    
    IconosObjetos(const IconosObjetos&) = delete;
    IconosObjetos& operator=(const IconosObjetos&) = delete;

    void dibujar(TipoObjeto objeto, const SDL2pp::Rect& destino);
};

#endif