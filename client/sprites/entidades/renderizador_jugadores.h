#ifndef RENDERIZADOR_JUGADORES_H
#define RENDERIZADOR_JUGADORES_H

#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include <SDL2pp/Font.hh>
#include <SDL2pp/SDL2pp.hh>

#include "common/common_dtos.h"

#include "catalogo_sprites_jugador.h"
#include "jugador_visual.h"

class RenderizadorJugadores {
private:
    SDL2pp::Renderer& renderizador;
    CatalogoSpritesJugador catalogo;
    SDL2pp::Font fuente;

    std::map<std::uint32_t, JugadorVisual> visuales;
    std::map<std::uint32_t, SDL2pp::Texture> etiquetas_nombres;

    int frames_de(const JugadorVisual& visual);
    void dibujar_nombre(std::uint32_t id, const SDL2pp::Point& en_pantalla);

public:
    explicit RenderizadorJugadores(SDL2pp::Renderer& renderizador);

    void registrar_nombre(std::uint32_t id, const std::string& nombre);
    void sincronizar(const std::vector<JugadorDTO>& jugadores);
    void reaccionar(std::uint32_t id, AccionAnimada accion, Direccion direccion);
    void avanzar(float segundos);
    void dibujar(const SDL2pp::Point& camara);
    void dibujar_uno(uint32_t id, const SDL2pp::Point& camara);
};

#endif
