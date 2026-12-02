#ifndef HUD_JUEGO_H
#define HUD_JUEGO_H

#include <cstdint>
#include <vector>

#include <SDL2pp/SDL2pp.hh>

#include "client/paneles/gestor_paneles.h"
#include "client/sprites/base/iconos_objetos.h"
#include "common/common_dtos.h"

#include "contador_cantidades.h"
#include "hud_oro.h"
#include "hud_reloj.h"

class HudJuego {
private:
    SDL2pp::Renderer& renderizador;
    IconosObjetos& iconos;
    ContadorCantidades& contador_cantidades;
    SDL2pp::Texture icono_vida;
    SDL2pp::Texture icono_energia;
    SDL2pp::Texture textura_reloj_arena;
    HudOro hud_oro;
    HudReloj hud_reloj;
    SDL2pp::Font fuente_estado;
    SDL2pp::Texture texto_vida_grave;

    int calcular_ancho_barra(std::uint16_t actual, std::uint16_t maximo) const;
    void dibujar_barras_estado(const std::vector<JugadorDTO>& jugadores,
                               std::uint32_t id_jugador_local);
    void dibujar_barra_inventario(const InventarioDTO& inventario, int slot_seleccionado);
    void dibujar_overlay_fin_dia(GestorPaneles& paneles);

public:
    HudJuego(SDL2pp::Renderer& renderizador, IconosObjetos& iconos,
             ContadorCantidades& contador_cantidades);

    HudJuego(const HudJuego&) = delete;
    HudJuego& operator=(const HudJuego&) = delete;

    void dibujar(const std::vector<JugadorDTO>& jugadores, std::uint32_t id_jugador_local,
                 const InventarioDTO& inventario, int slot_seleccionado, std::uint32_t dia,
                 std::uint8_t hora, std::uint8_t minuto, GestorPaneles& paneles);
};

#endif
