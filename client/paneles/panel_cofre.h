#ifndef PANEL_COFRE_H
#define PANEL_COFRE_H

#include <cstdint>
#include <optional>

#include <SDL2/SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "client/hud/contador_cantidades.h"
#include "client/sprites/base/iconos_objetos.h"
#include "common/common_dtos.h"
#include "common/common_mensajes.h"

class PanelCofre {
private:
    SDL2pp::Renderer& renderizador;
    IconosObjetos& iconos;
    ContadorCantidades& contador_cantidades;
    SDL2pp::Font fuente;
    SDL2pp::Texture texto_titulo;

    std::optional<CofreDTO> cofre_abierto;

    SDL2pp::Rect rect_panel() const;
    SDL2pp::Rect rect_slot_cofre(int indice) const;
    SDL2pp::Rect rect_slot_inventario_inferior(int indice) const;
    SDL2pp::Rect rect_boton_cerrar() const;

    std::optional<int> slot_cofre_en(int x, int y) const;
    std::optional<int> slot_inventario_en(int x, int y) const;

public:
    PanelCofre(SDL2pp::Renderer& renderizador, IconosObjetos& iconos,
               ContadorCantidades& contador_cantidades);

    PanelCofre(const PanelCofre&) = delete;
    PanelCofre& operator=(const PanelCofre&) = delete;

    bool esta_visible() const;
    void mostrar(const CofreDTO& cofre);
    void ocultar();

    std::optional<AccionCliente> procesar_evento(const SDL_Event& evento,
                                                 const InventarioDTO& inventario_jugador);

    void dibujar();
};

#endif
