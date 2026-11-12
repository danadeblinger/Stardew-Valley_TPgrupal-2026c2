#ifndef PANTALLA_JUEGO_H
#define PANTALLA_JUEGO_H

#include "pantalla.h"
#include <vector>
#include "common/common_dtos.h"

class PantallaJuego : public Pantalla {
private:
    SDL2pp::Texture farmhouse;
    SDL2pp::Texture furniture;
    SDL2pp::Texture farmer;
    SDL2pp::Texture townInteriors;
    SDL2pp::Texture textura_pico;
    SDL2pp::Texture textura_espada;
    SDL2pp::Texture textura_pala;
    SDL2pp::Texture textura_misc;

    std::vector<JugadorDTO> jugadores;

    std::uint32_t id_jugador_local = 0;
    InventarioDTO inventario_local;
    int slot_seleccionado = 0;
  
    void dibujar_pared();
    void dibujar_piso();

    void dibujar_jugadores();
    void dibujar_jugador(const JugadorDTO& jugador);

    void dibujar_inventario();
    void dibujar_objeto(TipoObjeto objeto, const SDL2pp::Rect& destino);

public:
    explicit PantallaJuego(SDL2pp::Renderer& renderizador);

    TipoPantalla manejar_evento(const SDL_Event& evento) override;

    void dibujar() override;

    void actualizar_jugadores(const std::vector<JugadorDTO>& jugadores, std::uint32_t id_jugador_local) override;

    void actualizar_inventario(const InventarioDTO& inventario);

    void seleccionar_slot(int slot);
};

#endif
