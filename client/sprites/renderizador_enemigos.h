#ifndef RENDERIZADOR_ENEMIGOS_H
#define RENDERIZADOR_ENEMIGOS_H

#include <cstdint>
#include <map>
#include <vector>

#include <SDL2pp/SDL2pp.hh>

#include "common/common_dtos.h"

#include "catalogo_sprites_enemigos.h"
#include "enemigo_visual.h"

class RenderizadorEnemigos {
private:
    SDL2pp::Renderer& renderizador;
    CatalogoSpritesEnemigos catalogo;

    std::vector<SDL2pp::Texture> frames_calavera;
    std::map<std::uint32_t, EnemigoVisual> visuales;
    std::vector<SDL2pp::Texture> cargar_frames_calavera();

    int frames_de(const EnemigoVisual& visual);
    void dibujar_con_hoja(const EnemigoVisual& visual, const SDL2pp::Point& en_pantalla);
    void dibujar_calavera(const EnemigoVisual& visual, const SDL2pp::Point& en_pantalla);

public:
    explicit RenderizadorEnemigos(SDL2pp::Renderer& renderizador);
    void sincronizar(const std::vector<EnemigoDTO>& enemigos);
    void reaccionar(std::uint32_t id, AccionAnimada accion);
    void avanzar(float segundos);
    void dibujar(const SDL2pp::Point& camara);
    void limpiar();
};

#endif
