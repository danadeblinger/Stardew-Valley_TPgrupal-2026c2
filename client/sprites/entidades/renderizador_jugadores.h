#ifndef RENDERIZADOR_JUGADORES_H
#define RENDERIZADOR_JUGADORES_H

#include <cstdint>
#include <map>
#include <vector>

#include <SDL2pp/SDL2pp.hh>

#include "common/common_dtos.h"

#include "catalogo_sprites_jugador.h"
#include "jugador_visual.h"

class RenderizadorJugadores {
private:
    CatalogoSpritesJugador catalogo;

    std::map<std::uint32_t, JugadorVisual> visuales;

    int frames_de(const JugadorVisual& visual);

public:
    explicit RenderizadorJugadores(SDL2pp::Renderer& renderizador);

    void sincronizar(const std::vector<JugadorDTO>& jugadores);
    void reaccionar(std::uint32_t id, AccionAnimada accion, Direccion direccion);
    void avanzar(float segundos);
    void dibujar(const SDL2pp::Point& camara);
    void dibujar_uno(uint32_t id, const SDL2pp::Point& camara);
};

#endif
