#ifndef RENDERIZADOR_ITEMS_H
#define RENDERIZADOR_ITEMS_H

#include <cstdint>
#include <map>
#include <vector>
#include <optional>

#include <SDL2pp/SDL2pp.hh>

#include "common/common_constantes.h"
#include "common/common_mensajes.h"

// Dibuja los items que quedan en el suelo (monedas, minerales, huevos)
class RenderizadorItems {
private:
    static constexpr int FRAMES_MONEDA = 3;
    static constexpr float DURACION_FRAME_MONEDA = 0.15F;
    static constexpr int LADO_ITEM_PANTALLA = 20;  // el hitbox del item es de 10 px
    static constexpr int GEMA_X = 100;
    static constexpr int GEMA_LADO = 10;
    static constexpr int GEMA_Y_PLATA = 17;
    static constexpr int GEMA_Y_CARBON = 49;
    static constexpr int GEMA_Y_LAPISLAZULI = 81;
    static constexpr int GEMA_Y_ORO = 113;

    // esto no se si esta bien así o conviene sacarlo afuera?
    struct ItemVisual {
        TipoObjeto tipo;
        float x;
        float y;
    };

    SDL2pp::Renderer& renderizador;
    std::vector<SDL2pp::Texture> frames_moneda;
    SDL2pp::Texture minerales;
    std::map<std::uint32_t, ItemVisual> items;

    float tiempo;

    bool es_item_de_suelo(TipoObjeto tipo) const;

        std::optional<SDL2pp::Rect> recorte_mineral(TipoObjeto tipo) const;

public:
    explicit RenderizadorItems(SDL2pp::Renderer& renderizador);

    void agregar(const ObjetoAgregadoMensaje& mensaje);
    void eliminar(std::uint32_t id);
    void avanzar(float segundos);
    void dibujar(const SDL2pp::Point& camara);
    void limpiar();
};

#endif
