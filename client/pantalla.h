#ifndef PANTALLA_H
#define PANTALLA_H

#include <cstdint>
#include <vector>
#include <SDL2pp/SDL2pp.hh>
#include <SDL2/SDL.h>

#include "common/common_dtos.h"


enum class TipoPantalla : std::uint8_t {
    NINGUNA = 0x00,
    TITULO = 0x01,
    JUEGO = 0x03,
};

class Pantalla {
protected:
    SDL2pp::Renderer &renderizador;
public:
    explicit Pantalla(SDL2pp::Renderer& renderizador):
        renderizador(renderizador)
    {}

    Pantalla(const Pantalla&) = delete;
    Pantalla& operator=(const Pantalla&) = delete;

    //puede pedir cambio de pantalla
    virtual TipoPantalla manejar_evento(const SDL_Event& evento) = 0;

    virtual void actualizar() {}

    virtual void actualizar_jugadores(const std::vector<JugadorDTO>&, std::uint32_t) {}

    virtual void dibujar() = 0;

    virtual ~Pantalla() = default;
};

#endif
