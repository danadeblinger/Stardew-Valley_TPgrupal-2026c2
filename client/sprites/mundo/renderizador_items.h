#ifndef RENDERIZADOR_ITEMS_H
#define RENDERIZADOR_ITEMS_H

#include <cstdint>
#include <map>
#include <vector>

#include <SDL2pp/SDL2pp.hh>

#include "common/common_constantes.h"
#include "common/common_mensajes.h"
#include "client/sprites/base/hoja_minerales.h"

// Dibuja los items que quedan en el suelo (monedas, minerales, huevos)
class RenderizadorItems {
private:
    // esto no se si esta bien así o conviene sacarlo afuera?
    struct ItemVisual {
        TipoObjeto tipo;
        float x;
        float y;
    };

    SDL2pp::Renderer& renderizador;
    HojaMinerales& minerales;
    std::vector<SDL2pp::Texture> frames_moneda;
    SDL2pp::Texture huevo;
    std::map<std::uint32_t, ItemVisual> items;
    
    float tiempo;

    bool es_item_de_suelo(TipoObjeto tipo) const;

public:
    RenderizadorItems(SDL2pp::Renderer& renderizador, HojaMinerales& minerales);

    void agregar(const ObjetoAgregadoMensaje& mensaje);
    void eliminar(std::uint32_t id);
    void avanzar(float segundos);
    void dibujar(const SDL2pp::Point& camara);
    void limpiar();
};

#endif
