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
    SDL2pp::Texture deco_barril_armas;
    SDL2pp::Texture deco_flor_1;
    SDL2pp::Texture deco_flor_2;
    SDL2pp::Texture deco_cuadro_1;
    SDL2pp::Texture deco_cuadro_2;
    SDL2pp::Texture deco_pino;
    SDL2pp::Texture deco_estatua_esqueleto;
    SDL2pp::Texture deco_cuadro_3;
    SDL2pp::Texture deco_estatua_gato;
    SDL2pp::Texture deco_cuadro_calamar;
    SDL2pp::Texture deco_estatua;
    SDL2pp::Texture cofre;

    SDL2pp::Texture& obtener_textura_decoracion(TipoObjeto objeto);

    void dibujar_semilla(int fila_y, const SDL2pp::Rect& destino);

public:
    IconosObjetos(SDL2pp::Renderer& renderizador, HojaMinerales& minerales);
    
    IconosObjetos(const IconosObjetos&) = delete;
    IconosObjetos& operator=(const IconosObjetos&) = delete;

    void dibujar(TipoObjeto objeto, const SDL2pp::Rect& destino);

    void dibujar_cosecha(TipoObjeto objeto, const SDL2pp::Rect& destino, Calidad calidad);

    void dibujar_textura_ajustada(SDL2pp::Texture& textura, const SDL2pp::Rect& destino);

    void dibujar_decoracion_en_mundo(TipoObjeto objeto, int posicion_x, int posicion_y);
};

#endif