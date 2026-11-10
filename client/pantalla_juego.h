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

    std::vector<JugadorDTO> jugadores;

    std::uint32_t id_jugador_local = 0;

public:
    explicit PantallaJuego(SDL2pp::Renderer& renderizador);

    TipoPantalla manejar_evento(const SDL_Event& evento) override;

    void dibujar() override;

    void actualizar_jugadores(const std::vector<JugadorDTO>& jugadores, std::uint32_t id_jugador_local) override;
};

#endif
