#ifndef RENDERIZADOR_ENEMIGOS_H
#define RENDERIZADOR_ENEMIGOS_H

#include <cstdint>
#include <map>
#include <vector>

#include <SDL2/SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "common/common_dtos.h"

#include "catalogo_sprites_enemigos.h"
#include "enemigo_visual.h"

class RenderizadorEnemigos {
private:
    // Como se dibuja un enemigo en este momento (golpe, ataque, muerte)
    struct Efecto {
        int desplazamiento_x = 0;
        float escala = 1.0F;
        double angulo = 0.0;
        SDL_Color tinte{255, 255, 255, 255};
        std::uint8_t alpha = 255;
    };

    SDL2pp::Renderer& renderizador;
    CatalogoSpritesEnemigos catalogo;
    std::vector<SDL2pp::Texture> frames_calavera;
    std::map<std::uint32_t, EnemigoVisual> visuales;

    std::vector<SDL2pp::Texture> cargar_frames_calavera();
    int frames_de(const EnemigoVisual& visual);
    Efecto calcular_efecto(const EnemigoVisual& visual);
    void dibujar_con_hoja(const EnemigoVisual& visual, const SDL2pp::Point& en_pantalla,
                          const Efecto& efecto);
    void dibujar_calavera(const EnemigoVisual& visual, const SDL2pp::Point& en_pantalla,
                          const Efecto& efecto);
    void dibujar_particulas(const EnemigoVisual& visual, const SDL2pp::Point& en_pantalla);
    void chispa(int centro_x, int centro_y, int lado, const SDL_Color& color, std::uint8_t alpha);

public:
    explicit RenderizadorEnemigos(SDL2pp::Renderer& renderizador);

    void sincronizar(const std::vector<EnemigoDTO>& enemigos);
    void reaccionar(std::uint32_t id, AccionAnimada accion);
    void avanzar(float segundos);
    void dibujar(const SDL2pp::Point& camara);
    void limpiar();
};

#endif
